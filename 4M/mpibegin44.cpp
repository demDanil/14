// MPIBegin44. Вариант 14, модуль 4.
//
// В каждом процессе дан набор из 3K целых чисел, где K — количество
// процессов. Используя MPI_Alltoall, переслать в каждый процесс три
// очередных числа из каждого набора (в процесс 0 — первые три числа,
// в процесс 1 — следующие три и т. д.). Вывести числа в порядке
// возрастания рангов переславших их процессов.
//
// Запуск:  mpirun -np 4 ./mpibegin44
// Ввод:    для каждого из 4 процессов по 12 чисел.

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int K = size;
    const int N = 3 * K;

    std::vector<int> all;
    if (rank == 0) {
        all.assign(static_cast<size_t>(K) * N, 0);
        printf("MPIBegin44: enter %d ints for each of %d processes (%d each):\n",
               N, K, N);
        for (int r = 0; r < K; ++r) {
            printf("  rank %d: ", r);
            fflush(stdout);
            for (int i = 0; i < N; ++i)
                if (scanf("%d", &all[r * N + i]) != 1) all[r * N + i] = 0;
        }
    }

    std::vector<int> a(N, 0), b(N, 0);
    MPI_Scatter(rank == 0 ? all.data() : nullptr, N, MPI_INT,
                a.data(), N, MPI_INT, 0, MPI_COMM_WORLD);

    MPI_Alltoall(a.data(), 3, MPI_INT, b.data(), 3, MPI_INT, MPI_COMM_WORLD);

    printf("[rank %d] received (by ascending source rank):\n", rank);
    for (int src = 0; src < K; ++src)
        printf("  from rank %d: %d %d %d\n",
               src, b[3 * src], b[3 * src + 1], b[3 * src + 2]);
    fflush(stdout);

    MPI_Finalize();
    return 0;
}
