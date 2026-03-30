#include <iostream>
#include <vector>
#include <chrono>
#include <cmath> 
using namespace std;
int main() {
    const size_t N = 20000000;
    vector<double> datos(N, 1.5);

    double suma = 0;
    auto t1 = chrono::high_resolution_clock::now();
    for (size_t i = 0; i < N; ++i) {
        suma += sqrt(log(datos[i]) + 2.0);
    }
    auto t2 = chrono::high_resolution_clock::now();

    double s1 = 0, s2 = 0, s3 = 0, s4 = 0;
    auto t3 = chrono::high_resolution_clock::now();
    for (size_t i = 0; i < N; i += 4) {
        s1 += sqrt(log(datos[i]) + 2.0);
        s2 += sqrt(log(datos[i + 1]) + 2.0);
        s3 += sqrt(log(datos[i + 2]) + 2.0);
        s4 += sqrt(log(datos[i + 3]) + 2.0);
    }
    double suma_total = s1 + s2 + s3 + s4;
    auto t4 = chrono::high_resolution_clock::now();
    cout << "Tiempo Secuencial:"
        << chrono::duration<double>(t2 - t1).count() << "s" << endl;
    cout << "Tiempo ILP (4 acumuladores):"
        << chrono::duration<double>(t4 - t3).count() << "s" << endl;
    cout << "Suma secuencial:" << suma << endl;
    cout << "Suma acumuladores:" << suma_total << endl;

    return 0;
}