// MPIBegin61. Вариант 14, модуль 3.
//
// В главном процессе дана K-1 тройка чисел: два целых и одно вещественное.
// Используя производный тип из трёх чисел (int, int, double) и одну
// коллективную операцию (MPI_Bcast), переслать данные из главного процесса
// в подчинённые и вывести их в подчинённых процессах в том же порядке.
//
// Запуск:  mpirun -np 4 ./mpibegin61
// Ввод:    1 2 3.5   4 5 6.5   7 8 9.5

#include <mpi.h>
#include <cstdio>
#include <vector>

struct Trip {
    int a;
    int b;
    double c;
};

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int K = size - 1;

    // Производный тип: struct Trip (два int + double) с корректным размером
    // элемента, чтобы массив Trip обрабатывался без учёта "хвостового" padding.
    MPI_Datatype base_t, trip_t;
    int blocks[3] = {1, 1, 1};
    MPI_Aint displs[3];
    Trip dummy;
    MPI_Aint addr0 = 0;
    MPI_Get_address(&dummy, &addr0);
    MPI_Get_address(&dummy.a, &displs[0]);
    MPI_Get_address(&dummy.b, &displs[1]);
    MPI_Get_address(&dummy.c, &displs[2]);
    for (int i = 0; i < 3; ++i) displs[i] -= addr0;

    MPI_Datatype types[3] = {MPI_INT, MPI_INT, MPI_DOUBLE};
    MPI_Type_create_struct(3, blocks, displs, types, &base_t);
    MPI_Type_create_resized(base_t, 0, static_cast<MPI_Aint>(sizeof(Trip)), &trip_t);
    MPI_Type_commit(&trip_t);
    MPI_Type_free(&base_t);

    std::vector<Trip> t(K > 0 ? K : 1);
    if (rank == 0) {
        printf("MPIBegin61: enter %d triples (int int double):\n", K);
        for (int i = 0; i < K; ++i) {
            printf("  triple %d: ", i + 1);
            fflush(stdout);
            if (scanf("%d %d %lf", &t[i].a, &t[i].b, &t[i].c) != 3) {
                t[i].a = t[i].b = 0;
                t[i].c = 0.0;
            }
        }
    }

    MPI_Bcast(t.data(), K, trip_t, 0, MPI_COMM_WORLD);

    if (rank > 0) {
        printf("[rank %d] all triples in the original order:\n", rank);
        for (int i = 0; i < K; ++i)
            printf("  %d: (%d, %d, %g)\n", i + 1, t[i].a, t[i].b, t[i].c);
        fflush(stdout);
    }

    MPI_Type_free(&trip_t);
    MPI_Finalize();
    return 0;
}
