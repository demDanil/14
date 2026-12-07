// MPIBegin39. Вариант 14, модуль 4.
//
// В главном процессе дан набор из K+2 чисел, где K — количество процессов.
// Используя MPI_Scatterv, переслать в каждый процесс три числа: в процесс
// ранга R пересылаются числа с номерами от R+1 до R+3 (в процесс 0 — первые
// три числа, в процесс 1 — числа со второго по четвёртое и т. д.).
// В каждом процессе вывести полученные числа.
//
// Запуск:  mpirun -np 4 ./mpibegin39
// Ввод:    1 2 3 4 5 6   (K+2 = 6 чисел)

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int K = size;
    std::vector<double> a(K + 2, 0.0);
    std::vector<int> counts(K, 3), displs(K, 0);
    for (int r = 0; r < K; ++r) displs[r] = r;   // блок ранга R начинается с R

    if (rank == 0) {
        printf("MPIBegin39: enter %d doubles: ", K + 2);
        fflush(stdout);
        for (int i = 0; i < K + 2; ++i)
            if (scanf("%lf", &a[i]) != 1) a[i] = 0.0;
    }

    double part[3] = {0, 0, 0};
    MPI_Scatterv(rank == 0 ? a.data() : nullptr, counts.data(), displs.data(),
                 MPI_DOUBLE, part, 3, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    printf("[rank %d] got: %g %g %g\n", rank, part[0], part[1], part[2]);
    fflush(stdout);

    MPI_Finalize();
    return 0;
}
