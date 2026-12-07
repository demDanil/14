// MPIBegin69. Вариант 14, модуль 3.
//
// В каждом подчинённом процессе даны три числа: два целых и одно
// вещественное. Используя функции упаковки MPI_Pack/MPI_Unpack и одну
// коллективную операцию (MPI_Gather), переслать числа из подчинённых
// процессов в главный и вывести их в порядке возрастания рангов.
//
// Запуск:  mpirun -np 4 ./mpibegin69
// Ввод:    10 11 1.5   20 21 2.5   30 31 3.5   (для рангов 1, 2, 3)

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int intsSize = 0, doubleSize = 0;
    MPI_Pack_size(2, MPI_INT, MPI_COMM_WORLD, &intsSize);
    MPI_Pack_size(1, MPI_DOUBLE, MPI_COMM_WORLD, &doubleSize);
    const int packSize = intsSize + doubleSize;

    std::vector<char> sbuf(packSize, 0);
    std::vector<char> rbuf;

    if (rank == 0) {
        rbuf.assign(static_cast<size_t>(size) * packSize, 0);
        printf("MPIBegin69: enter one triple (int int double) for each of %d processes:\n",
               size - 1);
        for (int r = 1; r < size; ++r) {
            int a = 0, b = 0;
            double c = 0.0;
            printf("  rank %d: ", r);
            fflush(stdout);
            if (scanf("%d %d %lf", &a, &b, &c) != 3) { a = b = 0; c = 0.0; }

            int pos = 0;
            char* block = rbuf.data() + static_cast<size_t>(r) * packSize;
            MPI_Pack(&a, 1, MPI_INT, block, packSize, &pos, MPI_COMM_WORLD);
            MPI_Pack(&b, 1, MPI_INT, block, packSize, &pos, MPI_COMM_WORLD);
            MPI_Pack(&c, 1, MPI_DOUBLE, block, packSize, &pos, MPI_COMM_WORLD);
        }
    }

    MPI_Gather(sbuf.data(), packSize, MPI_PACKED,
               rank == 0 ? rbuf.data() : nullptr, packSize, MPI_PACKED,
               0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("[rank 0] triples in ascending rank order:\n");
        for (int r = 1; r < size; ++r) {
            int pos = 0, a = 0, b = 0;
            double c = 0.0;
            char* block = rbuf.data() + static_cast<size_t>(r) * packSize;
            MPI_Unpack(block, packSize, &pos, &a, 1, MPI_INT, MPI_COMM_WORLD);
            MPI_Unpack(block, packSize, &pos, &b, 1, MPI_INT, MPI_COMM_WORLD);
            MPI_Unpack(block, packSize, &pos, &c, 1, MPI_DOUBLE, MPI_COMM_WORLD);
            printf("  rank %d: (%d, %d, %g)\n", r, a, b, c);
        }
        fflush(stdout);
    }

    MPI_Finalize();
    return 0;
}
