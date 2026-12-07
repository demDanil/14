// MPIBegin100. Вариант 14, модуль 5.
//
// K = 3N+1 (1 < N < 5); в каждом процессе дано целое A. Используя
// MPI_Graph_create, определить топологию: процессы R, R+1, R+2 (R = 1, 4,
// 7, ...) связаны между собой, и каждый положительный ранг, кратный трём
// (3, 6, ...), связан с главным. Получается N-лучевая звезда с центром 0.
// Переслать A из каждого процесса всем соседям (MPI_Graph_neighbors_count,
// MPI_Graph_neighbors, MPI_Sendrecv) и вывести полученные числа в порядке
// возрастания рангов отправителей.
//
// Запуск:  mpirun -np 7 ./mpibegin100    (N = 2)
// Ввод:    7 целых чисел.

#include <mpi.h>
#include <algorithm>
#include <cstdio>
#include <vector>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0, size = 0;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size < 4 || (size - 1) % 3 != 0) {
        if (rank == 0)
            printf("Error: K must be 3N+1 (1 < N < 5).\n");
        MPI_Finalize();
        return 1;
    }

    // Строим списки соседей.
    std::vector<std::vector<int>> nb(size);
    for (int R = 1; R + 2 < size; R += 3) {
        int a = R, b = R + 1, c = R + 2;
        nb[a].push_back(b); nb[a].push_back(c);
        nb[b].push_back(a); nb[b].push_back(c);
        nb[c].push_back(a); nb[c].push_back(b);
    }
    for (int r = 3; r < size; r += 3) {
        nb[0].push_back(r);
        nb[r].push_back(0);
    }
    for (auto& v : nb) std::sort(v.begin(), v.end());

    // index[i] — суммарное число соседей процессов 0..i; edges — списки соседей.
    std::vector<int> index(size), edges;
    int cum = 0;
    for (int i = 0; i < size; ++i) {
        cum += static_cast<int>(nb[i].size());
        index[i] = cum;
        for (int v : nb[i]) edges.push_back(v);
    }

    MPI_Comm graph = MPI_COMM_NULL;
    MPI_Graph_create(MPI_COMM_WORLD, size, index.data(), edges.data(), 0, &graph);

    std::vector<int> all;
    if (rank == 0) {
        all.assign(size, 0);
        printf("MPIBegin100: enter %d ints (one per process): ", size);
        fflush(stdout);
        for (int i = 0; i < size; ++i)
            if (scanf("%d", &all[i]) != 1) all[i] = 0;
    }

    int A = 0;
    MPI_Scatter(rank == 0 ? all.data() : nullptr, 1, MPI_INT,
                &A, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int count = 0;
    MPI_Graph_neighbors_count(graph, rank, &count);
    std::vector<int> neighbors(count, 0);
    if (count > 0)
        MPI_Graph_neighbors(graph, rank, count, neighbors.data());
    std::sort(neighbors.begin(), neighbors.end());

    std::vector<int> got;
    got.reserve(count);
    for (int i = 0; i < count; ++i) {
        int b = 0;
        MPI_Status st;
        MPI_Sendrecv(&A, 1, MPI_INT, neighbors[i], 0,
                     &b, 1, MPI_INT, neighbors[i], 0,
                     graph, &st);
        got.push_back(b);
    }

    printf("[rank %d] A = %d, received from neighbors:", rank, A);
    for (int i = 0; i < count; ++i)
        printf(" %d (from rank %d)", got[i], neighbors[i]);
    printf("\n");
    fflush(stdout);

    MPI_Comm_free(&graph);
    MPI_Finalize();
    return 0;
}
