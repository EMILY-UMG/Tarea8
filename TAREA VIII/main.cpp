#include <iostream>
using namespace std;

struct Nodo {
    int dato;
    Nodo* siguiente;
    Nodo* anterior;
};

void insertarInicio(Nodo*& head, Nodo*& tail, int valor) {
    Nodo* nuevo = new Nodo{valor, head, nullptr};

    if (head != nullptr) {
        head->anterior = nuevo;
    } else {
        tail = nuevo;
    }

    head = nuevo;
}

void insertarFinal(Nodo*& head, Nodo*& tail, int valor) {
    Nodo* nuevo = new Nodo{valor, nullptr, tail};

    if (tail != nullptr) {
        tail->siguiente = nuevo;
    } else {
        head = nuevo;
    }

    tail = nuevo;
}

void mostrarAdelante(Nodo* head) {
    if (!head) {
        cout << "Lista vacia\n";
        return;
    }

    cout << "\nLista hacia adelante: ";
    for (Nodo* temp = head; temp != nullptr; temp = temp->siguiente) {
        cout << temp->dato << " <-> ";
    }
    cout << "NULL\n";
}

void mostrarAtras(Nodo* tail) {
    if (!tail) {
        cout << "Lista vacia\n";
        return;
    }

    cout << "\nLista hacia atras: ";
    for (Nodo* temp = tail; temp != nullptr; temp = temp->anterior) {
        cout << temp->dato << " <-> ";
    }
    cout << "NULL\n";
}

bool buscar(Nodo* head, int valor) {
    for (Nodo* temp = head; temp != nullptr; temp = temp->siguiente) {
        if (temp->dato == valor) return true;
    }
    return false;
}

void eliminar(Nodo*& head, Nodo*& tail, int valor) {
    Nodo* actual = head;

    while (actual && actual->dato != valor) {
        actual = actual->siguiente;
    }

    if (!actual) {
        cout << "Dato no encontrado.\n";
        return;
    }

    if (actual == head && actual == tail) {
        head = tail = nullptr;
    }
    else if (actual == head) {
        head = head->siguiente;
        head->anterior = nullptr;
    }
    else if (actual == tail) {
        tail = tail->anterior;
        tail->siguiente = nullptr;
    }
    else {
        actual->anterior->siguiente = actual->siguiente;
        actual->siguiente->anterior = actual->anterior;
    }

    delete actual;
    cout << "Nodo eliminado correctamente.\n";
}

int contarNodos(Nodo* head) {
    int contador = 0;
    for (Nodo* temp = head; temp != nullptr; temp = temp->siguiente) {
        contador++;
    }
    return contador;
}

void liberarLista(Nodo*& head, Nodo*& tail) {
    Nodo* temp = head;

    while (temp) {
        Nodo* aux = temp;
        temp = temp->siguiente;
        delete aux;
    }

    head = tail = nullptr;
}

int main() {
    Nodo* head = nullptr;
    Nodo* tail = nullptr;

    int opcion, valor;

    do {
        cout << "\n===== MENU EMILY HERRERA=====\n";
        cout << "1. Insertar al inicio\n";
        cout << "2. Insertar al final\n";
        cout << "3. Mostrar hacia adelante\n";
        cout << "4. Mostrar hacia atras\n";
        cout << "5. Buscar dato\n";
        cout << "6. Eliminar dato\n";
        cout << "7. Contar nodos\n";
        cout << "8. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1:
                cout << "Ingrese valor: ";
                cin >> valor;
                insertarInicio(head, tail, valor);
                break;

            case 2:
                cout << "Ingrese valor: ";
                cin >> valor;
                insertarFinal(head, tail, valor);
                break;

            case 3:
                mostrarAdelante(head);
                break;

            case 4:
                mostrarAtras(tail);
                break;

            case 5:
                cout << "Ingrese valor a buscar: ";
                cin >> valor;
                cout << (buscar(head, valor) ? "SI existe\n" : "NO existe\n");
                break;

            case 6:
                cout << "Ingrese valor a eliminar: ";
                cin >> valor;
                eliminar(head, tail, valor);
                break;

            case 7:
                cout << "Total de nodos: " << contarNodos(head) << endl;
                break;

            case 8:
                cout << "Saliendo...\n";
                break;

            default:
                cout << "Opcion invalida.\n";
        }

    } while (opcion != 8);

    liberarLista(head, tail);

    return 0;
}