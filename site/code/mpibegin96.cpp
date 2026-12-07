// MPIBegin96. Вариант 14, модуль 5.
//
// K = 2N, N > 1; в каждом процессе дано вещественное число A. Определить
// декартову топологию 2 x N (порядок нумерации прежний) и для каждой строки
// матрицы осуществить ЦИКЛИЧЕСКИЙ сдвиг данных на 1 (число из каждого
// процесса, кроме последнего в строке, пересылается в следующий процесс
// строки, а из последнего — в первый). Ранги определяются MPI_Cart_shift,
// пересылка — MPI_Sendrecv.
//
// Запуск:  mpirun -np 4 ./mpibegin96
// Ввод:    1.5 2.5 3.5 4.5

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size % 2 != 0 || size < 4) {
        if (rank == 0)
            printf("Error: number of processes must be even (K = 2N, N > 1).\n");
        MPI_Finalize();
        return 1;
    }

    const int N = size / 2;

    int dims[2] = {2, N};
    int periods[2] = {0, 1};        // строка замкнута в кольцо
    MPI_Comm cart = MPI_COMM_NULL;
    MPI_Cart_create(MPI_COMM_WORLD, 2, dims, periods, 0, &cart);

    // Оставляем измерение 1 (вдоль строки), расщепляем по измерению 0.
    int remain[2] = {0, 1};
    MPI_Comm rowComm = MPI_COMM_NULL;
    MPI_Cart_sub(cart, remain, &rowComm);

    int src = MPI_PROC_NULL, dst = MPI_PROC_NULL;
    MPI_Cart_shift(rowComm, 0, 1, &src, &dst);

    std::vector<double> all;
    if (rank == 0) {
        all.assign(size, 0.0);
        printf("MPIBegin96: enter %d doubles: ", size);
        fflush(stdout);
        for (int i = 0; i < size; ++i)
            if (scanf("%lf", &all[i]) != 1) all[i] = 0.0;
    }

    double A = 0.0;
    MPI_Scatter(rank == 0 ? all.data() : nullptr, 1, MPI_DOUBLE,
                &A, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    double B = 0.0;
    MPI_Status st;
    MPI_Sendrecv(&A, 1, MPI_DOUBLE, dst, 0,
                 &B, 1, MPI_DOUBLE, src, 0,
                 rowComm, &st);

    // Переводим ранги строки в глобальные ранги для наглядности.
    MPI_Group rg, wg;
    MPI_Comm_group(rowComm, &rg);
    MPI_Comm_group(MPI_COMM_WORLD, &wg);
    int localRanks[2] = {src, dst};
    int globalRanks[2] = {-1, -1};
    MPI_Group_translate_ranks(rg, 2, localRanks, wg, globalRanks);

    printf("[rank %d, row %d] sent %g to rank %d, received %g from rank %d\n",
           rank, rank / N, A, globalRanks[1], B, globalRanks[0]);
    fflush(stdout);

    MPI_Group_free(&rg);
    MPI_Group_free(&wg);
    MPI_Comm_free(&rowComm);
    MPI_Comm_free(&cart);

    MPI_Finalize();
    return 0;
}
