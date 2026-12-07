// MPIBegin88. Вариант 14, модуль 5.
//
// K = 3N, N > 1. В процессах 0, 1, 2 дано по N целых чисел. Определить
// декартову топологию N x 3, функцией MPI_Cart_sub расщепить её на три
// одномерных СТОЛБЦА (процессы 0, 1, 2 — главные в столбцах) и с помощью
// MPI_Scatter переслать по одному числу из главного процесса каждого
// столбца во все процессы этого столбца.
//
// Запуск:  mpirun -np 6 ./mpibegin88     (N = 2)
// Ввод:    rank 0: 2 числа, rank 1: 2 числа, rank 2: 2 числа.

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size % 3 != 0 || size < 6) {
        if (rank == 0)
            printf("Error: number of processes must be 3N, N > 1.\n");
        MPI_Finalize();
        return 1;
    }

    const int N = size / 3;

    std::vector<int> all(static_cast<size_t>(3) * N, 0);
    if (rank == 0) {
        printf("MPIBegin88: enter %d ints for each of ranks 0, 1, 2:\n", N);
        for (int c = 0; c < 3; ++c) {
            printf("  rank %d: ", c);
            fflush(stdout);
            for (int i = 0; i < N; ++i)
                if (scanf("%d", &all[c * N + i]) != 1) all[c * N + i] = 0;
        }
    }

    int dims[2] = {N, 3};
    int periods[2] = {0, 0};
    MPI_Comm cart = MPI_COMM_NULL;
    MPI_Cart_create(MPI_COMM_WORLD, 2, dims, periods, 0, &cart);

    // Оставляем измерение 0 (строки), расщепляем по измерению 1 (столбцы).
    int remain[2] = {1, 0};
    MPI_Comm colComm = MPI_COMM_NULL;
    MPI_Cart_sub(cart, remain, &colComm);

    int csize = 0, crank = 0;
    MPI_Comm_size(colComm, &csize);
    MPI_Comm_rank(colComm, &crank);

    std::vector<int> a(N, 0);
    if (rank == 0)
        for (int i = 0; i < N; ++i) a[i] = all[i];

    // Передаём блоки чисел главным процессам столбцов 1 и 2.
    if (rank == 0) {
        MPI_Send(all.data() + 1 * N, N, MPI_INT, 1, 1, MPI_COMM_WORLD);
        MPI_Send(all.data() + 2 * N, N, MPI_INT, 2, 1, MPI_COMM_WORLD);
    } else if (rank == 1 || rank == 2) {
        MPI_Recv(a.data(), N, MPI_INT, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    int x = 0;
    MPI_Scatter(crank == 0 ? a.data() : nullptr, 1, MPI_INT,
                &x, 1, MPI_INT, 0, colComm);

    printf("[rank %d] column %d, got %d\n", rank, rank % 3, x);
    fflush(stdout);

    MPI_Comm_free(&colComm);
    MPI_Comm_free(&cart);

    MPI_Finalize();
    return 0;
}
