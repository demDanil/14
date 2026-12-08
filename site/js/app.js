'use strict';

const MODULES = {
  1: 'Процессы и ранги',
  2: 'Обмен «точка-точка»',
  3: 'Редукция и типы',
  4: 'Коллективные операции',
  5: 'Виртуальные топологии',
};

const PROCESS_RULES = {
  24: { valid: k => k >= 2 && k % 2 === 0, text: 'Только чётное число: 2, 4, 6, …, 16. Для каждого процесса N должно быть от 1 до 4.' },
  84: { valid: k => k >= 2, text: 'Нужно не менее 2 процессов; во вводе N должно быть от 2 до K.' },
  88: { valid: k => k >= 6 && k % 3 === 0, text: 'K = 3N, N > 1: допустимы 6, 9, 12 или 15 процессов.' },
  90: { valid: k => k === 8 || k === 12, text: 'Допустимы только 8 или 12 процессов.' },
  94: { valid: k => k >= 1, text: 'Во вводе M и N должны быть положительными, а M × N — не больше K.' },
  96: { valid: k => k >= 4 && k % 2 === 0, text: 'K = 2N, N > 1: допустимо чётное число от 4 до 16.' },
  100: { valid: k => [7, 10, 13].includes(k), text: 'K = 3N + 1, 1 < N < 5: допустимы только 7, 10 или 13 процессов.' },
  77: { valid: k => k >= 1, text: 'Для каждого процесса укажите N = 0 или N = 1; число A вводится только при N = 1.' },
  78: { valid: k => k >= 1, text: 'Для каждого процесса укажите N = 0 или N = 1; число A вводится только при N = 1.' },
  80: { valid: k => k >= 1, text: 'Для каждого процесса N должно быть равно 1 или 2; затем укажите целое A.' },
};

const state = { module: 0, query: '' };
const byNumber = new Map(MPI_TASKS.map(t => [t.n, t]));

const grid = document.getElementById('taskGrid');
const resultCount = document.getElementById('resultCount');
const search = document.getElementById('search');
const dialog = document.getElementById('taskDialog');
const dlgCode = document.getElementById('dlgCode');
const dlgInput = document.getElementById('dlgInput');
const dlgOutput = document.getElementById('dlgOutput');
const dlgNote = document.getElementById('dlgNote');
const dlgRun = document.getElementById('dlgRun');
const dlgTitle = document.getElementById('dlgTitle');
const dlgModule = document.getElementById('dlgModule');
const dlgFull = document.getElementById('dlgFull');
const dlgWhat = document.getElementById('dlgWhat');
const dlgOut = document.getElementById('dlgOut');
const dlgDownload = document.getElementById('dlgDownload');
const dlgExecInput = document.getElementById('dlgExecInput');
const dlgProcesses = document.getElementById('dlgProcesses');
const dlgProcessHint = document.getElementById('dlgProcessHint');
const dlgRunNow = document.getElementById('dlgRunNow');
const dlgActualOutput = document.getElementById('dlgActualOutput');
const runnerStatus = document.getElementById('runnerStatus');
let lastTrigger = null;
let currentTask = null;

async function checkRunner() {
  try {
    const response = await fetch('/api/status');
    if (!response.ok) throw new Error('сервер недоступен');
    const status = await response.json();
    runnerStatus.textContent = status.ready
      ? 'MPI готов к запуску на этом компьютере.'
      : (status.message || 'Проверьте MPI и запущенные программы.');
    runnerStatus.dataset.ready = String(Boolean(status.ready));
    dlgRunNow.disabled = !status.ready;
  } catch {
    runnerStatus.textContent = 'Для запуска откройте сайт через python site/server.py.';
    runnerStatus.dataset.ready = 'false';
    dlgRunNow.disabled = true;
  }
}

function setHash(value) {
  try {
    history.replaceState(null, '', value);
  } catch {
    /* file:// в некоторых браузерах запрещает replaceState — не критично */
  }
}

/* ---------------- подсветка C++ ---------------- */

const KEYWORDS = new Set([
  'int', 'double', 'float', 'char', 'bool', 'void', 'long', 'short', 'unsigned',
  'const', 'static', 'return', 'if', 'else', 'for', 'while', 'do', 'switch',
  'case', 'break', 'continue', 'struct', 'class', 'public', 'private', 'new',
  'delete', 'sizeof', 'true', 'false', 'nullptr', 'NULL', 'using', 'namespace',
  'template', 'typename', 'auto', 'std', 'vector', 'string', 'include', 'define',
]);

const TOKEN_RE = /(\/\/[^\n]*|\/\*[\s\S]*?\*\/)|("(?:\\.|[^"\\])*")|(^[ \t]*#[^\n]*)|\b(int|double|float|char|bool|void|long|short|unsigned|const|static|return|if|else|for|while|do|switch|case|break|continue|struct|class|public|private|new|delete|sizeof|true|false|nullptr|NULL|using|namespace|template|typename|auto|std|vector|string)\b|\b(MPI_[A-Za-z0-9_]+)\b|\b(\d+(?:\.\d+)?)\b/gm;

function escHtml(s) {
  return s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
}

function highlight(code) {
  let out = '';
  let last = 0;
  let m;
  TOKEN_RE.lastIndex = 0;
  while ((m = TOKEN_RE.exec(code)) !== null) {
    out += escHtml(code.slice(last, m.index));
    let cls = '';
    if (m[1]) cls = 'com';
    else if (m[2]) cls = 'str';
    else if (m[3]) cls = 'pre';
    else if (m[4]) cls = 'kw';
    else if (m[5]) cls = 'mpi';
    else cls = 'num';
    out += `<span class="tok-${cls}">${escHtml(m[0])}</span>`;
    last = m.index + m[0].length;
  }
  out += escHtml(code.slice(last));
  return out;
}

/* ---------------- карточки ---------------- */

function matches(t) {
  if (state.module && t.module !== state.module) return false;
  if (!state.query) return true;
  const q = state.query.toLowerCase();
  const hay = `${t.n} mpibegin${t.n} ${t.title} ${t.desc} ${MODULES[t.module]}`.toLowerCase();
  return hay.includes(q);
}

function cardEl(t) {
  const card = document.createElement('article');
  card.className = 'task-card';
  card.tabIndex = 0;
  card.setAttribute('role', 'button');
  card.setAttribute('aria-label', `MPIBegin${t.n}: ${t.title}`);
  card.dataset.n = t.n;
  card.innerHTML = `
    <div class="card-top">
      <span class="task-num">${String(t.n).padStart(2, '0')}</span>
      <span class="mod-chip" data-module="${t.module}"
            title="Показать задания модуля ${t.module}">Модуль ${t.module} · ${MODULES[t.module]}</span>
    </div>
    <h3>MPIBegin${t.n} — ${escHtml(t.title)}</h3>
    <p>${escHtml(t.desc)}</p>
    <div class="card-foot">
      <span>-np ${t.np}</span>
      <span class="open">полное задание →</span>
    </div>`;
  return card;
}

function render() {
  const list = MPI_TASKS.filter(matches);
  grid.innerHTML = '';
  if (list.length === 0) {
    const empty = document.createElement('p');
    empty.className = 'empty';
    empty.textContent = 'Ничего не найдено. Попробуйте другой номер или запрос.';
    grid.appendChild(empty);
  } else {
    const frag = document.createDocumentFragment();
    list.forEach(t => frag.appendChild(cardEl(t)));
    grid.appendChild(frag);
  }
  resultCount.textContent = `Показано ${list.length} из ${MPI_TASKS.length}`;
}

grid.addEventListener('click', e => {
  const mod = e.target.closest('.mod-chip');
  if (mod) {
    setModule(Number(mod.dataset.module));
    return;
  }
  const card = e.target.closest('.task-card');
  if (card) openTask(Number(card.dataset.n), card);
});

grid.addEventListener('keydown', e => {
  if (e.key !== 'Enter' && e.key !== ' ') return;
  const card = e.target.closest('.task-card');
  if (!card) return;
  e.preventDefault();
  openTask(Number(card.dataset.n), card);
});

function setModule(m) {
  state.module = m;
  document.querySelectorAll('.filters .chip').forEach(c => {
    c.classList.toggle('is-active', Number(c.dataset.module) === m);
  });
  render();
  const section = document.getElementById('tasks');
  if (section) section.scrollIntoView({ behavior: 'smooth', block: 'start' });
}

document.querySelectorAll('.filters .chip').forEach(chip => {
  chip.addEventListener('click', () => {
    setModule(Number(chip.dataset.module));
  });
});

search.addEventListener('input', () => {
  state.query = search.value.trim();
  render();
});

/* ---------------- диалог ---------------- */

function setTab(name) {
  document.querySelectorAll('.dlg-tab').forEach(b => {
    const on = b.dataset.tab === name;
    b.classList.toggle('is-active', on);
    b.setAttribute('aria-selected', String(on));
  });
  document.querySelectorAll('.dlg-panel').forEach(p => {
    p.classList.toggle('is-active', p.dataset.panel === name);
  });
}

function openTask(n, trigger, tab = 'task') {
  const t = byNumber.get(n);
  if (!t) return;
  currentTask = t;
  lastTrigger = trigger || null;

  dlgModule.textContent = `Модуль ${t.module} · ${MODULES[t.module]}`;
  dlgTitle.textContent = `MPIBegin${t.n} — ${t.title}`;
  dlgFull.textContent = t.full;
  dlgWhat.textContent = t.what;
  dlgOut.textContent = t.out;
  dlgRun.textContent = `mpiexec -n ${t.np} .\\mpibegin${t.n}.exe`;
  dlgCode.innerHTML = highlight(t.code);
  dlgInput.textContent = t.input;
  dlgOutput.textContent = t.output;
  dlgExecInput.value = t.input;
  dlgProcesses.value = t.np;
  const processRule = PROCESS_RULES[t.n];
  dlgProcessHint.textContent = `Рекомендуемое число процессов: ${t.np} (как в примере). ` +
    (processRule ? processRule.text : 'В программе нет отдельного ограничения на K; используйте от 1 до 16 процессов и укажите нужные входные данные по условию.');
  dlgActualOutput.textContent = 'Откройте вкладку «Ввод» и нажмите «Запустить программу».';
  dlgNote.textContent = t.note
    ? t.note
    : 'Порядок строк разных процессов может отличаться — это нормально.';
  dlgDownload.href = t.file;
  dlgDownload.setAttribute('download', `mpibegin${t.n}.cpp`);

  setTab(tab);
  document.querySelector(`.dlg-panel[data-panel="${tab}"]`).scrollTop = 0;
  dialog.showModal();
  document.body.classList.add('dialog-open');
  document.getElementById('dlgClose').focus();

  setHash(`#task${t.n}${tab === 'task' ? '' : '/' + tab}`);
}
function closeTask() {
  dialog.close();
}

document.getElementById('dlgClose').addEventListener('click', closeTask);

const dlgMax = document.getElementById('dlgMax');
dlgMax.addEventListener('click', () => {
  const on = dialog.classList.toggle('is-max');
  dlgMax.textContent = on ? '⤡ Свернуть' : '⤢ Развернуть';
  dlgMax.title = on ? 'Вернуть размер' : 'Развернуть окно';
  dlgMax.setAttribute('aria-label', on ? 'Свернуть' : 'Развернуть');
});

function goToModuleFromDialog() {
  const m = currentTask ? currentTask.module : null;
  if (!m) return;
  lastTrigger = null;
  closeTask();
  setModule(m);
}

dlgModule.addEventListener('click', goToModuleFromDialog);
dlgModule.addEventListener('keydown', e => {
  if (e.key === 'Enter' || e.key === ' ') {
    e.preventDefault();
    goToModuleFromDialog();
  }
});

dialog.addEventListener('click', e => {
  if (e.target === dialog) closeTask();
});

dialog.addEventListener('close', () => {
  document.body.classList.remove('dialog-open');
  setHash(location.pathname + location.search);
  if (lastTrigger) lastTrigger.focus();
});

document.querySelectorAll('.dlg-tab').forEach(btn => {
  btn.addEventListener('click', () => {
    setTab(btn.dataset.tab);
    if (currentTask) {
      setHash(`#task${currentTask.n}${btn.dataset.tab === 'task' ? '' : '/' + btn.dataset.tab}`);
    }
  });
});

/* ---------------- копирование ---------------- */

async function copyText(text, btn, okLabel) {
  try {
    await navigator.clipboard.writeText(text);
  } catch {
    const ta = document.createElement('textarea');
    ta.value = text;
    ta.style.position = 'fixed';
    ta.style.opacity = '0';
    document.body.appendChild(ta);
    ta.select();
    document.execCommand('copy');
    ta.remove();
  }
  const old = btn.textContent;
  btn.textContent = okLabel;
  setTimeout(() => { btn.textContent = old; }, 1400);
}

document.getElementById('copyCode').addEventListener('click', e => {
  if (currentTask) copyText(currentTask.code, e.currentTarget, 'Скопировано ✓');
});

document.getElementById('copyRun').addEventListener('click', e => {
  if (currentTask) copyText(dlgRun.textContent, e.currentTarget, 'Скопировано ✓');
});

dlgRunNow.addEventListener('click', async () => {
  if (!currentTask) return;
  const processes = Number(dlgProcesses.value);
  if (!Number.isInteger(processes) || processes < 1 || processes > 16) {
    dlgActualOutput.textContent = 'Укажите от 1 до 16 процессов.';
    setTab('output');
    return;
  }
  const processRule = PROCESS_RULES[currentTask.n];
  if (processRule && !processRule.valid(processes)) {
    dlgActualOutput.textContent = `Число процессов не подходит для MPIBegin${currentTask.n}. ${processRule.text}`;
    setTab('output');
    return;
  }
  dlgRunNow.disabled = true;
  dlgRunNow.textContent = 'Выполняется…';
  dlgActualOutput.textContent = 'Запускаю настоящую MPI-программу…';
  setTab('output');
  try {
    const response = await fetch('/api/run', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ task: currentTask.n, processes, input: dlgExecInput.value }),
    });
    const result = await response.json();
    dlgActualOutput.textContent = result.output || result.error || '(программа завершилась без вывода)';
    if (!response.ok) dlgActualOutput.textContent = `${result.error || 'Ошибка запуска'}\n\n${result.output || ''}`;
  } catch (error) {
    dlgActualOutput.textContent = `Не удалось связаться с локальным MPI-сервером: ${error.message}`;
  } finally {
    dlgRunNow.disabled = false;
    dlgRunNow.textContent = 'Запустить программу';
  }
});

/* ---------------- вкладки ОС ---------------- */

document.querySelectorAll('.code-tab').forEach(tab => {
  tab.addEventListener('click', () => {
    document.querySelectorAll('.code-tab').forEach(t => {
      t.classList.toggle('is-active', t === tab);
      t.setAttribute('aria-selected', String(t === tab));
    });
    document.querySelectorAll('.os-panel').forEach(p => {
      p.classList.toggle('is-active', p.dataset.panel === tab.dataset.os);
    });
  });
});

/* ---------------- вариант 14 ---------------- */

document.querySelectorAll('.mini-chips').forEach(box => {
  const nums = box.dataset.tasks.split(',').map(Number);
  nums.forEach(n => {
    const t = byNumber.get(n);
    if (!t) return;
    const b = document.createElement('button');
    b.type = 'button';
    b.className = 'mini-chip';
    b.textContent = n;
    b.title = `MPIBegin${n} — ${t.title}`;
    b.addEventListener('click', () => openTask(n, b));
    box.appendChild(b);
  });
});

/* ---------------- запуск ---------------- */

render();
checkRunner();

const hashMatch = location.hash.match(/^#task(\d+)(?:\/(code|input|output|task))?$/);
if (hashMatch) {
  const t = byNumber.get(Number(hashMatch[1]));
  if (t) openTask(t.n, null, hashMatch[2] || 'task');
}
