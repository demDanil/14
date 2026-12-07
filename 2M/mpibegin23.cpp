// MPIBegin23. Вариант 14, модуль 2.
//
// В каждом процессе дан набор из K-1 целого числа, где K — количество
// процессов. Для каждого процесса переслать по одному из данных в нём чисел
// в остальные процессы, перебирая ранги получателей в возрастающем порядке,
// и вывести полученные числа в порядке возрастания рангов переславших их
// процессов.
//
// Приёмники выставляются заранее (MPI_Irecv), поэтому блокирующие MPI_Send
// не могут привести к взаимной блокировке.
//
// Запуск:  mpirun -np 4 ./mpibegin23
// Ввод:    для каждого из 4 процессов по 3 числа: 1 2 3  4 5 6  7 8 9  10 11 12

#include <mpi.h>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int K = size;
    const int cnt = K - 1;

    std::vector<int> mine(cnt, 0);
    if (rank == 0) {
        printf("MPIBegin23: enter %d ints for each of %d processes:\n", cnt, K);
        for (int r = 0; r < K; ++r) {
            std::vector<int> buf(cnt, 0);
            printf("  rank %d: ", r);
            fflush(stdout);
            for (int i = 0; i < cnt; ++i)
                if (scanf("%d", &buf[i]) != 1) buf[i] = 0;
            if (r == 0)
                mine = buf;
            else
                MPI_Send(buf.data(), cnt, MPI_INT, r, 1, MPI_COMM_WORLD);
        }
    } else {
        MPI_Recv(mine.data(), cnt, MPI_INT, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    std::vector<int> got(cnt, 0);
    std::vector<MPI_Request> req(cnt);

    // Сначала выставляем все приёмы — по одному числу от каждого процесса.
    int idx = 0;
    for (int src = 0; src < K; ++src) {
        if (src == rank) continue;
        MPI_Irecv(&got[idx], 1, MPI_INT, src, 2, MPI_COMM_WORLD, &req[idx]);
        ++idx;
    }

    // Затем отправляем свои числа, перебирая получателей по возрастанию ранга.
    idx = 0;
    for (int dst = 0; dst < K; ++dst) {
        if (dst == rank) continue;
        MPI_Send(&mine[idx], 1, MPI_INT, dst, 2, MPI_COMM_WORLD);
        ++idx;
    }

    MPI_Waitall(cnt, req.data(), MPI_STATUSES_IGNORE);

    printf("[rank %d] received:", rank);
    idx = 0;
    for (int src = 0; src < K; ++src) {
        if (src == rank) continue;
        printf(" %d (from rank %d)", got[idx], src);
        ++idx;
    }
    printf("\n");
    fflush(stdout);

    MPI_Finalize();
    return 0;
}
