// MPIBegin42. Вариант 14, модуль 4.
//
// В каждом процессе дан набор из R+2 целых чисел, где R — ранг процесса
// (в процессе 0 — 2 числа, в процессе 1 — 3 числа и т. д.). Используя
// MPI_Allgatherv, переслать наборы во все процессы и вывести их в порядке
// возрастания рангов (включая собственный набор).
//
// Запуск:  mpirun -np 4 ./mpibegin42
// Ввод:    всего K(K+3)/2 = 14 чисел (2 + 3 + 4 + 5).

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int K = size;
    const int myn = rank + 2;

    std::vector<int> counts(K), displs(K);
    int total = 0;
    for (int r = 0; r < K; ++r) {
        counts[r] = r + 2;
        displs[r] = total;
        total += counts[r];
    }

    std::vector<int> sendbuf;
    if (rank == 0) {
        sendbuf.assign(total, 0);
        printf("MPIBegin42: enter %d ints (2 for rank 0, 3 for rank 1, ...):\n",
               total);
        int pos = 0;
        for (int r = 0; r < K; ++r) {
            printf("  rank %d (%d numbers): ", r, counts[r]);
            fflush(stdout);
            for (int i = 0; i < counts[r]; ++i)
                if (scanf("%d", &sendbuf[pos++]) != 1) sendbuf[pos - 1] = 0;
        }
    }

    std::vector<int> mine(myn, 0);
    MPI_Scatterv(rank == 0 ? sendbuf.data() : nullptr,
                 counts.data(), displs.data(), MPI_INT,
                 mine.data(), myn, MPI_INT, 0, MPI_COMM_WORLD);

    std::vector<int> all(total, 0);
    MPI_Allgatherv(mine.data(), myn, MPI_INT,
                   all.data(), counts.data(), displs.data(), MPI_INT,
                   MPI_COMM_WORLD);

    printf("[rank %d] all values by ascending rank:\n", rank);
    for (int r = 0; r < K; ++r) {
        printf("  rank %d:", r);
        for (int i = 0; i < counts[r]; ++i)
            printf(" %d", all[displs[r] + i]);
        printf("\n");
    }
    fflush(stdout);

    MPI_Finalize();
    return 0;
}
