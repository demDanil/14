# -*- coding: utf-8 -*-
"""Генерация данных для сайта-руководства (вариант 14).

Читает исходники 1M..5M, копирует их в site/code и пишет site/js/data.js.
Запуск:  python site/build.py
"""
import json
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SITE = ROOT / 'site'
CODE_DIR = SITE / 'code'

T = []


def task(n, module, title, desc, np, inp, out, note=''):
    T.append(dict(n=n, module=module, title=title, desc=desc, np=np,
                  input=inp.strip('\n'), output=out.strip('\n'), note=note))


# ---------------- Модуль 1 ----------------
task(3, 1, 'Удвоение чисел по рангам',
     'В процессах чётного ранга ввести целое число, нечётного — вещественное. '
     'Каждый процесс выводит удвоенное значение.',
     '4',
     '3\n2.5\n-7\n0.25',
     '''[rank 0] 2 * 3 = 6
[rank 1] 2 * 2.5 = 5
[rank 2] 2 * -7 = -14
[rank 3] 2 * 0.25 = 0.5''')

task(5, 1, 'Сумма или среднее',
     'В каждом процессе N > 0 и набор из N чисел. Чётные ранги выводят сумму, '
     'нечётные — среднее арифметическое.',
     '4',
     '3 1 2 3\n4 10 20 30 40\n2 5 5\n1 8',
     '''[rank 0] sum = 6
[rank 1] average = 25
[rank 2] sum = 10
[rank 3] average = 8''')

# ---------------- Модуль 2 ----------------
task(6, 2, 'Сумма, среднее и произведение',
     'В каждом процессе N и набор из N чисел. У подчинённых чётного ранга — сумма, '
     'нечётного — среднее, у главного — произведение.',
     '4',
     '3 1 2 3\n4 10 20 30 40\n2 5 5\n1 8',
     '''[rank 0] product = 6
[rank 1] average = 25
[rank 2] sum = 10
[rank 3] average = 8''')

task(12, 2, 'Обратная рассылка (MPI_Bsend)',
     'Главный процесс рассылает K−1 чисел подчинённым в обратном порядке: '
     'первое число — последнему процессу и т. д.',
     '4',
     '1.5 2.5 3.5',
     '''[rank 1] got 3.5
[rank 2] got 2.5
[rank 3] got 1.5''')

task(14, 2, 'Одно ненулевое число',
     'В каждом подчинённом процессе целое число, ровно у одного оно не равно нулю. '
     'Оно пересылается в главный; выводятся число и ранг отправителя.',
     '4',
     '0 0 42',
     '''[rank 1] my value is 0
[rank 2] my value is 0
[rank 3] my value is 42 -> sending
[rank 0] got 42 from rank 3''')

task(20, 2, 'Кольцо: соседи',
     'В каждом процессе два целых. Первое пересылается предыдущему, второе — '
     'следующему; выводятся числа от предыдущего и следующего.',
     '4',
     '10 11\n20 21\n30 31\n40 41',
     '''[rank 0] from prev (rank 3): 41, from next (rank 1): 20
[rank 1] from prev (rank 0): 11, from next (rank 2): 30
[rank 2] from prev (rank 1): 21, from next (rank 3): 40
[rank 3] from prev (rank 2): 31, from next (rank 0): 10''')

task(23, 2, 'Обмен по одному числу',
     'В каждом процессе K−1 целых. Каждый процесс отправляет по одному числу всем '
     'остальным и выводит полученные по возрастанию рангов отправителей.',
     '4',
     '1 2 3\n4 5 6\n7 8 9\n10 11 12',
     '''[rank 0] received: 4 (from rank 1) 7 (from rank 2) 10 (from rank 3)
[rank 1] received: 1 (from rank 0) 8 (from rank 2) 11 (from rank 3)
[rank 2] received: 2 (from rank 0) 5 (from rank 1) 12 (from rank 3)
[rank 3] received: 3 (from rank 0) 6 (from rank 1) 9 (from rank 2)''')

task(24, 2, 'Обмен наборами (MPI_Sendrecv)',
     'K чётно. В каждом процессе N (0 < N < 5) и N чисел. Пары 0↔1, 2↔3 '
     'обмениваются наборами через MPI_Sendrecv.',
     '4',
     '3 1 2 3\n2 7 8\n1 5\n4 10 20 30 40',
     '''[rank 0] received 2 numbers from rank 1: 7 8
[rank 1] received 3 numbers from rank 0: 1 2 3
[rank 2] received 4 numbers from rank 3: 10 20 30 40
[rank 3] received 1 numbers from rank 2: 5''')

task(27, 2, 'Упорядочивание по msgtag',
     'В подчинённых L и L пар (A, N), всего 2K пар, номера N образуют 1..2K. '
     'Номер N передаётся в msgtag; главный выводит A по возрастанию N.',
     '4',
     '3  10.5 1  20.5 4  30.5 7\n3  11.5 2  21.5 5  31.5 8\n2  12.5 3  22.5 6',
     '''  N = 1   A = 10.5
  N = 2   A = 11.5
  N = 3   A = 12.5
  N = 4   A = 20.5
  N = 5   A = 21.5
  N = 6   A = 22.5
  N = 7   A = 30.5
  N = 8   A = 31.5''')

task(28, 2, 'Тип числа в msgtag (MPI_Probe)',
     'Главный рассылает K−1 чисел A; T = 0 — int, T = 1 — double. Тип T '
     'передаётся в msgtag, получатель использует MPI_Probe с MPI_ANY_TAG.',
     '4',
     '0 100\n1 2.5\n0 -7',
     '''[rank 1] got INT 100
[rank 2] got DOUBLE 2.5
[rank 3] got INT -7''')

# ---------------- Модуль 3 ----------------
task(49, 3, 'Минимумы по позициям',
     'В каждом процессе K+5 чисел. MPI_Reduce с MPI_MIN ищет минимум по каждой '
     'позиции; минимумы выводятся в главном процессе.',
     '3',
     '5 3 9 1 7 2 8 4\n6 1 8 2 5 3 9 0\n4 2 7 3 6 1 5 2',
     '''[rank 0] minima by position:
  position 0: 4
  position 1: 1
  position 2: 7
  position 3: 1
  position 4: 5
  position 5: 1
  position 6: 5
  position 7: 0''')

task(55, 3, 'Минимумы порциями',
     'В каждом процессе K(K+3)/2 целых. MPI_Reduce_scatter с MPI_MIN; порции '
     '2, 3, …, K+1 минимумов раздаются процессам 0..K−1.',
     '3',
     '5 3 9 1 7 2 8 4 6\n6 1 8 2 5 3 9 0 7\n4 2 7 3 6 1 5 2 8',
     '''[rank 0] minima: 4 1
[rank 1] minima: 7 1 5
[rank 2] minima: 1 5 0 6''')

task(56, 3, 'Префиксные произведения',
     'В каждом процессе K+5 чисел. MPI_Scan с MPI_PROD: процесс R получает '
     'произведения элементов наборов рангов 0..R.',
     '3',
     '1 2 1 2 1 2 1 2\n2 1 2 1 2 1 2 1\n1 3 1 3 1 3 1 3',
     '''[rank 0] prefix products: 1 2 1 2 1 2 1 2
[rank 1] prefix products: 2 2 2 2 2 2 2 2
[rank 2] prefix products: 2 6 2 6 2 6 2 6''')

task(58, 3, 'Тройки через MPI_Bcast',
     'В главном процессе K−1 тройка целых. Производный тип из трёх int и '
     'MPI_Bcast: все тройки попадают в каждый подчинённый процесс.',
     '4',
     '1 2 3\n4 5 6\n7 8 9',
     '''[rank 1] all triples in the original order:
  1: (1, 2, 3)
  2: (4, 5, 6)
  3: (7, 8, 9)''',
     'Ранги 2 и 3 выводят такие же три строки.')

task(60, 3, 'Сбор троек (MPI_Gather)',
     'В каждом подчинённом процессе тройка целых. MPI_Gather собирает их в '
     'главный процесс; вывод по возрастанию рангов.',
     '4',
     '10 11 12\n20 21 22\n30 31 32',
     '''[rank 0] triples in ascending rank order:
  rank 1: (10, 11, 12)
  rank 2: (20, 21, 22)
  rank 3: (30, 31, 32)''')

task(61, 3, 'Тройки int / int / double',
     'В главном K−1 тройка (int, int, double). Производный тип, построенный '
     'через MPI_Type_create_struct, и MPI_Bcast во все подчинённые процессы.',
     '4',
     '1 2 3.5\n4 5 6.5\n7 8 9.5',
     '''[rank 1] all triples in the original order:
  1: (1, 2, 3.5)
  2: (4, 5, 6.5)
  3: (7, 8, 9.5)''',
     'Ранги 2 и 3 выводят такие же три строки.')

task(64, 3, 'Allgather троек',
     'В каждом процессе тройка (int, double, int). MPI_Allgather пересылает '
     'данные во все процессы; каждый выводит все тройки по возрастанию рангов.',
     '3',
     '1 1.5 2\n3 3.5 4\n5 5.5 6',
     '''[rank 0] all triples by ascending rank:
  rank 0: (1, 1.5, 2)
  rank 1: (3, 3.5, 4)
  rank 2: (5, 5.5, 6)''',
     'Каждый процесс выводит этот же блок.')

task(67, 3, 'Упаковка + MPI_Scatter',
     'В главном K−1 тройка (int, double, int). Каждая тройка упаковывается '
     'MPI_Pack, затем MPI_Scatter раздаёт по одной тройке подчинённым.',
     '4',
     '1 1.5 2\n3 3.5 4\n5 5.5 6',
     '''[rank 1] my triple: (1, 1.5, 2)
[rank 2] my triple: (3, 3.5, 4)
[rank 3] my triple: (5, 5.5, 6)''')

task(69, 3, 'Упаковка + MPI_Gather',
     'В каждом подчинённом процессе (int, int, double). MPI_Pack и MPI_Gather '
     'собирают тройки в главный процесс.',
     '4',
     '10 11 1.5\n20 21 2.5\n30 31 3.5',
     '''[rank 0] triples in ascending rank order:
  rank 1: (10, 11, 1.5)
  rank 2: (20, 21, 2.5)
  rank 3: (30, 31, 3.5)''')

# ---------------- Модуль 4 ----------------
task(31, 4, 'Broadcast пяти чисел',
     'В главном процессе 5 чисел. MPI_Bcast пересылает набор во все процессы.',
     '4',
     '1.5 2.5 3.5 4.5 5.5',
     '''[rank 0] got: 1.5 2.5 3.5 4.5 5.5
[rank 1] got: 1.5 2.5 3.5 4.5 5.5
[rank 2] got: 1.5 2.5 3.5 4.5 5.5
[rank 3] got: 1.5 2.5 3.5 4.5 5.5''')

task(35, 4, 'Scatter по одному числу',
     'В главном K чисел. MPI_Scatter пересылает по одному числу в каждый '
     'процесс, включая главный.',
     '4',
     '100 200 300 400',
     '''[rank 0] got 100
[rank 1] got 200
[rank 2] got 300
[rank 3] got 400''')

task(39, 4, 'Scatterv с перекрытием',
     'В главном K+2 числа. MPI_Scatterv: процессу ранга R достаются числа '
     'с номерами R+1 … R+3 (тройки перекрываются).',
     '4',
     '1 2 3 4 5 6',
     '''[rank 0] got: 1 2 3
[rank 1] got: 2 3 4
[rank 2] got: 3 4 5
[rank 3] got: 4 5 6''')

task(42, 4, 'Allgatherv наборов',
     'В процессе ранга R — R+2 целых. MPI_Allgatherv собирает все наборы '
     'в каждом процессе; вывод по возрастанию рангов.',
     '4',
     '1 2\n3 4 5\n6 7 8 9\n10 11 12 13 14',
     '''[rank 0] all values by ascending rank:
  rank 0: 1 2
  rank 1: 3 4 5
  rank 2: 6 7 8 9
  rank 3: 10 11 12 13 14''',
     'Каждый процесс выводит этот же блок.')

task(44, 4, 'Alltoall по три числа',
     'В каждом процессе 3K целых. MPI_Alltoall пересылает в процесс r три '
     'очередных числа из каждого набора.',
     '4',
     '1 2 3 4 5 6 7 8 9 10 11 12\n21 22 23 24 25 26 27 28 29 30 31 32\n'
     '41 42 43 44 45 46 47 48 49 50 51 52\n61 62 63 64 65 66 67 68 69 70 71 72',
     '''[rank 0] received (by ascending source rank):
  from rank 0: 1 2 3
  from rank 1: 21 22 23
  from rank 2: 41 42 43
  from rank 3: 61 62 63''',
     'Остальные ранги получают свои блоки: у ранга 1 — 4 5 6, 24 25 26, …')

task(45, 4, 'Alltoallv порциями',
     'В каждом процессе K(K+1)/2 целых. В процесс R пересылается R+1 очередное '
     'число из каждого набора.',
     '4',
     '1 2 3 4 5 6 7 8 9 10\n11 12 13 14 15 16 17 18 19 20\n'
     '21 22 23 24 25 26 27 28 29 30\n31 32 33 34 35 36 37 38 39 40',
     '''[rank 0] received:
  from rank 0: 1
  from rank 1: 11
  from rank 2: 21
  from rank 3: 31''',
     'У ранга 1 — по два числа от каждого источника, у ранга 3 — по четыре.')

task(71, 4, 'Коммуникатор чётных рангов',
     'Новый коммуникатор из процессов чётного ранга создаётся через '
     'MPI_Comm_group, MPI_Group_incl и MPI_Comm_create; MPI_Scatter раздаёт числа.',
     '4',
     '10 20',
     '''[rank 0] even-comm rank 0: got 10
[rank 1] odd rank, not in the new communicator
[rank 2] even-comm rank 1: got 20
[rank 3] odd rank, not in the new communicator''')

task(74, 4, 'Редукция в новом коммуникаторе',
     'В каждом процессе чётного ранга набор из трёх double. Новый коммуникатор '
     'и MPI_Reduce с MPI_MIN; минимумы выводятся в главном.',
     '4',
     '1 2 3\n4 5 6',
     '''[rank 0] minima: 1 2 3''')

task(77, 4, 'Сбор в первый процесс с N = 1',
     'В каждом процессе N ∈ {0, 1}; при N = 1 дано A. MPI_Comm_split и '
     'MPI_Gather собирают все A в первый процесс с N = 1.',
     '4',
     '0\n1 2.5\n0\n1 7.5',
     '''[rank 0] N=0, skipped
[rank 1] first N=1 process; collected values:
  rank 1: 2.5
  rank 3: 7.5
[rank 2] N=0, skipped''')

task(78, 4, 'Сбор в последний процесс с N = 1',
     'То же, что задание 77, но числа A собираются в последний процесс с N = 1.',
     '4',
     '1 2.5\n0\n1 7.5\n0',
     '''[rank 0] N=0, skipped
[rank 2] N=0, skipped
[rank 3] last N=1 process; collected values:
  rank 1: 2.5
  rank 3: 7.5''',
     'Ранг 1 — первый процесс с N=1, он не корень Gather и ничего не печатает.')

task(80, 4, 'Allgather в группах',
     'В каждом процессе N ∈ {1, 2} и целое A. MPI_Comm_split делит процессы '
     'на две группы; MPI_Allgather пересылает A внутри каждой группы.',
     '4',
     '1 100\n2 200\n1 300\n2 400',
     '''[rank 0, N=1] values from N=1 group (ascending rank):
  rank 0: 100
  rank 2: 300
[rank 1, N=2] values from N=2 group (ascending rank):
  rank 1: 200
  rank 3: 400''',
     'Ранги 2 и 3 выводят те же значения для своих групп.')

# ---------------- Модуль 5 ----------------
task(84, 5, 'Решётка N × K/N',
     'В главном N (2 ≤ N ≤ K). Для первых N·(K/N) процессов строится декартова '
     'решётка N × (K/N); каждый включённый процесс выводит координаты.',
     '6',
     '3',
     '''[rank 0] cartesian coords = (0, 0)
[rank 1] cartesian coords = (0, 1)
[rank 2] cartesian coords = (1, 0)
[rank 3] cartesian coords = (1, 1)
[rank 4] cartesian coords = (2, 0)
[rank 5] cartesian coords = (2, 1)''')

task(88, 5, 'Столбцы N × 3',
     'K = 3N; в процессах 0, 1, 2 — по N целых. Решётка N × 3, MPI_Cart_sub '
     'делит её на три столбца, лидер каждого рассылает числа через MPI_Scatter.',
     '6',
     '1 2\n3 4\n5 6',
     '''[rank 0] column 0, got 1
[rank 1] column 1, got 3
[rank 2] column 2, got 5
[rank 3] column 0, got 2
[rank 4] column 1, got 4
[rank 5] column 2, got 6''')

task(90, 5, 'Матрицы 2 × 2',
     'K = 8 или 12; решётка 2 × 2 × K/4, MPI_Cart_sub выделяет K/4 матриц '
     '2 × 2, лидер каждой собирает числа через MPI_Gather.',
     '8',
     '1 2 3 4 5 6 7 8',
     '''[rank 0] matrix (third coord = 0), values:
  rank 0: 1
  rank 2: 3
  rank 4: 5
  rank 6: 7
[rank 1] matrix (third coord = 1), values:
  rank 1: 2
  rank 3: 4
  rank 5: 6
  rank 7: 8''')

task(94, 5, 'Периодичность по второму измерению',
     'В главном M, N (M·N ≤ K) и пары X, Y для процессов 0..M·N−1. Решётка '
     'M × N периодична по второму измерению; выводится ранг с координатами (X, Y) '
     'или −1.',
     '4',
     '2 2\n0 0\n1 1\n1 2\n-1 0',
     '''[rank 0] rank at (0, 0) = 0
[rank 1] rank at (1, 1) = 3
[rank 2] rank at (1, 2) = 2
[rank 3] rank at (-1, 0) = -1''')

task(96, 5, 'Циклический сдвиг в строке',
     'K = 2N; в каждом процессе A. Решётка 2 × N, строки замкнуты в кольцо; '
     'MPI_Cart_shift и MPI_Sendrecv выполняют сдвиг на 1.',
     '4',
     '1.5 2.5 3.5 4.5',
     '''[rank 0, row 0] sent 1.5 to rank 1, received 2.5 from rank 1
[rank 1, row 0] sent 2.5 to rank 0, received 1.5 from rank 0
[rank 2, row 1] sent 3.5 to rank 3, received 4.5 from rank 3
[rank 3, row 1] sent 4.5 to rank 2, received 3.5 from rank 2''')

task(100, 5, 'Граф-звезда',
     'K = 3N+1; MPI_Graph_create строит N-лучевую звезду: тройки (R, R+1, R+2) '
     'связаны внутри, ранги, кратные 3, — с центром 0. Обмен с соседями через '
     'MPI_Sendrecv.',
     '7',
     '1 2 3 4 5 6 7',
     '''[rank 0] A = 1, received from neighbors: 4 (from rank 3) 7 (from rank 6)
[rank 1] A = 2, received from neighbors: 3 (from rank 2) 4 (from rank 3)
[rank 2] A = 3, received from neighbors: 2 (from rank 1) 4 (from rank 3)
[rank 3] A = 4, received from neighbors: 1 (from rank 0) 2 (from rank 1) 3 (from rank 2)
[rank 4] A = 5, received from neighbors: 6 (from rank 5) 7 (from rank 6)
[rank 5] A = 6, received from neighbors: 5 (from rank 4) 7 (from rank 6)
[rank 6] A = 7, received from neighbors: 1 (from rank 0) 5 (from rank 4) 6 (from rank 5)''')


def write_inputs(tasks):
    mod_names = {
        1: 'Процессы и их ранги',
        2: 'Обмен «точка-точка»',
        3: 'Редукция и производные типы',
        4: 'Коллективные операции и коммуникаторы',
        5: 'Виртуальные топологии',
    }
    lines = [
        '# Что вводить в каждом задании (вариант 14)',
        '',
        'Общие правила:',
        '',
        '* Все данные вводит **процесс 0** (под `mpiexec`/`mpirun` stdin есть только у него),',
        '  поэтому приглашения в терминале идут подряд, а не в четырёх окнах.',
        '* В примерах **одна строка = данные одного процесса** (в порядке рангов).',
        '  Для заданий 5 и 6 строка обязательна: N, затем ровно N чисел —',
        '  иначе программа сообщит об ошибке. Для остальных заданий порядок',
        '  чисел и переводы строк не важны.',
        '* `-np` — число процессов. Если поставить другое `-np`, количество чисел',
        '  меняется по формуле, указанной в задании.',
        '* Запуск: `mpiexec -n <np> .\\mpibeginNN.exe` (Windows) или',
        '  `mpirun -np <np> ./mpibeginNN` (Linux).',
        '',
        '---',
        '',
    ]
    for module in range(1, 6):
        lines.append(f'## Модуль {module} — {mod_names[module]}')
        lines.append('')
        for t in [x for x in tasks if x['module'] == module]:
            lines.append(f"### MPIBegin{t['n']} — `-np {t['np']}`")
            lines.append('')
            lines.append(t['desc'])
            lines.append('')
            lines.append('```')
            lines.extend(t['input'].split('\n'))
            lines.append('```')
            lines.append('')
            if t.get('note'):
                lines.append(f"_{t['note']}_")
                lines.append('')
    lines += [
        '---',
        '',
        '## Быстрая шпаргалка по `-np`',
        '',
        '| Задание | `-np` |',
        '|---|---|',
    ]
    for t in tasks:
        lines.append(f"| {t['n']} | {t['np']} |")
    lines.append('')
    (ROOT / 'INPUTS.md').write_text('\n'.join(lines), encoding='utf-8')


def main():
    CODE_DIR.mkdir(parents=True, exist_ok=True)
    (SITE / 'js').mkdir(parents=True, exist_ok=True)

    for t in T:
        src = ROOT / f"{t['module']}M" / f"mpibegin{t['n']}.cpp"
        if not src.exists():
            raise SystemExit(f'not found: {src}')
        text = src.read_text(encoding='utf-8')
        t['code'] = text
        t['file'] = f"code/mpibegin{t['n']}.cpp"
        shutil.copyfile(src, CODE_DIR / src.name)

    full = json.loads((SITE / 'full_tasks.json').read_text(encoding='utf-8'))
    explain = json.loads((SITE / 'explain.json').read_text(encoding='utf-8'))
    for t in T:
        key = str(t['n'])
        text = full.get(key, t['desc'])
        t['full'] = text.replace('процессовполучателей', 'процессов-получателей')
        t['what'] = explain[key]['what']
        t['out'] = explain[key]['out']

    T.sort(key=lambda x: x['n'])
    payload = json.dumps(T, ensure_ascii=False, indent=1)
    out = SITE / 'js' / 'data.js'
    out.write_text('window.MPI_TASKS = ' + payload + ';\n', encoding='utf-8')
    write_inputs(T)
    print(f'tasks: {len(T)}')
    print(f'data:  {out} ({out.stat().st_size} bytes)')
    print(f'code:  {len(list(CODE_DIR.glob("*.cpp")))} files')
    print('inputs: INPUTS.md')


if __name__ == '__main__':
    main()
