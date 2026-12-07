// MPIBegin58. Вариант 14, модуль 3.
//
// В главном процессе дана K-1 тройка целых чисел, где K — количество
// процессов. Используя производный тип из трёх целых чисел и одну
// коллективную операцию пересылки (MPI_Bcast), переслать все данные
// из главного процесса в подчинённые и вывести их в подчинённых процессах
// в том же порядке.
//
// Запуск:  mpirun -np 4 ./mpibegin58
// Ввод:    1 2 3   4 5 6   7 8 9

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

    const int K = size - 1;

    MPI_Datatype triple_t;
    MPI_Type_contiguous(3, MPI_INT, &triple_t);
    MPI_Type_commit(&triple_t);

    std::vector<Triple> t(K > 0 ? K : 1);
    if (rank == 0) {
        printf("MPIBegin58: enter %d triples (a b c):\n", K);
        for (int i = 0; i < K; ++i) {
            printf("  triple %d: ", i + 1);
            fflush(stdout);
            if (scanf("%d %d %d", &t[i].a, &t[i].b, &t[i].c) != 3) {
                t[i].a = t[i].b = t[i].c = 0;
            }
        }
    }

    MPI_Bcast(t.data(), K, triple_t, 0, MPI_COMM_WORLD);

    if (rank > 0) {
        printf("[rank %d] all triples in the original order:\n", rank);
        for (int i = 0; i < K; ++i)
            printf("  %d: (%d, %d, %d)\n", i + 1, t[i].a, t[i].b, t[i].c);
        fflush(stdout);
    }

    MPI_Type_free(&triple_t);
    MPI_Finalize();
    return 0;
}
