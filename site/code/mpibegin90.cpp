// MPIBegin90. Вариант 14, модуль 5.
//
// K = 8 или 12, в каждом процессе дано целое число. Определить декартову
// топологию 2 x 2 x K/4 (порядок нумерации прежний). Решётка
// интерпретируется как K/4 матриц размера 2 x 2 (в одну матрицу входят
// процессы с одинаковой третьей координатой). С помощью MPI_Cart_sub
// расщепить решётку на эти матрицы; одной коллективной операцией (MPI_Gather)
// собрать в главный процесс каждой матрицы числа из процессов этой матрицы
// и вывести их.
//
// Запуск:  mpirun -np 8 ./mpibegin90
// Ввод:    8 целых чисел (по одному на процесс).

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size != 8 && size != 12) {
        if (rank == 0)
            printf("Error: number of processes must be 8 or 12.\n");
        MPI_Finalize();
        return 1;
    }

    const int K = size;
    const int layers = K / 4;

    int dims[3] = {2, 2, layers};
    int periods[3] = {0, 0, 0};
    MPI_Comm cart = MPI_COMM_NULL;
    MPI_Cart_create(MPI_COMM_WORLD, 3, dims, periods, 0, &cart);

    // Оставляем измерения 0 и 1 (матрица 2x2), расщепляем по измерению 2.
    int remain[3] = {1, 1, 0};
    MPI_Comm matComm = MPI_COMM_NULL;
    MPI_Cart_sub(cart, remain, &matComm);

    int msize = 0, mrank = 0;
    MPI_Comm_size(matComm, &msize);
    MPI_Comm_rank(matComm, &mrank);

    std::vector<int> all(K, 0);
    if (rank == 0) {
        printf("MPIBegin90: enter %d ints (one per process): ", K);
        fflush(stdout);
        for (int i = 0; i < K; ++i)
            if (scanf("%d", &all[i]) != 1) all[i] = 0;
    }

    int A = 0;
    MPI_Scatter(rank == 0 ? all.data() : nullptr, 1, MPI_INT,
                &A, 1, MPI_INT, 0, MPI_COMM_WORLD);

    std::vector<int> got(msize, 0);
    MPI_Gather(&A, 1, MPI_INT,
               mrank == 0 ? got.data() : nullptr, 1, MPI_INT,
               0, matComm);

    if (mrank == 0) {
        int coords[3] = {0, 0, 0};
        MPI_Cart_coords(cart, rank, 3, coords);
        printf("[rank %d] matrix (third coord = %d), values:\n", rank, coords[2]);
        for (int t = 0; t < msize; ++t)
            printf("  rank %d: %d\n", coords[2] + t * layers, got[t]);
        fflush(stdout);
    }

    MPI_Comm_free(&matComm);
    MPI_Comm_free(&cart);

    MPI_Finalize();
    return 0;
}
