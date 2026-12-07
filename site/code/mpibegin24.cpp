// MPIBegin24. Вариант 14, модуль 2.
//
// Количество процессов — чётное число. В каждом процессе дано целое N
// (0 < N < 5) и набор из N чисел. С помощью MPI_Sendrecv обменять исходными
// наборами между парами процессов 0 и 1, 2 и 3 и т. д.
// В каждом процессе вывести полученный набор.
//
// Запуск:  mpirun -np 4 ./mpibegin24
// Ввод:    3 1 2 3   2 7 8   1 5   4 10 20 30 40

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size % 2 != 0) {
        if (rank == 0) printf("Error: number of processes must be even.\n");
        MPI_Finalize();
        return 1;
    }

    int n = 1;
    std::vector<int> a;

    if (rank == 0) {
        printf("MPIBegin24: for each of %d processes enter N (1..4) and N ints:\n",
               size);
        for (int r = 0; r < size; ++r) {
            int cnt = 1;
            printf("  rank %d: ", r);
            fflush(stdout);
            if (scanf("%d", &cnt) != 1 || cnt <= 0 || cnt >= 5) cnt = 1;
            std::vector<int> buf(cnt, 0);
            for (int i = 0; i < cnt; ++i)
                if (scanf("%d", &buf[i]) != 1) buf[i] = 0;

            if (r == 0) {
                n = cnt;
                a = buf;
            } else {
                MPI_Send(&cnt, 1, MPI_INT, r, 1, MPI_COMM_WORLD);
                MPI_Send(buf.data(), cnt, MPI_INT, r, 2, MPI_COMM_WORLD);
            }
        }
    } else {
        MPI_Recv(&n, 1, MPI_INT, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        a.resize(n);
        MPI_Recv(a.data(), n, MPI_INT, 0, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    const int partner = (rank % 2 == 0) ? rank + 1 : rank - 1;
    MPI_Status st;

    int m = 0;
    MPI_Sendrecv(&n, 1, MPI_INT, partner, 10,
                 &m, 1, MPI_INT, partner, 10,
                 MPI_COMM_WORLD, &st);
    if (m < 0 || m > 1000) m = 0;

    std::vector<int> b(m, 0);
    MPI_Sendrecv(a.data(), n, MPI_INT, partner, 11,
                 b.data(), m, MPI_INT, partner, 11,
                 MPI_COMM_WORLD, &st);

    printf("[rank %d] received %d numbers from rank %d:", rank, m, partner);
    for (int v : b) printf(" %d", v);
    printf("\n");
    fflush(stdout);

    MPI_Finalize();
    return 0;
}
