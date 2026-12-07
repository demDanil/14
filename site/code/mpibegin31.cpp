// MPIBegin31. Вариант 14, модуль 4.
//
// В главном процессе дан набор из 5 чисел. Используя MPI_Bcast, переслать
// этот набор во все подчинённые процессы и вывести в них полученные числа
// в том же порядке.
//
// Запуск:  mpirun -np 4 ./mpibegin31
// Ввод:    1.5 2.5 3.5 4.5 5.5

#include <mpi.h>
#include <cstdio>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    double a[5] = {0, 0, 0, 0, 0};
    if (rank == 0) {
        printf("MPIBegin31: enter 5 doubles: ");
        fflush(stdout);
        for (int i = 0; i < 5; ++i)
            if (scanf("%lf", &a[i]) != 1) a[i] = 0.0;
    }

    MPI_Bcast(a, 5, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    printf("[rank %d] got:", rank);
    for (int i = 0; i < 5; ++i) printf(" %g", a[i]);
    printf("\n");
    fflush(stdout);

    MPI_Finalize();
    return 0;
}
