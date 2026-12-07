# Запуск на Windows (MS-MPI)

## 1. Почему `mpirun` не распознан

`mpirun` — это лаунчер OpenMPI/MPICH (Linux). В MS-MPI под Windows лаунчер
называется **`mpiexec`**. Проверить, что он есть:

```powershell
Get-Command mpiexec
# C:\Program Files\Microsoft MPI\Bin\mpiexec.exe
```

Компилятор — `mpicxx` из MSYS2 MINGW64 (`C:\msys64\mingw64\bin\mpicxx.exe`), как указан в `.vscode/tasks.json`.

Если нужных программ нет, скачайте [MS-MPI Runtime](https://www.microsoft.com/download/details.aspx?id=105289)
(`msmpisetup.exe`), [MSYS2](https://www.msys2.org/) и установите
[Python для Windows](https://www.python.org/downloads/windows/) для локального сайта.
В терминале MSYS2 MINGW64 установите компилятор и обёртку MPI:

```sh
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-msmpi
```

## 2. Ошибка `failed to launch ... Error (5)`

Это не ошибка программы: в MS-MPI не запущена служба запуска
`MS-MPI Launch Service` (`msmpilaunchsvc`). Проверить:

```powershell
Get-Service msmpilaunchsvc
```

Если `Stopped` — один раз запустить **PowerShell от имени администратора**
(правой кнопкой → «Запуск от имени администратора»):

```powershell
Start-Service msmpilaunchsvc
Set-Service msmpilaunchsvc -StartupType Automatic
Get-Service msmpilaunchsvc      # должно быть Running
```

После этого `mpiexec` работает из обычного PowerShell. Если службы нет
вообще — переустановите MS-MPI (`msmpisetup.exe`) от администратора.

## 3. Сборка

Из папки варианта (`14`):

```powershell
.\build_all.cmd
```

(`build_all.cmd` — обычный пакетный файл, политика выполнения PowerShell на него
не распространяется. Если хотите `build_all.ps1`, запускайте его так:
`powershell -ExecutionPolicy Bypass -File .\build_all.ps1`.)

или вручную, из папки модуля:

```powershell
cd 1M
mpicxx -std=c++17 -O2 mpibegin3.cpp -o mpibegin3.exe
```

## 4. Запуск

```powershell
cd 1M
mpiexec -n 4 .\mpibegin3.exe
```

Программа напечатает приглашения, введите значения (каждое — с новой строки):

```
3
2.5
-7
0.25
```

Обратите внимание: `.\mpibegin3.exe`, а не `./mpibegin3` — PowerShell требует
`.\` и расширение `.exe`.

### Ввод без интерактива

```powershell
"3","2.5","-7","0.25" | mpiexec -n 4 .\mpibegin3.exe
```

Надёжнее — через файл и `cmd`:

```powershell
@"
3
2.5
-7
0.25
"@ | Set-Content input3.txt

cmd /c '"C:\Program Files\Microsoft MPI\Bin\mpiexec.exe" -n 4 mpibegin3.exe < input3.txt'
```

## 5. Если `Error (5)` остался

1. Проверьте, что служба `msmpilaunchsvc` действительно `Running`.
2. Скопируйте папку `14` в путь без кириллицы, например `C:\mpi\14`,
   и запустите оттуда (некоторые версии MS-MPI плохо переносят
   не-ASCII пути).
3. Запустите PowerShell «от имени администратора».
4. Убедитесь, что `.exe` собран под ту же разрядность (MSYS2 mingw64 — x64,
   MS-MPI x64).

## 6. VS Code

В `.vscode/tasks.json` настроены задачи:

* **Ctrl+Shift+B** — «MPI C++: собрать активный файл (mpicxx)»: собирает
  текущий `.cpp` через `mpicxx` в `.exe` рядом с исходником (C++17, `-g -O0`,
  `-Wall -Wextra`).
* **Tasks: Run Task → «MPI: запустить активный файл»** — сначала собирает,
  затем запускает `mpiexec -n <N> <файл>.exe`; число процессов спрашивается
  (по умолчанию 4).
* **Tasks: Run Task → «MPI: собрать все программы»** — запускает
  `build_all.cmd`.

Перед запуском служба `msmpilaunchsvc` должна быть в состоянии `Running`
(см. п. 2). Если `mpiexec` не находится в `PATH`, замените в задаче
`"command"` на полный путь
`C:\Program Files\Microsoft MPI\Bin\mpiexec.exe` (в JSON обратные слэши
удваиваются).

**Запуск по F5.** В `.vscode/launch.json` две конфигурации:

* **MPI: запуск N процессов (терминал)** — запускает
  `mpiexec -n <N> <файл>.exe` в интегрированном терминале VS Code
  (`noDebug: true`), поэтому ввод с клавиатуры работает; число процессов
  спрашивается. Перед запуском автоматически выполняется сборка.
* **MPI: отладка одного процесса** — обычная отладка через `gdb`
  (точки останова работают), но процесс один, `MPI_Comm_size == 1`.
  Для заданий, где нужно несколько процессов, используйте первую
  конфигурацию.

Выберите конфигурацию в панели **Run and Debug** и нажмите `F5`
(или `Ctrl+F5`).

Терминал задачи сборки — это не консоль программы: после сборки он пишет
«нажмите любую клавишу» и ввода не ждёт. Для ввода данных запускайте
программу через конфигурацию выше, через задачу
**MPI: запустить активный файл** или вручную в терминале (`Ctrl+`` ` ``).

**Почему в задаче `${fileBasename}`, а не `${file}`.** MSYS2-компилятор
(`g++`/`mpicxx`) не понимает кириллицу в абсолютном пути и падает с
`cc1plus.exe: fatal error: ... No such file or directory`. Поэтому задача
передаёт только имя файла (`mpibegin3.cpp`), а рабочую папку задаёт через
`"cwd": "${fileDirname}"`. То же самое для `.exe` при запуске. Если
переименовать папку в латинский путь (`C:\mpi\14`), будет работать и
абсолютный путь, но с относительным надёжнее.

## 7. Альтернатива — Linux/WSL

На Linux (или в Ubuntu из WSL) привычный `mpirun`:

```bash
sudo apt install mpich          # или openmpi-bin libopenmpi-dev
mpicxx -std=c++17 -O2 mpibegin3.cpp -o mpibegin3
mpirun --oversubscribe -np 4 ./mpibegin3
```

## 8. Про ввод данных

`mpirun`/`mpiexec` подключает `stdin` только к процессу 0. Поэтому во всех
программах варианта данные для всех рангов вводит ранг 0 и рассылает их
штатными средствами MPI. В каждом процессе по-прежнему «дано» своё число
или набор — просто доставка идёт от ранга 0, иначе подчинённые процессы
получали бы EOF.

Вывод всех процессов идёт в общий `stdout`, поэтому строки могут
перемешиваться — у каждой строки есть префикс `[rank N]`.
