// MPIBegin56. Вариант 14, модуль 3.
//
// В каждом процессе дан набор из K+5 чисел, где K — количество процессов.
// Используя MPI_Scan, найти в процессе ранга R произведения элементов
// с одним и тем же номером для наборов процессов с рангами от 0 до R
// и вывести найденные произведения.
//
// Запуск:  mpirun -np 3 ./mpibegin56
// Ввод: K*(K+5) = 24 числа (по 8 на каждый процесс).

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int n = size + 5;

    std::vector<double> all;
    if (rank == 0) {
        all.assign(static_cast<size_t>(size) * n, 0.0);
        printf("MPIBegin56: enter %d numbers for each of %d processes (%d each):\n",
               n, size, n);
        for (int r = 0; r < size; ++r) {
            printf("  rank %d: ", r);
            fflush(stdout);
            for (int i = 0; i < n; ++i)
                if (scanf("%lf", &all[r * n + i]) != 1) all[r * n + i] = 0.0;
        }
    }

    std::vector<double> a(n, 0.0), res(n, 0.0);
    MPI_Scatter(rank == 0 ? all.data() : nullptr, n, MPI_DOUBLE,
                a.data(), n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    MPI_Scan(a.data(), res.data(), n, MPI_DOUBLE, MPI_PROD, MPI_COMM_WORLD);

    printf("[rank %d] prefix products:", rank);
    for (int i = 0; i < n; ++i) printf(" %g", res[i]);
    printf("\n");
    fflush(stdout);

    MPI_Finalize();
    return 0;
}
