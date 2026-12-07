// MPIBegin14. Вариант 14, модуль 2.
//
// В каждом подчинённом процессе дано целое число, причём только для одного
// процесса оно отлично от нуля. Переслать ненулевое число в главный процесс
// и вывести в нём полученное число и ранг отправителя.
// Приём — MPI_Recv с параметром MPI_ANY_SOURCE.
//
// Запуск:  mpirun -np 4 ./mpibegin14
// Ввод:    0 0 42        (числа для рангов 1, 2, 3)

#include <mpi.h>
#include <cstdio>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size < 2) {
        if (rank == 0)
            printf("Error: at least 2 processes are required.\n");
        MPI_Finalize();
        return 1;
    }

    if (rank == 0) {
        printf("MPIBegin14: enter %d ints (only one non-zero): ", size - 1);
        fflush(stdout);
        for (int r = 1; r < size; ++r) {
            int x = 0;
            if (scanf("%d", &x) != 1) x = 0;
            MPI_Send(&x, 1, MPI_INT, r, 0, MPI_COMM_WORLD);
        }

        int x = 0;
        MPI_Status st;
        MPI_Recv(&x, 1, MPI_INT, MPI_ANY_SOURCE, 0, MPI_COMM_WORLD, &st);
        printf("[rank 0] got %d from rank %d\n", x, st.MPI_SOURCE);
        fflush(stdout);
    } else {
        int x = 0;
        MPI_Recv(&x, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("[rank %d] my value is %d%s\n", rank, x, x != 0 ? " -> sending" : "");
        fflush(stdout);
        if (x != 0)
            MPI_Send(&x, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
