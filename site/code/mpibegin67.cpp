// MPIBegin67. Вариант 14, модуль 3.
//
// В главном процессе дана K-1 тройка чисел: первое и третье — целые,
// второе — вещественное. Используя функции упаковки MPI_Pack/MPI_Unpack
// и одну коллективную операцию (MPI_Scatter), переслать по одной тройке
// в каждый подчинённый процесс и вывести их в том же порядке.
//
// Запуск:  mpirun -np 4 ./mpibegin67
// Ввод:    1 1.5 2   3 3.5 4   5 5.5 6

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

    std::vector<char> sendbuf(static_cast<size_t>(size) * packSize, 0);

    if (rank == 0) {
        printf("MPIBegin67: enter %d triples (int double int):\n", size - 1);
        for (int r = 1; r < size; ++r) {
            int a = 0, c = 0;
            double b = 0.0;
            printf("  rank %d: ", r);
            fflush(stdout);
            if (scanf("%d %lf %d", &a, &b, &c) != 3) { a = c = 0; b = 0.0; }

            int pos = 0;
            char* block = sendbuf.data() + static_cast<size_t>(r) * packSize;
            MPI_Pack(&a, 1, MPI_INT, block, packSize, &pos, MPI_COMM_WORLD);
            MPI_Pack(&b, 1, MPI_DOUBLE, block, packSize, &pos, MPI_COMM_WORLD);
            MPI_Pack(&c, 1, MPI_INT, block, packSize, &pos, MPI_COMM_WORLD);
        }
    }

    std::vector<char> recvbuf(packSize, 0);
    MPI_Scatter(sendbuf.data(), packSize, MPI_PACKED,
                recvbuf.data(), packSize, MPI_PACKED, 0, MPI_COMM_WORLD);

    if (rank > 0) {
        int pos = 0, a = 0, c = 0;
        double b = 0.0;
        MPI_Unpack(recvbuf.data(), packSize, &pos, &a, 1, MPI_INT, MPI_COMM_WORLD);
        MPI_Unpack(recvbuf.data(), packSize, &pos, &b, 1, MPI_DOUBLE, MPI_COMM_WORLD);
        MPI_Unpack(recvbuf.data(), packSize, &pos, &c, 1, MPI_INT, MPI_COMM_WORLD);
        printf("[rank %d] my triple: (%d, %g, %d)\n", rank, a, b, c);
        fflush(stdout);
    }

    MPI_Finalize();
    return 0;
}
