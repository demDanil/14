// MPIBegin45. Вариант 14, модуль 4.
//
// В каждом процессе дан набор из K(K+1)/2 целых чисел, где K — количество
// процессов. Используя MPI_Alltoallv, переслать в каждый процесс часть чисел
// каждого набора: в процесс R пересылается R+1 очередное число (в процесс 0 —
// первое число каждого набора, в процесс 1 — следующие два и т. д.).
// Вывести полученные числа.
//
// Запуск:  mpirun -np 4 ./mpibegin45
// Ввод:    для каждого из 4 процессов по 10 чисел.

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int K = size;
    const int N = K * (K + 1) / 2;

    std::vector<int> counts(K), displs(K);
    int pos = 0;
    for (int r = 0; r < K; ++r) {
        counts[r] = r + 1;
        displs[r] = pos;
        pos += counts[r];
    }

    std::vector<int> all;
    if (rank == 0) {
        all.assign(static_cast<size_t>(K) * N, 0);
        printf("MPIBegin45: enter %d ints for each of %d processes (%d each):\n",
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

    MPI_Alltoallv(a.data(), counts.data(), displs.data(), MPI_INT,
                  b.data(), counts.data(), displs.data(), MPI_INT,
                  MPI_COMM_WORLD);

    printf("[rank %d] received:\n", rank);
    for (int src = 0; src < K; ++src) {
        printf("  from rank %d:", src);
        for (int i = 0; i < counts[src]; ++i)
            printf(" %d", b[displs[src] + i]);
        printf("\n");
    }
    fflush(stdout);

    MPI_Finalize();
    return 0;
}
