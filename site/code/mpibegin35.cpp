// MPIBegin35. Вариант 14, модуль 4.
//
// В главном процессе дан набор из K чисел, где K — количество процессов.
// Используя MPI_Scatter, переслать по одному числу в каждый процесс
// (включая главный) и вывести в каждом процессе полученное число.
//
// Запуск:  mpirun -np 4 ./mpibegin35
// Ввод:    100 200 300 400

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    std::vector<int> a(size, 0);
    if (rank == 0) {
        printf("MPIBegin35: enter %d ints: ", size);
        fflush(stdout);
        for (int i = 0; i < size; ++i)
            if (scanf("%d", &a[i]) != 1) a[i] = 0;
    }

    int x = 0;
    MPI_Scatter(rank == 0 ? a.data() : nullptr, 1, MPI_INT,
                &x, 1, MPI_INT, 0, MPI_COMM_WORLD);

    printf("[rank %d] got %d\n", rank, x);
    fflush(stdout);

    MPI_Finalize();
    return 0;
}
