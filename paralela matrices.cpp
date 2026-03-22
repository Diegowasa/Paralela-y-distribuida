#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>

using namespace std;
using namespace chrono;

const int n = 1000;
const int tambloque = 32; 

int main() {
    vector<vector<double>> A(n, vector<double>(n));
    vector<vector<double>> B(n, vector<double>(n));
    vector<vector<double>> C1(n, vector<double>(n, 0));
    vector<vector<double>> C2(n, vector<double>(n, 0));
    mt19937 gen(42);
    uniform_real_distribution<> dist(1.0, 10.0);

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            A[i][j] = dist(gen);
            B[i][j] = dist(gen);
        }

    auto start1 = high_resolution_clock::now();

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++)
                C1[i][j] += A[i][k] * B[k][j];

    auto end1 = high_resolution_clock::now();
    auto duration1 = duration_cast<milliseconds>(end1 - start1);

    cout << "Tiempo metodo clasico: " << duration1.count() << " ms" << endl;


    auto start2 = high_resolution_clock::now();

    for (int ii = 0; ii < n; ii += tambloque)
        for (int jj = 0; jj < n; jj += tambloque)
            for (int kk = 0; kk < n; kk += tambloque)

                for (int i = ii; i < min(ii + tambloque, n); i++)
                    for (int j = jj; j < min(jj + tambloque, n); j++)
                        for (int k = kk; k < min(kk + tambloque, n); k++)
                            C2[i][j] += A[i][k] * B[k][j];

    auto end2 = high_resolution_clock::now();
    auto duration2 = duration_cast<milliseconds>(end2 - start2);

    cout << "Tiempo metodo por bloques: " << duration2.count() << " ms" << endl;

    return 0;
}