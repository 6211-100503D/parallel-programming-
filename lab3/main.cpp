#include <iostream>
#include <fstream>
#include <vector>
#include <mpi.h>

void readMatrix(const std::string& filename, std::vector<int>& data, int& N, int rank) {
    if (rank == 0) {
        std::ifstream in(filename);
        if (!(in >> N)) {
            std::cerr << "Failed to read matrix size from " << filename << "\n";
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        data.resize(N * N);
        for (int i = 0; i < N * N; ++i) in >> data[i];
    }
    MPI_Bcast(&N, 1, MPI_INT, 0, MPI_COMM_WORLD);
    if (rank != 0) data.resize(N * N);
    MPI_Bcast(data.data(), N * N, MPI_INT, 0, MPI_COMM_WORLD);
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (argc < 4) {
        if (rank == 0) std::cerr << "Usage: mpirun -n <procs> " << argv[0] << " <file_A> <file_B> <file_out>\n";
        MPI_Finalize();
        return 1;
    }

    std::vector<int> A, B, C;
    int N = 0;

    readMatrix(argv[1], A, N, rank);

    if (rank == 0) {
        std::ifstream in(argv[2]);
        int temp_N;
        in >> temp_N;
        if (temp_N != N) {
            std::cerr << "Matrix dimensions mismatch!\n";
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        B.resize(N * N);
        for (int i = 0; i < N * N; ++i) in >> B[i];
    } else {
        B.resize(N * N);
    }
    MPI_Bcast(B.data(), N * N, MPI_INT, 0, MPI_COMM_WORLD);

    if (N % size != 0) {
        if (rank == 0) std::cerr << "Error: N (" << N << ") must be divisible by processes (" << size << ")\n";
        MPI_Finalize();
        return 1;
    }

    int rows_per_proc = N / size;
    std::vector<int> local_A(rows_per_proc * N);
    std::vector<int> local_C(rows_per_proc * N);

    MPI_Scatter(A.data(), rows_per_proc * N, MPI_INT,
                local_A.data(), rows_per_proc * N, MPI_INT,
                0, MPI_COMM_WORLD);

    MPI_Barrier(MPI_COMM_WORLD);
    double start = MPI_Wtime();

    for (int i = 0; i < rows_per_proc; ++i) {
        for (int j = 0; j < N; ++j) {
            long long sum = 0;
            for (int k = 0; k < N; ++k) {
                sum += (long long)local_A[i * N + k] * B[k * N + j];
            }
            local_C[i * N + j] = (int)sum;
        }
    }

    MPI_Barrier(MPI_COMM_WORLD);
    double end = MPI_Wtime();

    if (rank == 0) C.resize(N * N);

    MPI_Gather(local_C.data(), rows_per_proc * N, MPI_INT,
               C.data(), rows_per_proc * N, MPI_INT,
               0, MPI_COMM_WORLD);

    if (rank == 0) {
        std::ofstream out(argv[3]);
        out << N << "\n";
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) out << C[i * N + j] << " ";
            out << "\n";
        }
        std::cout << "Time: " << (end - start) << " sec\n";
        std::cout << "RESULT_CSV:" << N << "," << size << "," << (end - start) << "\n";
    }

    MPI_Finalize();
    return 0;
}
