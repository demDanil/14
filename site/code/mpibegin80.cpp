// MPIBegin80. Вариант 14, модуль 4.
//
// В каждом процессе дано целое N (1 или 2; есть процессы с каждым значением)
// и целое A. Используя MPI_Comm_split и одну коллективную операцию
// (MPI_Allgather), переслать числа A из процессов с N=1 во все процессы
// с N=1, а числа A из процессов с N=2 — во все процессы с N=2.
// Во всех процессах вывести полученные числа в порядке возрастания рангов.
//
// Запуск:  mpirun -np 4 ./mpibegin80
// Ввод:    1 100   2 200   1 300   2 400

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = 1, A = 0;

    if (rank == 0) {
        printf("MPIBegin80: for each of %d processes enter N (1/2) and A:\n", size);
        for (int r = 0; r < size; ++r) {
            int n = 1, a = 0;
            printf("  rank %d: ", r);
            fflush(stdout);
            if (scanf("%d %d", &n, &a) != 2) { n = 1; a = 0; }
            if (n != 1 && n != 2) n = 1;
            if (r == 0) {
                N = n;
                A = a;
            } else {
                MPI_Send(&n, 1, MPI_INT, r, 1, MPI_COMM_WORLD);
                MPI_Send(&a, 1, MPI_INT, r, 2, MPI_COMM_WORLD);
            }
        }
    } else {
        MPI_Recv(&N, 1, MPI_INT, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&A, 1, MPI_INT, 0, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    MPI_Comm c = MPI_COMM_NULL;
    MPI_Comm_split(MPI_COMM_WORLD, N, rank, &c);

    int csize = 0, crank = 0;
    MPI_Comm_size(c, &csize);
    MPI_Comm_rank(c, &crank);

    std::vector<int> all(csize, 0);
    MPI_Allgather(&A, 1, MPI_INT, all.data(), 1, MPI_INT, c);

    MPI_Group cg, wg;
    MPI_Comm_group(c, &cg);
    MPI_Comm_group(MPI_COMM_WORLD, &wg);
    std::vector<int> cr(csize), wr(csize);
    for (int i = 0; i < csize; ++i) cr[i] = i;
    MPI_Group_translate_ranks(cg, csize, cr.data(), wg, wr.data());

    printf("[rank %d, N=%d] values from N=%d group (ascending rank):\n",
           rank, N, N);
    for (int i = 0; i < csize; ++i)
        printf("  rank %d: %d\n", wr[i], all[i]);
    fflush(stdout);

    MPI_Group_free(&cg);
    MPI_Group_free(&wg);
    MPI_Comm_free(&c);

    MPI_Finalize();
    return 0;
}
