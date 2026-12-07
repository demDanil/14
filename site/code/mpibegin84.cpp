// MPIBegin84. Вариант 14, модуль 5.
//
// В главном процессе дано целое N (> 1), не превосходящее количества
// процессов K. Переслать N во все процессы, после чего определить декартову
// топологию для НАЧАЛЬНОЙ ЧАСТИ процессов в виде матрицы размера
// N x (K/N) (деление нацело, порядок нумерации прежний).
// Для каждого процесса, включённого в топологию, вывести его координаты.
//
// Запуск:  mpirun -np 6 ./mpibegin84
// Ввод:    3

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = 2;
    if (rank == 0) {
        printf("MPIBegin84: K = %d, enter N (2..%d): ", size, size);
        fflush(stdout);
        if (scanf("%d", &N) != 1) N = 2;
        if (N < 2) N = 2;
        if (N > size) N = size;
    }
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    const int M = size / N;          // число столбцов
    const int used = N * M;          // столько процессов войдёт в топологию

    // Коммуникатор из первых used процессов; вызов коллективный для всех.
    MPI_Comm tmp = MPI_COMM_NULL;
    MPI_Comm_split(MPI_COMM_WORLD, (rank < used) ? 0 : MPI_UNDEFINED, rank, &tmp);

    if (tmp != MPI_COMM_NULL) {
        int dims[2] = {N, M};
        int periods[2] = {0, 0};
        MPI_Comm cart = MPI_COMM_NULL;
        MPI_Cart_create(tmp, 2, dims, periods, 0, &cart);

        int crank = 0;
        MPI_Comm_rank(cart, &crank);
        int coords[2] = {0, 0};
        MPI_Cart_coords(cart, crank, 2, coords);

        printf("[rank %d] cartesian coords = (%d, %d)\n", rank,
               coords[0], coords[1]);
        fflush(stdout);

        MPI_Comm_free(&cart);
        MPI_Comm_free(&tmp);
    } else {
        printf("[rank %d] not included in the %dx%d topology\n", rank, N, M);
        fflush(stdout);
    }

    MPI_Finalize();
    return 0;
}
