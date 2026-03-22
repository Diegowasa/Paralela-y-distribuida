#include <iostream>
#include <vector>
#include <random>
#include <chrono>
using namespace std;
using namespace std::chrono;
const int MAX = 1000;

int main() {

    vector<vector<double>> A(MAX, vector<double>(MAX));
    vector<double> x(MAX), y(MAX);

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 10);

    for (int i = 0; i < MAX; i++) {
        x[i] = dist(gen);
        y[i] = 0;

        for (int j = 0; j < MAX; j++) {
            A[i][j] = dist(gen);
        }
    }
    auto start = high_resolution_clock::now();
    for (int i = 0; i < MAX; i++)
        for (int j = 0; j < MAX; j++)
            y[i] += A[i][j] * x[j];
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);
    cout << "Duracion primer bucle = " << duration.count() << " microsegundos" << endl;
    for (int i = 0; i < MAX; i++)
        y[i] = 0;
    auto start1 = high_resolution_clock::now();
    for (int j = 0; j < MAX; j++)
        for (int i = 0; i < MAX; i++)
            y[i] += A[i][j] * x[j];
    auto stop1 = high_resolution_clock::now();
    auto duration1 = duration_cast<microseconds>(stop1 - start1);
    cout << "Duracion segundo bucle = " << duration1.count() << " microsegundos" << endl;
    return 0;
}
