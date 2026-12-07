// MPIBegin12. Вариант 14, модуль 2.
//
// В главном процессе дан набор вещественных чисел, количество чисел равно
// количеству подчинённых процессов. С помощью MPI_Bsend переслать по одному
// числу в каждый подчинённый процесс, перебирая процессы в обратном порядке
// (первое число — в последний процесс, второе — в предпоследний и т. д.),
// и вывести полученные числа в подчинённых процессах.
//
// Запуск:  mpirun -np 4 ./mpibegin12
// Ввод:    1.5 2.5 3.5

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int K = size - 1;               // число подчинённых процессов

    // Буфер для MPI_Bsend: по одному сообщению на каждого получателя + запас.
    int bufSize = K * (static_cast<int>(sizeof(double)) + MPI_BSEND_OVERHEAD) + 64;
    std::vector<char> buf(bufSize);
    char* bufPtr = buf.data();
    MPI_Buffer_attach(bufPtr, bufSize);

    if (rank == 0) {
        std::vector<double> a(K, 0.0);
        printf("MPIBegin12: enter %d doubles: ", K);
        fflush(stdout);
        for (int i = 0; i < K; ++i)
            if (scanf("%lf", &a[i]) != 1) a[i] = 0.0;

        for (int i = 0; i < K; ++i) {
            int dest = size - 1 - i;      // обратный порядок процессов
            MPI_Bsend(&a[i], 1, MPI_DOUBLE, dest, 0, MPI_COMM_WORLD);
        }
    } else {
        double x = 0.0;
        MPI_Status st;
        MPI_Recv(&x, 1, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD, &st);
        printf("[rank %d] got %g\n", rank, x);
        fflush(stdout);
    }

    char* detached = nullptr;
    int detachedSize = 0;
    MPI_Buffer_detach(&detached, &detachedSize);

    MPI_Finalize();
    return 0;
}
