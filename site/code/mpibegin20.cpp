// MPIBegin20. Вариант 14, модуль 2.
//
// В каждом процессе даны два целых числа. Переслать первое число в предыдущий
// процесс, а второе — в последующий (для процесса 0 предыдущий — последний,
// для последнего последующий — 0). Вывести в каждом процессе числа,
// полученные от предыдущего и от последующего процесса.
//
// Запуск:  mpirun -np 4 ./mpibegin20
// Ввод:    10 11  20 21  30 31  40 41

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int x1 = 0, x2 = 0;

    if (rank == 0) {
        printf("MPIBegin20: enter two ints for each of %d processes:\n", size);
        for (int r = 0; r < size; ++r) {
            int a = 0, b = 0;
            printf("  rank %d: ", r);
            fflush(stdout);
            if (scanf("%d %d", &a, &b) != 2) { a = 0; b = 0; }
            if (r == 0) {
                x1 = a;
                x2 = b;
            } else {
                int pair[2] = {a, b};
                MPI_Send(pair, 2, MPI_INT, r, 1, MPI_COMM_WORLD);
            }
        }
    } else {
        int pair[2] = {0, 0};
        MPI_Recv(pair, 2, MPI_INT, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        x1 = pair[0];
        x2 = pair[1];
    }

    int prev = (rank - 1 + size) % size;
    int next = (rank + 1) % size;

    int fromNext = 0;   // первое число следующего процесса
    int fromPrev = 0;   // второе число предыдущего процесса
    MPI_Status st;

    // Первое число -> предыдущему, от следующего принимаем его первое число.
    MPI_Sendrecv(&x1, 1, MPI_INT, prev, 0,
                 &fromNext, 1, MPI_INT, next, 0,
                 MPI_COMM_WORLD, &st);

    // Второе число -> следующему, от предыдущего принимаем его второе число.
    MPI_Sendrecv(&x2, 1, MPI_INT, next, 1,
                 &fromPrev, 1, MPI_INT, prev, 1,
                 MPI_COMM_WORLD, &st);

    printf("[rank %d] from prev (rank %d): %d, from next (rank %d): %d\n",
           rank, prev, fromPrev, next, fromNext);
    fflush(stdout);

    MPI_Finalize();
    return 0;
}
