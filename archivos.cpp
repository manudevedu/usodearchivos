#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Estructura para manejar alumnos en archivo binario
struct Alumno {
    int id;
    char nombre[30];
    float nota;
};

// 1. Crear archivo alumnos.txt con datos iniciales
void crearArchivoTexto() {
    ofstream archivo("alumnos.txt", ios::out);
    if (!archivo.is_open()) {
        cout << "Error al abrir alumnos.txt" << endl;
        return;
    }

    // Datos iniciales
    archivo << 1 << " Juan " << 85 << endl;
    archivo << 2 << " Maria " << 90 << endl;
    archivo << 3 << " Pedro " << 75 << endl;

    archivo.close();
    cout << "Archivo alumnos.txt creado con datos iniciales." << endl;
}

// 2. Listar registros del archivo alumnos.txt
void listarArchivoTexto() {
    ifstream archivo("alumnos.txt", ios::in);
    if (!archivo.is_open()) {
        cout << "Error al abrir alumnos.txt" << endl;
        return;
    }

    int id; string nombre; float nota;
    cout << "\n--- Lista de alumnos (texto) ---\n";
    while (archivo >> id >> nombre >> nota) {
        cout << "ID: " << id << " | Nombre: " << nombre << " | Nota: " << nota << endl;
    }
    archivo.close();
}

// 3. Buscar alumno por ID
void buscarAlumnoPorID(int buscado) {
    ifstream archivo("alumnos.txt", ios::in);
    if (!archivo.is_open()) {
        cout << "Error al abrir alumnos.txt" << endl;
        return;
    }

    int id; string nombre; float nota;
    bool encontrado = false;
    while (archivo >> id >> nombre >> nota) {
        if (id == buscado) {
            cout << "\nAlumno encontrado: ID=" << id << " Nombre=" << nombre << " Nota=" << nota << endl;
            encontrado = true;
            break;
        }
    }
    if (!encontrado) cout << "Alumno con ID " << buscado << " no encontrado." << endl;
    archivo.close();
}

// 4. Actualizar nota usando archivo temporal
void actualizarNota(int buscado, float nuevaNota) {
    ifstream entrada("alumnos.txt");
    ofstream temporal("temp.txt");

    if (!entrada.is_open() || !temporal.is_open()) {
        cout << "Error al abrir archivos para actualizar." << endl;
        return;
    }

    int id; string nombre; float nota;
    while (entrada >> id >> nombre >> nota) {
        if (id == buscado) nota = nuevaNota;
        temporal << id << " " << nombre << " " << nota << endl;
    }
    entrada.close();
    temporal.close();

    remove("alumnos.txt");
    rename("temp.txt", "alumnos.txt");
    cout << "Nota actualizada correctamente." << endl;
}

// 5. Crear archivo binario alumnos.dat con datos iniciales
void crearArchivoBinario() {
    ofstream archivo("alumnos.dat", ios::binary | ios::out);
    if (!archivo.is_open()) {
        cout << "Error al abrir alumnos.dat" << endl;
        return;
    }

    Alumno a1 = {1, "Juan", 85};
    Alumno a2 = {2, "Maria", 90};
    Alumno a3 = {3, "Pedro", 75};

    archivo.write(reinterpret_cast<char*>(&a1), sizeof(Alumno));
    archivo.write(reinterpret_cast<char*>(&a2), sizeof(Alumno));
    archivo.write(reinterpret_cast<char*>(&a3), sizeof(Alumno));

    archivo.close();
    cout << "Archivo alumnos.dat creado con datos iniciales." << endl;
}

// 6. Leer un registro específico con acceso aleatorio
void leerRegistroBinario(int posicion) {
    ifstream archivo("alumnos.dat", ios::binary | ios::in);
    if (!archivo.is_open()) {
        cout << "Error al abrir alumnos.dat" << endl;
        return;
    }

    Alumno a;
    archivo.seekg(posicion * sizeof(Alumno), ios::beg);
    archivo.read(reinterpret_cast<char*>(&a), sizeof(Alumno));

    cout << "\nRegistro en posicion " << posicion << ":\n";
    cout << "ID: " << a.id << " | Nombre: " << a.nombre << " | Nota: " << a.nota << endl;

    archivo.close();
}

// 7. Recorrer archivo binario y mostrar todos los registros
void listarArchivoBinario() {
    ifstream archivo("alumnos.dat", ios::binary | ios::in);
    if (!archivo.is_open()) {
        cout << "Error al abrir alumnos.dat" << endl;
        return;
    }

    Alumno a;
    cout << "\n--- Lista de alumnos (binario) ---\n";
    while (archivo.read(reinterpret_cast<char*>(&a), sizeof(Alumno))) {
        cout << "ID: " << a.id << " | Nombre: " << a.nombre << " | Nota: " << a.nota << endl;
    }
    archivo.close();
}

// Programa principal con menú que se repite
int main() {
    int opcion;
    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Crear archivo alumnos.txt\n";
        cout << "2. Listar alumnos.txt\n";
        cout << "3. Buscar alumno por ID\n";
        cout << "4. Actualizar nota\n";
        cout << "5. Crear archivo binario alumnos.dat\n";
        cout << "6. Leer registro binario por posicion\n";
        cout << "7. Listar archivo binario\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1: crearArchivoTexto(); break;
            case 2: listarArchivoTexto(); break;
            case 3: {
                int id; cout << "Ingrese ID a buscar: "; cin >> id;
                buscarAlumnoPorID(id);
                break;
            }
            case 4: {
                int id; float nota;
                cout << "Ingrese ID a actualizar: "; cin >> id;
                cout << "Ingrese nueva nota: "; cin >> nota;
                actualizarNota(id, nota);
                break;
            }
            case 5: crearArchivoBinario(); break;
            case 6: {
                int pos; cout << "Ingrese posicion del registro: "; cin >> pos;
                leerRegistroBinario(pos);
                break;
            }
            case 7: listarArchivoBinario(); break;
            case 0: cout << "Saliendo..." << endl; break;
            default: cout << "Opcion invalida." << endl;
        }
    } while(opcion != 0);

    return 0;
}