// strassen.cpp
#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>
#include <cmath>
using namespace std;

template <typename T>
vector<vector<T>> addMatrix(const vector<vector<T>> &A, const vector<vector<T>> &B) {
    int n = A.size(), m = A[0].size();
    vector<vector<T>> C(n, vector<T>(m));
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) C[i][j] = A[i][j] + B[i][j];
    return C;
}

template <typename T>
vector<vector<T>> subtractMatrix(const vector<vector<T>> &A, const vector<vector<T>> &B) {
    int n = A.size(), m = A[0].size();
    vector<vector<T>> C(n, vector<T>(m));
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) C[i][j] = A[i][j] - B[i][j];
    return C;
}

template <typename T>
vector<vector<T>> strassenMultiply(const vector<vector<T>> &A, const vector<vector<T>> &B) {
    int n = A.size();
    if (n == 1) return {{A[0][0] * B[0][0]}};

    int newSize = n / 2;
    vector<vector<T>> A11(newSize, vector<T>(newSize)), A12(newSize, vector<T>(newSize));
    vector<vector<T>> A21(newSize, vector<T>(newSize)), A22(newSize, vector<T>(newSize));
    vector<vector<T>> B11(newSize, vector<T>(newSize)), B12(newSize, vector<T>(newSize));
    vector<vector<T>> B21(newSize, vector<T>(newSize)), B22(newSize, vector<T>(newSize));

    for (int i = 0; i < newSize; i++)
        for (int j = 0; j < newSize; j++) {
            A11[i][j] = A[i][j];             A12[i][j] = A[i][j + newSize];
            A21[i][j] = A[i + newSize][j];   A22[i][j] = A[i + newSize][j + newSize];
            B11[i][j] = B[i][j];             B12[i][j] = B[i][j + newSize];
            B21[i][j] = B[i + newSize][j];   B22[i][j] = B[i + newSize][j + newSize];
        }

    auto M1 = strassenMultiply(addMatrix(A11, A22), addMatrix(B11, B22));
    auto M2 = strassenMultiply(addMatrix(A21, A22), B11);
    auto M3 = strassenMultiply(A11, subtractMatrix(B12, B22));
    auto M4 = strassenMultiply(A22, subtractMatrix(B21, B11));
    auto M5 = strassenMultiply(addMatrix(A11, A12), B22);
    auto M6 = strassenMultiply(subtractMatrix(A21, A11), addMatrix(B11, B12));
    auto M7 = strassenMultiply(subtractMatrix(A12, A22), addMatrix(B21, B22));

    auto C11 = addMatrix(subtractMatrix(addMatrix(M1, M4), M5), M7);
    auto C12 = addMatrix(M3, M5);
    auto C21 = addMatrix(M2, M4);
    auto C22 = addMatrix(subtractMatrix(addMatrix(M1, M3), M2), M6);

    vector<vector<T>> C(n, vector<T>(n));
    for (int i = 0; i < newSize; i++)
        for (int j = 0; j < newSize; j++) {
            C[i][j] = C11[i][j];
            C[i][j + newSize] = C12[i][j];
            C[i + newSize][j] = C21[i][j];
            C[i + newSize][j + newSize] = C22[i][j];
        }

    return C;
}

template <typename T>
vector<vector<T>> randomMatrix(int n) {
    vector<vector<T>> mat(n, vector<T>(n));
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dis(0.0, 1.0);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) mat[i][j] = dis(gen);
    return mat;
}

int main() {
    ofstream file("performance.txt");
    int ntrial = 3;

    for (int n = 2; n <= 512; n += 2) {
        double total_time = 0.0;

        for (int t = 0; t < ntrial; ++t) {
            auto A = randomMatrix<double>(n);
            auto B = randomMatrix<double>(n);

            auto start = chrono::high_resolution_clock::now();
            auto C = strassenMultiply(A, B);
            auto end = chrono::high_resolution_clock::now();

            chrono::duration<double> elapsed = end - start;
            total_time += elapsed.count();
        }

        double avg_time = total_time / ntrial;
        double flops = pow(n, log2(7)) / avg_time;
        file << n << " " << flops << "\n";
        cout << "n = " << n << ", FLOPs = " << flops << endl;
    }

    file.close();
    return 0;
}
