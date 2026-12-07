// MPIBegin3. Вариант 14, модуль 1.
//
// В процессах чётного ранга (включая главный) ввести целое число,
// в процессах нечётного ранга — вещественное.
// В каждом процессе вывести удвоенное значение введённого числа.
//
// Ввод: все значения вводит процесс 0 (под mpirun/mpiexec stdin подключён
// только к нему), после чего рассылает их по процессам через MPI_Scatter.
//
// Запуск:  mpirun -np 4 ./mpibegin3
// Ввод:    3  2.5  -7  0.25

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    std::vector<double> all(size, 0.0);

    if (rank == 0) {
        printf("MPIBegin3: %d processes\n", size);
        for (int r = 0; r < size; ++r) {
            if (r % 2 == 0) {                  // чётный ранг — целое
                int x = 0;
                printf("  value for rank %d (int): ", r);
                fflush(stdout);
                if (scanf("%d", &x) != 1) x = 0;
                all[r] = static_cast<double>(x);
            } else {                           // нечётный ранг — вещественное
                double x = 0.0;
                printf("  value for rank %d (double): ", r);
                fflush(stdout);
                if (scanf("%lf", &x) != 1) x = 0.0;
                all[r] = x;
            }
        }
    }

    double x = 0.0;
    MPI_Scatter(rank == 0 ? all.data() : nullptr, 1, MPI_DOUBLE,
                &x, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    if (rank % 2 == 0)
        printf("[rank %d] 2 * %d = %d\n", rank, static_cast<int>(x),
               2 * static_cast<int>(x));
    else
        printf("[rank %d] 2 * %g = %g\n", rank, x, 2.0 * x);
    fflush(stdout);

    MPI_Finalize();
    return 0;
}
