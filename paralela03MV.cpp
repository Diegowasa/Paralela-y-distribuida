#include <iostream>
#include <vector>
using namespace std;
void demostrar_layout_virtual(int profundidad) {
    int variable_stack = 10;

    if (profundidad > 0) {
        demostrar_layout_virtual(profundidad - 1);
    }
    else {
        int* variable_heap = new int(20);
        cout << "Direccion en el Stack: " << &variable_stack << endl;
        cout << "Direccion en el Heap:  " << variable_heap << endl;
        long long distancia = (char*)&variable_stack - (char*)variable_heap;
        if (distancia < 0) distancia = -distancia;
        cout << "Distancia virtual: " << distancia << " bytes" << endl;
        cout << "Aprox: " << distancia / (1024 * 1024.0) << " MB de separacion.\n";
        delete variable_heap;
    }
}
int main() {
    demostrar_layout_virtual(0);
    return 0;
}