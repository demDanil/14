// MPIBegin28. Вариант 14, модуль 2.
//
// В главном процессе дан набор пар (T, A); количество пар равно числу
// подчинённых процессов. T — целое 0 или 1; A — целое при T = 0 и
// вещественное при T = 1. Переслать по одному числу A в каждый подчинённый
// процесс и вывести полученные числа. Тип T передаётся в параметре msgtag,
// для его получения используется MPI_Probe с MPI_ANY_TAG.
//
// Запуск:  mpirun -np 4 ./mpibegin28
// Ввод:    0 100   1 2.5   0 -7

#include <mpi.h>
#include <cstdio>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        printf("MPIBegin28: enter %d pairs (T A), T = 0 (int) or 1 (double):\n",
               size - 1);
        for (int i = 1; i < size; ++i) {
            int T = 0;
            printf("  rank %d: ", i);
            fflush(stdout);
            if (scanf("%d", &T) != 1 || (T != 0 && T != 1)) T = 0;

            if (T == 0) {
                int A = 0;
                if (scanf("%d", &A) != 1) A = 0;
                MPI_Send(&A, 1, MPI_INT, i, 0, MPI_COMM_WORLD);
            } else {
                double A = 0.0;
                if (scanf("%lf", &A) != 1) A = 0.0;
                MPI_Send(&A, 1, MPI_DOUBLE, i, 1, MPI_COMM_WORLD);
            }
        }
    } else {
        MPI_Status st;
        MPI_Probe(0, MPI_ANY_TAG, MPI_COMM_WORLD, &st);

        if (st.MPI_TAG == 0) {
            int x = 0;
            MPI_Recv(&x, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            printf("[rank %d] got INT %d\n", rank, x);
        } else {
            double x = 0.0;
            MPI_Recv(&x, 1, MPI_DOUBLE, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            printf("[rank %d] got DOUBLE %g\n", rank, x);
        }
        fflush(stdout);
    }

    MPI_Finalize();
    return 0;
}
