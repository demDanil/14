// MPIBegin27. Вариант 14, модуль 2.
//
// В каждом подчинённом процессе дано целое L (>= 0) и набор из L пар чисел
// (A, N), где A — вещественное, а N — его порядковый номер. Все числа L
// в сумме равны 2K, где K — количество процессов; набор номеров N содержит
// все целые числа от 1 до 2K. Переслать числа A в главный процесс и вывести
// их в порядке возрастания номеров N. Номер N передаётся в параметре msgtag.
//
// Запуск:  mpirun -np 4 ./mpibegin27
// Ввод (для K=4, 2K=8): для каждого из процессов 1..3 — L и L пар "A N":
//   3  10.5 1  20.5 4  30.5 7
//   3  11.5 2  21.5 5  31.5 8
//   2  12.5 3  22.5 6

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int total = 2 * size;      // всего пар во всех подчинённых процессах

    if (size < 2) {
        if (rank == 0)
            printf("Error: at least 2 processes are required.\n");
        MPI_Finalize();
        return 1;
    }

    if (rank == 0) {
        printf("MPIBegin27: %d processes, total pairs = %d\n", size, total);
        for (int r = 1; r < size; ++r) {
            int L = 0;
            printf("  rank %d: L = ", r);
            fflush(stdout);
            if (scanf("%d", &L) != 1 || L < 0) L = 0;

            std::vector<double> A(L, 0.0);
            std::vector<int> N(L, 0);
            for (int i = 0; i < L; ++i) {
                printf("    pair %d (A N): ", i + 1);
                fflush(stdout);
                if (scanf("%lf %d", &A[i], &N[i]) != 2) { A[i] = 0.0; N[i] = 1; }
            }

            MPI_Send(&L, 1, MPI_INT, r, 1001, MPI_COMM_WORLD);
            if (L > 0) {
                MPI_Send(A.data(), L, MPI_DOUBLE, r, 1002, MPI_COMM_WORLD);
                MPI_Send(N.data(), L, MPI_INT, r, 1003, MPI_COMM_WORLD);
            }
        }

        std::vector<double> res(total + 1, 0.0);
        std::vector<char> got(total + 1, 0);
        for (int i = 0; i < total; ++i) {
            double val = 0.0;
            MPI_Status st;
            MPI_Recv(&val, 1, MPI_DOUBLE, MPI_ANY_SOURCE, MPI_ANY_TAG,
                     MPI_COMM_WORLD, &st);
            int num = st.MPI_TAG;
            if (num >= 1 && num <= total) {
                res[num] = val;
                got[num] = 1;
            }
        }

        printf("[rank 0] A ordered by N:\n");
        for (int num = 1; num <= total; ++num)
            printf("  N = %-2d  A = %g%s\n", num, res[num],
                   got[num] ? "" : "  (missing!)");
        fflush(stdout);
    } else {
        int L = 0;
        MPI_Recv(&L, 1, MPI_INT, 0, 1001, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        std::vector<double> A(L, 0.0);
        std::vector<int> N(L, 0);
        if (L > 0) {
            MPI_Recv(A.data(), L, MPI_DOUBLE, 0, 1002, MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);
            MPI_Recv(N.data(), L, MPI_INT, 0, 1003, MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);
        }

        printf("[rank %d] sending %d values\n", rank, L);
        fflush(stdout);
        for (int i = 0; i < L; ++i)
            MPI_Send(&A[i], 1, MPI_DOUBLE, 0, N[i], MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
