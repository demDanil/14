// MPIBegin78. Вариант 14, модуль 4.
//
// В каждом процессе дано целое N (0 или 1; есть хотя бы один процесс с N=1)
// и, если N=1, вещественное число A. Используя MPI_Comm_split и одну
// коллективную операцию (MPI_Gather), переслать числа A в ПОСЛЕДНИЙ из
// процессов с N=1 и вывести их в порядке возрастания рангов отправителей.
//
// Запуск:  mpirun -np 4 ./mpibegin78
// Ввод:    1 2.5   0   1 7.5   0

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = 0;
    double A = 0.0;

    if (rank == 0) {
        printf("MPIBegin78: for each of %d processes enter N (0/1) and A if N=1:\n",
               size);
        for (int r = 0; r < size; ++r) {
            int n = 0;
            double a = 0.0;
            printf("  rank %d: ", r);
            fflush(stdout);
            if (scanf("%d", &n) != 1) n = 0;
            if (n == 1) {
                printf("    A = ");
                fflush(stdout);
                if (scanf("%lf", &a) != 1) a = 0.0;
            }
            if (r == 0) {
                N = n;
                A = a;
            } else {
                MPI_Send(&n, 1, MPI_INT, r, 1, MPI_COMM_WORLD);
                if (n == 1)
                    MPI_Send(&a, 1, MPI_DOUBLE, r, 2, MPI_COMM_WORLD);
            }
        }
    } else {
        MPI_Recv(&N, 1, MPI_INT, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        if (N == 1)
            MPI_Recv(&A, 1, MPI_DOUBLE, 0, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    MPI_Comm c = MPI_COMM_NULL;
    MPI_Comm_split(MPI_COMM_WORLD, (N == 1) ? 0 : MPI_UNDEFINED, rank, &c);

    if (c == MPI_COMM_NULL) {
        printf("[rank %d] N=0, skipped\n", rank);
        fflush(stdout);
        MPI_Finalize();
        return 0;
    }

    int csize = 0, crank = 0;
    MPI_Comm_size(c, &csize);
    MPI_Comm_rank(c, &crank);

    const int root = csize - 1;        // последний процесс с N=1

    std::vector<double> all;
    if (crank == root) all.assign(csize, 0.0);

    MPI_Gather(&A, 1, MPI_DOUBLE,
               crank == root ? all.data() : nullptr, 1, MPI_DOUBLE,
               root, c);

    if (crank == root) {
        MPI_Group cg, wg;
        MPI_Comm_group(c, &cg);
        MPI_Comm_group(MPI_COMM_WORLD, &wg);
        std::vector<int> cr(csize), wr(csize);
        for (int i = 0; i < csize; ++i) cr[i] = i;
        MPI_Group_translate_ranks(cg, csize, cr.data(), wg, wr.data());

        printf("[rank %d] last N=1 process; collected values:\n", rank);
        for (int i = 0; i < csize; ++i)
            printf("  rank %d: %g\n", wr[i], all[i]);
        fflush(stdout);

        MPI_Group_free(&cg);
        MPI_Group_free(&wg);
    }

    MPI_Comm_free(&c);
    MPI_Finalize();
    return 0;
}
