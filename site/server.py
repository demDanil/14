"""Локальный HTTP-сервер сайта и безопасный запуск заданных MPI-программ."""
from __future__ import annotations

import json
import os
import shutil
import subprocess
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlsplit

SITE = Path(__file__).resolve().parent
ROOT = SITE.parent
PORT = int(os.environ.get("MPI_SITE_PORT", "8000"))
TASK_MODULE = {
    3: "1M", 5: "1M",
    6: "2M", 12: "2M", 14: "2M", 20: "2M", 23: "2M", 24: "2M", 27: "2M", 28: "2M",
    49: "3M", 55: "3M", 56: "3M", 58: "3M", 60: "3M", 61: "3M", 64: "3M", 67: "3M", 69: "3M",
    31: "4M", 35: "4M", 39: "4M", 42: "4M", 44: "4M", 45: "4M", 71: "4M", 74: "4M", 77: "4M", 78: "4M", 80: "4M",
    84: "5M", 88: "5M", 90: "5M", 94: "5M", 96: "5M", 100: "5M",
}
PROCESS_RULES = {
    24: (lambda k: k >= 2 and k % 2 == 0, "Для задания 24 допустимо только чётное число процессов от 2 до 16."),
    84: (lambda k: k >= 2, "Для задания 84 нужно не менее 2 процессов."),
    88: (lambda k: k >= 6 and k % 3 == 0, "Для задания 88 допустимы 6, 9, 12 или 15 процессов (K = 3N, N > 1)."),
    90: (lambda k: k in (8, 12), "Для задания 90 допустимы только 8 или 12 процессов."),
    96: (lambda k: k >= 4 and k % 2 == 0, "Для задания 96 допустимо чётное число процессов от 4 до 16 (K = 2N, N > 1)."),
    100: (lambda k: k in (7, 10, 13), "Для задания 100 допустимы только 7, 10 или 13 процессов (K = 3N + 1, 1 < N < 5)."),
}


def launcher() -> str | None:
    names = ("mpiexec", "mpirun") if os.name == "nt" else ("mpirun", "mpiexec")
    return next((path for name in names if (path := shutil.which(name))), None)


class Handler(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=str(SITE), **kwargs)

    def send_json(self, status: int, value: dict) -> None:
        payload = json.dumps(value, ensure_ascii=False).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(payload)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(payload)

    def do_GET(self) -> None:
        if urlsplit(self.path).path == "/api/status":
            command = launcher()
            missing = [n for n in TASK_MODULE if not binary_for(n).is_file()]
            ready = bool(command) and not missing
            message = ""
            if not command:
                message = "Не найден mpiexec/mpirun. Установите MPI и добавьте его в PATH."
            elif missing:
                message = f"Не найдены собранные программы: {', '.join(map(str, missing))}."
            self.send_json(200, {"ready": ready, "message": message})
            return
        super().do_GET()

    def do_POST(self) -> None:
        if urlsplit(self.path).path != "/api/run":
            self.send_json(404, {"error": "Неизвестный API-запрос."})
            return
        try:
            size = int(self.headers.get("Content-Length", "0"))
            if size < 1 or size > 16_384:
                raise ValueError("Размер ввода должен быть не больше 16 КБ.")
            body = json.loads(self.rfile.read(size))
            task = int(body.get("task"))
            processes = int(body.get("processes"))
            input_text = body.get("input", "")
            if task not in TASK_MODULE:
                raise ValueError("Это задание не входит в вариант 14.")
            if not 1 <= processes <= 16:
                raise ValueError("Количество процессов должно быть от 1 до 16.")
            rule = PROCESS_RULES.get(task)
            if rule and not rule[0](processes):
                raise ValueError(rule[1])
            if not isinstance(input_text, str) or len(input_text) > 12_000:
                raise ValueError("Проверьте входные данные (максимум 12 КБ).")
            command = launcher()
            if not command:
                raise RuntimeError("Не найден mpiexec/mpirun. Установите MPI и добавьте его в PATH.")
            binary = binary_for(task)
            if not binary.is_file():
                raise RuntimeError(f"Не найдена программа {binary.name}. Сначала соберите проект.")
            mpi_args = ["-n", str(processes)] if Path(command).name.lower().startswith("mpiexec") else ["-np", str(processes)]
            executable = binary.name if os.name == "nt" else f"./{binary.name}"
            completed = subprocess.run(
                [command, *mpi_args, executable],
                cwd=str(binary.parent), input=input_text, text=True,
                stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                encoding="utf-8", errors="replace", timeout=20, check=False,
            )
            output = completed.stdout
            if completed.stderr.strip():
                output += ("\n" if output else "") + completed.stderr
            if completed.returncode:
                self.send_json(422, {"error": f"MPI-программа завершилась с кодом {completed.returncode}.", "output": output})
            else:
                self.send_json(200, {"output": output})
        except subprocess.TimeoutExpired as exc:
            partial = exc.stdout or ""
            if isinstance(partial, bytes):
                partial = partial.decode("utf-8", errors="replace")
            self.send_json(408, {"error": "Превышено ограничение времени 20 секунд. Проверьте ввод и число процессов.", "output": partial})
        except (ValueError, TypeError, json.JSONDecodeError) as exc:
            self.send_json(400, {"error": str(exc) or "Некорректный запрос."})
        except Exception as exc:
            self.send_json(500, {"error": str(exc)})


def binary_for(task: int) -> Path:
    suffix = ".exe" if os.name == "nt" else ""
    return ROOT / TASK_MODULE[task] / f"mpibegin{task}{suffix}"


if __name__ == "__main__":
    server = ThreadingHTTPServer(("127.0.0.1", PORT), Handler)
    print(f"MPI-сайт открыт: http://127.0.0.1:{PORT}")
    print("Остановка: Ctrl+C. Сервер доступен только на этом компьютере.")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nСервер остановлен.")
        server.server_close()
