// MPIBegin94. Вариант 14, модуль 5.
//
// В главном процессе даны положительные M и N, M*N <= K, а в процессах
// с рангами 0..M*N-1 — целые X и Y. Переслать M и N во все процессы,
// определить для начальных M*N процессов декартову решётку M x N,
// ПЕРИОДИЧЕСКУЮ ПО ВТОРОМУ измерению. В каждом процессе топологии вывести
// ранг процесса с координатами (X, Y) с учётом периодичности (MPI_Cart_rank);
// при недопустимых координатах вывести -1.
//
// Запуск:  mpirun -np 4 ./mpibegin94
// Ввод:    2 2   0 0   1 1   1 2   -1 0     (M N и пары X Y для 0..3)

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int M = 2, N = 2;
    std::vector<int> X(size, 0), Y(size, 0);

    if (rank == 0) {
        printf("MPIBegin94: enter M N: ");
        fflush(stdout);
        if (scanf("%d %d", &M, &N) != 2) { M = 2; N = 2; }
        if (M < 1) M = 1;
        if (N < 1) N = 1;

        const int used = M * N;
        printf("  enter X Y for ranks 0..%d:\n", used - 1);
        for (int r = 0; r < used && r < size; ++r) {
            printf("    rank %d: ", r);
            fflush(stdout);
            if (scanf("%d %d", &X[r], &Y[r]) != 2) { X[r] = 0; Y[r] = 0; }
        }
    }

    MPI_Bcast(&M, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);

    const int used = M * N;

    if (used > size) {
        if (rank == 0)
            printf("Error: M*N = %d exceeds the number of processes K = %d.\n",
                   used, size);
        MPI_Finalize();
        return 1;
    }

    MPI_Comm tmp = MPI_COMM_NULL;
    MPI_Comm_split(MPI_COMM_WORLD, (rank < used) ? 0 : MPI_UNDEFINED, rank, &tmp);

    if (tmp != MPI_COMM_NULL) {
        int dims[2] = {M, N};
        int periods[2] = {0, 1};          // периодичность по второму измерению
        MPI_Comm cart = MPI_COMM_NULL;
        MPI_Cart_create(tmp, 2, dims, periods, 0, &cart);

        int x = 0, y = 0;
        if (rank == 0) {
            x = X[0];
            y = Y[0];
            for (int r = 1; r < used; ++r) {
                MPI_Send(&X[r], 1, MPI_INT, r, 1, MPI_COMM_WORLD);
                MPI_Send(&Y[r], 1, MPI_INT, r, 2, MPI_COMM_WORLD);
            }
        } else {
            MPI_Recv(&x, 1, MPI_INT, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            MPI_Recv(&y, 1, MPI_INT, 0, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }

        int target = -1;
        if (x >= 0 && x < M) {
            int yy = ((y % N) + N) % N;   // приводим Y к диапазону [0, N)
            int coords[2] = {x, yy};
            MPI_Cart_rank(cart, coords, &target);
        }

        printf("[rank %d] rank at (%d, %d) = %d\n", rank, x, y, target);
        fflush(stdout);

        MPI_Comm_free(&cart);
        MPI_Comm_free(&tmp);
    }

    MPI_Finalize();
    return 0;
}
