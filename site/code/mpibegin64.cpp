// MPIBegin64. Вариант 14, модуль 3.
//
// В каждом процессе даны три числа: первое и третье — целые, второе —
// вещественное. Используя производный тип (int, double, int) и одну
// коллективную операцию (MPI_Allgather), переслать данные из каждого
// процесса во все процессы и вывести в каждом процессе полученные числа
// в порядке возрастания рангов (включая свои собственные).
//
// Запуск:  mpirun -np 3 ./mpibegin64
// Ввод:    1 1.5 2   3 3.5 4   5 5.5 6

#include <mpi.h>
#include <cstdio>
#include <vector>

struct Trip {
    int a;      // первое число
    double b;   // второе число
    int c;      // третье число
};

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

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

    MPI_Datatype types[3] = {MPI_INT, MPI_DOUBLE, MPI_INT};
    MPI_Type_create_struct(3, blocks, displs, types, &base_t);
    MPI_Type_create_resized(base_t, 0, static_cast<MPI_Aint>(sizeof(Trip)), &trip_t);
    MPI_Type_commit(&trip_t);
    MPI_Type_free(&base_t);

    std::vector<Trip> all;
    if (rank == 0) {
        all.assign(size, Trip{0, 0.0, 0});
        printf("MPIBegin64: enter one triple (int double int) for each of %d processes:\n",
               size);
        for (int r = 0; r < size; ++r) {
            printf("  rank %d: ", r);
            fflush(stdout);
            if (scanf("%d %lf %d", &all[r].a, &all[r].b, &all[r].c) != 3) {
                all[r].a = all[r].c = 0;
                all[r].b = 0.0;
            }
        }
    }

    Trip my = {0, 0.0, 0};
    MPI_Scatter(rank == 0 ? all.data() : nullptr, 1, trip_t,
                &my, 1, trip_t, 0, MPI_COMM_WORLD);

    std::vector<Trip> got(size);
    MPI_Allgather(&my, 1, trip_t, got.data(), 1, trip_t, MPI_COMM_WORLD);

    printf("[rank %d] all triples by ascending rank:\n", rank);
    for (int r = 0; r < size; ++r)
        printf("  rank %d: (%d, %g, %d)\n", r, got[r].a, got[r].b, got[r].c);
    fflush(stdout);

    MPI_Type_free(&trip_t);
    MPI_Finalize();
    return 0;
}
