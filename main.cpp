#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

class Computadora {
private:
    string codigo;
    string marca;
    int memoriaRAM;
    bool disponible;
    bool danada;

public:

    // Constructor
    Computadora(string cod, string mar, int ram) {
        codigo = cod;
        marca = mar;
        setMemoriaRAM(ram);
        disponible = true;
        danada = false;
    }

    // Metodos GET
    string getCodigo() {
        return codigo;
    }

    string getMarca() {
        return marca;
    }

    int getMemoriaRAM() {
        return memoriaRAM;
    }

    bool getDisponible() {
        return disponible;
    }

    bool getDanada() {
        return danada;
    }

    // Metodos SET
    void setCodigo(string cod) {
        codigo = cod;
    }

    void setMarca(string mar) {
        marca = mar;
    }

    void setMemoriaRAM(int ram) {
        if (ram > 0) {
            memoriaRAM = ram;
        }
    }

    void setDisponible(bool estado) {
        disponible = estado;
    }

    void setDanada(bool estado) {
        danada = estado;
        if (danada) {
            disponible = false;
        }
    }

    // Asignar computadora
    void asignar() {
        if (danada) {
            cout << "No se puede asignar: computadora danada.\n";
        }
        else if (!disponible) {
            cout << "No se puede asignar: computadora ocupada.\n";
        }
        else {
            disponible = false;
            cout << "Computadora asignada correctamente.\n";
        }
    }

    // Liberar computadora
    void liberar() {
        if (danada) {
            cout << "No se puede liberar: computadora danada.\n";
        }
        else if (disponible) {
            cout << "La computadora ya esta disponible.\n";
        }
        else {
            disponible = true;
            cout << "Computadora liberada correctamente.\n";
        }
    }

    // Reportar dano
    void reportarDano() {
        danada = true;
        disponible = false;
        cout << "Dano reportado correctamente.\n";
    }

    // Reparar computadora
    void reparar() {
        if (!danada) {
            cout << "La computadora no tiene danos reportados.\n";
        }
        else {
            danada = false;
            disponible = true;
            cout << "Computadora reparada correctamente.\n";
        }
    }

    // Mostrar informacion
    void mostrarInformacion() {
        cout << "\nCodigo: " << codigo << endl;
        cout << "Marca: " << marca << endl;
        cout << "Memoria RAM: " << memoriaRAM << " GB" << endl;

        cout << "Disponibilidad: "
             << (disponible ? "Disponible" : "Ocupada") << endl;

        cout << "Estado: "
             << (danada ? "Danada" : "En buen estado") << endl;

        cout << "-----------------------------\n";
    }
};

// Funcion para leer numeros
int leerEntero(string mensaje) {
    int numero;

    while (true) {
        cout << mensaje;

        if (cin >> numero) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return numero;
        }

        cout << "Entrada invalida. Introduzca un numero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {

    vector<Computadora> equipos;

    cout << "REGISTRO DE COMPUTADORAS\n";

    // Registrar tres computadoras
    for (int i = 0; i < 3; i++) {

        string codigo, marca;
        int ram;

        cout << "\nComputadora " << i + 1 << endl;

        cout << "Ingrese el codigo: ";
        getline(cin, codigo);

        cout << "Ingrese la marca: ";
        getline(cin, marca);

        do {
            ram = leerEntero("Ingrese la memoria RAM en GB: ");

            if (ram <= 0) {
                cout << "La RAM debe ser mayor que cero.\n";
            }

        } while (ram <= 0);

        equipos.push_back(Computadora(codigo, marca, ram));

        cout << "Computadora registrada correctamente.\n";
    }

    int opcion;

    do {

        cout << "\n===== LABORATORIO DE INFORMATICA =====\n";
        cout << "1. Mostrar todos los equipos\n";
        cout << "2. Seleccionar un equipo\n";
        cout << "3. Salir\n";

        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {

            case 1:

                cout << "\nLISTA DE COMPUTADORAS\n";

                for (int i = 0; i < equipos.size(); i++) {
                    cout << "\nEquipo " << i + 1;
                    equipos[i].mostrarInformacion();
                }

                break;

            case 2: {

                cout << "\nSELECCIONE UN EQUIPO\n";

                for (int i = 0; i < equipos.size(); i++) {
                    cout << i + 1 << ". "
                         << equipos[i].getCodigo()
                         << " - "
                         << equipos[i].getMarca() << endl;
                }

                int numero = leerEntero("Numero del equipo: ");

                if (numero < 1 || numero > (int)equipos.size()) {
                    cout << "Equipo no valido.\n";
                    break;
                }

                int accion;

                cout << "\nOPERACIONES\n";
                cout << "1. Asignar\n";
                cout << "2. Liberar\n";
                cout << "3. Reportar dano\n";
                cout << "4. Reparar\n";
                cout << "5. Mostrar informacion\n";

                accion = leerEntero("Seleccione una operacion: ");

                switch (accion) {

                    case 1:
                        equipos[numero - 1].asignar();
                        break;

                    case 2:
                        equipos[numero - 1].liberar();
                        break;

                    case 3:
                        equipos[numero - 1].reportarDano();
                        break;

                    case 4:
                        equipos[numero - 1].reparar();
                        break;

                    case 5:
                        equipos[numero - 1].mostrarInformacion();
                        break;

                    default:
                        cout << "Operacion no valida.\n";
                }

                break;
            }

            case 3:
                cout << "Gracias por utilizar el sistema.\n";
                break;

            default:
                cout << "Opcion no valida.\n";
        }

    } while (opcion != 3);

    return 0;
}
