// MPIBegin60. Вариант 14, модуль 3.
//
// В каждом подчинённом процессе дана тройка целых чисел. Используя
// производный тип из трёх целых чисел и одну коллективную операцию
// пересылки (MPI_Gather), переслать числа из подчинённых процессов
// в главный и вывести их в порядке возрастания рангов.
//
// Запуск:  mpirun -np 4 ./mpibegin60
// Ввод:    10 11 12   20 21 22   30 31 32   (для рангов 1, 2, 3)

#include <mpi.h>
#include <cstdio>
#include <vector>

struct Triple {
    int a, b, c;
};

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    MPI_Datatype triple_t;
    MPI_Type_contiguous(3, MPI_INT, &triple_t);
    MPI_Type_commit(&triple_t);

    Triple my = {0, 0, 0};

    if (rank == 0) {
        printf("MPIBegin60: enter one triple (a b c) for each of %d processes:\n",
               size - 1);
        for (int r = 1; r < size; ++r) {
            Triple buf = {0, 0, 0};
            printf("  rank %d: ", r);
            fflush(stdout);
            if (scanf("%d %d %d", &buf.a, &buf.b, &buf.c) != 3)
                buf.a = buf.b = buf.c = 0;
            MPI_Send(&buf, 1, triple_t, r, 1, MPI_COMM_WORLD);
        }
    } else {
        MPI_Recv(&my, 1, triple_t, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    std::vector<Triple> all(size);
    MPI_Gather(&my, 1, triple_t,
               rank == 0 ? all.data() : nullptr, 1, triple_t,
               0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("[rank 0] triples in ascending rank order:\n");
        for (int r = 1; r < size; ++r)
            printf("  rank %d: (%d, %d, %d)\n",
                   r, all[r].a, all[r].b, all[r].c);
        fflush(stdout);
    }

    MPI_Type_free(&triple_t);
    MPI_Finalize();
    return 0;
}
