// MPIBegin74. Вариант 14, модуль 4.
//
// В каждом процессе чётного ранга (включая главный) дан набор из трёх
// вещественных чисел. Используя новый коммуникатор и одну коллективную
// операцию редукции (MPI_Reduce, MPI_MIN), найти минимальные значения
// среди элементов наборов с одним и тем же номером и вывести найденные
// минимумы в главном процессе.
//
// Запуск:  mpirun -np 4 ./mpibegin74
// Ввод:    по 3 числа на ранги 0 и 2: 1 2 3   4 5 6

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

        std::vector<double> all(static_cast<size_t>(Ke) * 3, 0.0);
        if (crank == 0) {
            printf("MPIBegin74: enter 3 doubles for each of %d even processes:\n",
                   Ke);
            for (int i = 0; i < Ke; ++i) {
                printf("  even process %d: ", i);
                fflush(stdout);
                for (int j = 0; j < 3; ++j)
                    if (scanf("%lf", &all[i * 3 + j]) != 1) all[i * 3 + j] = 0.0;
            }
        }

        double a[3] = {0, 0, 0};
        MPI_Scatter(crank == 0 ? all.data() : nullptr, 3, MPI_DOUBLE,
                    a, 3, MPI_DOUBLE, 0, evenComm);

        double res[3] = {0, 0, 0};
        MPI_Reduce(a, res, 3, MPI_DOUBLE, MPI_MIN, 0, evenComm);

        if (crank == 0) {
            printf("[rank %d] minima: %g %g %g\n", rank, res[0], res[1], res[2]);
            fflush(stdout);
        }

        MPI_Comm_free(&evenComm);
    }

    MPI_Group_free(&evenGroup);
    MPI_Group_free(&worldGroup);

    MPI_Finalize();
    return 0;
}
