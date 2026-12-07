// MPIBegin6. Вариант 14, модуль 2.
//
// В каждом процессе дано целое N (> 0) и набор из N чисел.
// В подчинённых процессах чётного ранга вывести сумму набора,
// в процессах нечётного ранга — среднее арифметическое,
// в главном процессе — произведение чисел набора.
//
// Ввод: процесс 0 вводит данные для рангов 0..K-1.
// Для каждого ранга — отдельная строка: N, затем N чисел.
// Если чисел меньше N, выводится ошибка (а не «съезд» данных).
//
// Запуск:  mpirun -np 4 ./mpibegin6
// Ввод:    3 1 2 3
//          4 10 20 30 40
//          2 5 5
//          1 8

#include <mpi.h>
#include <cstdio>
#include <cstdlib>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int n = 0;
    std::vector<double> a;

    if (rank == 0) {
        printf("MPIBegin6: %d processes\n", size);
        printf("For each rank enter one line: N and N numbers.\n");

        auto inputError = [&](int r, const char* what) {
            printf("\n[rank 0] input error for rank %d: %s\n", r, what);
            printf("Example: 3 1 2 3\n");
            fflush(stdout);
            MPI_Abort(MPI_COMM_WORLD, 2);
            std::exit(2);
        };

        char line[8192];
        for (int r = 0; r < size; ++r) {
            printf("  rank %d: N and N numbers: ", r);
            fflush(stdout);

            if (!fgets(line, sizeof line, stdin))
                inputError(r, "ожидалась строка с данными");

            char* end = nullptr;
            long nv = std::strtol(line, &end, 10);
            if (end == line || nv <= 0 || nv > 1000)
                inputError(r, "первое число должно быть N > 0");
            int cnt = static_cast<int>(nv);

            std::vector<double> buf(cnt, 0.0);
            for (int i = 0; i < cnt; ++i) {
                char* prev = end;
                buf[i] = std::strtod(prev, &end);
                if (end == prev) {
                    char msg[128];
                    std::snprintf(msg, sizeof msg,
                                  "ожидалось %d чисел, получено %d", cnt, i);
                    inputError(r, msg);
                }
            }

            if (r == 0) {
                n = cnt;
                a = buf;
            } else {
                MPI_Send(&cnt, 1, MPI_INT, r, 1, MPI_COMM_WORLD);
                MPI_Send(buf.data(), cnt, MPI_DOUBLE, r, 2, MPI_COMM_WORLD);
            }
        }
    } else {
        MPI_Recv(&n, 1, MPI_INT, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        a.resize(n);
        MPI_Recv(a.data(), n, MPI_DOUBLE, 0, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    double s = 0.0;
    for (double v : a) s += v;

    if (rank == 0) {
        double p = 1.0;
        for (double v : a) p *= v;
        printf("[rank 0] product = %g\n", p);
    } else if (rank % 2 == 0) {
        printf("[rank %d] sum = %g\n", rank, s);
    } else {
        printf("[rank %d] average = %g\n", rank, s / n);
    }
    fflush(stdout);

    MPI_Finalize();
    return 0;
}
