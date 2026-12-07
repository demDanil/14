// MPIBegin55. Вариант 14, модуль 3.
//
// В каждом процессе дан набор из K(K+3)/2 целых чисел, где K — количество
// процессов. Используя MPI_Reduce_scatter, найти минимальные значения среди
// элементов наборов с одним и тем же номером и переслать первые два минимума
// в процесс 0, следующие три — в процесс 1, ..., последние K+1 минимумов —
// в процесс K-1. Вывести в каждом процессе полученные данные.
//
// Запуск:  mpirun -np 3 ./mpibegin55     (K(K+3)/2 = 9 чисел на процесс)

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int K = size;
    const int n = K * (K + 3) / 2;       // длина набора в каждом процессе

    std::vector<double> all;
    if (rank == 0) {
        all.assign(static_cast<size_t>(K) * n, 0.0);
        printf("MPIBegin55: enter %d ints for each of %d processes (%d each):\n",
               n, K, n);
        for (int r = 0; r < K; ++r) {
            printf("  rank %d: ", r);
            fflush(stdout);
            for (int i = 0; i < n; ++i)
                if (scanf("%lf", &all[r * n + i]) != 1) all[r * n + i] = 0.0;
        }
    }

    std::vector<double> a(n, 0.0);
    MPI_Scatter(rank == 0 ? all.data() : nullptr, n, MPI_DOUBLE,
                a.data(), n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    std::vector<int> counts(K);
    for (int r = 0; r < K; ++r) counts[r] = r + 2;   // 2, 3, ..., K+1
    std::vector<double> part(counts[rank], 0.0);

    MPI_Reduce_scatter(a.data(), part.data(), counts.data(), MPI_DOUBLE,
                       MPI_MIN, MPI_COMM_WORLD);

    printf("[rank %d] minima:", rank);
    for (double v : part) printf(" %g", v);
    printf("\n");
    fflush(stdout);

    MPI_Finalize();
    return 0;
}
