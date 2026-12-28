#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <string>
#include <iomanip>
#include <omp.h>
#include <cstdlib>

using Matrix = std::vector<double>;

Matrix read_matrix(const std::string& path, int& n) {
    std::ifstream in(path);
    if (!in) {
        std::cerr << "Cannot open " << path << "\n";
        std::exit(1);
    }
    in >> n;
    Matrix m(static_cast<size_t>(n) * n);
    for (size_t i = 0; i < m.size(); ++i) in >> m[i];
    return m;
}

void write_matrix(const std::string& path, const Matrix& m, int n) {
    std::ofstream out(path);
    out << n << "\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j)
            out << std::fixed << std::setprecision(6) << m[(size_t)i * n + j] << " ";
        out << "\n";
    }
}

int main(int argc, char** argv) {
    if (argc < 5) {
        std::cerr << "Usage: matmul_omp A.txt B.txt C.txt threads\n";
        return 1;
    }

    int threads = std::atoi(argv[4]);
    if (threads < 1) threads = 1;
    omp_set_num_threads(threads);

    int nA = 0, nB = 0;
    Matrix A = read_matrix(argv[1], nA);
    Matrix B = read_matrix(argv[2], nB);
    if (nA != nB) {
        std::cerr << "Matrix sizes differ\n";
        return 1;
    }
    int n = nA;

    Matrix C(static_cast<size_t>(n) * n, 0.0);

    double t0 = omp_get_wtime();

#pragma omp parallel for schedule(static)
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            double a = A[(size_t)i * n + k];
            const double* brow = &B[(size_t)k * n];
            double* crow = &C[(size_t)i * n];
            for (int j = 0; j < n; ++j)
                crow[j] += a * brow[j];
        }
    }

    double t1 = omp_get_wtime();
    double seconds = t1 - t0;

    write_matrix(argv[3], C, n);

    double ops = 2.0 * n * n * n;
    double gflops = ops / seconds / 1e9;

    std::cout << "N=" << n
        << " threads=" << threads
        << " time=" << std::fixed << std::setprecision(4) << seconds << " s"
        << " ops=" << std::scientific << std::setprecision(3) << ops
        << " GFLOPS=" << std::fixed << std::setprecision(2) << gflops
        << "\n";
    return 0;
}