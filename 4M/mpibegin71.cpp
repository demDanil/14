// MPIBegin71. Вариант 14, модуль 4.
//
// В главном процессе дан набор из K целых чисел, где K — количество
// процессов чётного ранга. С помощью MPI_Comm_group, MPI_Group_incl и
// MPI_Comm_create создать новый коммуникатор, включающий процессы чётного
// ранга. Используя одну коллективную операцию (MPI_Scatter), переслать
// по одному числу в каждый процесс чётного ранга и вывести полученные числа.
//
// Запуск:  mpirun -np 4 ./mpibegin71
// Ввод:    10 20   (по числу на ранги 0 и 2)

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    std::vector<int> evenRanks;
    for (int r = 0; r < size; r += 2) evenRanks.push_back(r);
    const int Ke = static_cast<int>(evenRanks.size());

    MPI_Group worldGroup, evenGroup;
    MPI_Comm_group(MPI_COMM_WORLD, &worldGroup);
    MPI_Group_incl(worldGroup, Ke, evenRanks.data(), &evenGroup);

    MPI_Comm evenComm = MPI_COMM_NULL;
    MPI_Comm_create(MPI_COMM_WORLD, evenGroup, &evenComm);

    if (evenComm != MPI_COMM_NULL) {
        int csize = 0, crank = 0;
        MPI_Comm_size(evenComm, &csize);
        MPI_Comm_rank(evenComm, &crank);

        std::vector<int> a(Ke, 0);
        if (crank == 0) {
            printf("MPIBegin71: enter %d ints for even ranks:", Ke);
            fflush(stdout);
            for (int i = 0; i < Ke; ++i)
                if (scanf("%d", &a[i]) != 1) a[i] = 0;
        }

        int x = 0;
        MPI_Scatter(crank == 0 ? a.data() : nullptr, 1, MPI_INT,
                    &x, 1, MPI_INT, 0, evenComm);

        printf("[rank %d] even-comm rank %d: got %d\n", rank, crank, x);
        fflush(stdout);

        MPI_Comm_free(&evenComm);
    } else {
        printf("[rank %d] odd rank, not in the new communicator\n", rank);
        fflush(stdout);
    }

    MPI_Group_free(&evenGroup);
    MPI_Group_free(&worldGroup);

    MPI_Finalize();
    return 0;
}
