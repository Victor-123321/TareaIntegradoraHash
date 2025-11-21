#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "MyHashTable.h"
using namespace std;

// Paul Aureliano Sarmiento Baldenebro A00227824
// Victor André Velázquez Salcido     A01647326
// Nestor Efrain Caceres Claros        A01646134
// Jose Alfredo Vergara                A01645391
// Act 5.2 - HashTable con bitacora3.txt :,v

int main() {
    MyHashTable bitacoraHash; // tamaño 601 ya está en el constructor

    ifstream archivo("bitacora3.txt");
    if (!archivo.is_open()) {
        cout << "No se encontró el archivo :,v" << endl;
        return 1;
    }

    cout << "Cargando la bitacora..." << endl;
    string linea;

    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);

        string mes, dia, hora, ipPuerto;
        
        // Tomamos directamente: Mes Día Hora IP:puerto
        ss >> mes >> dia >> hora >> ipPuerto;

        // La fecha+hora tal cual la queremos imprimir (sin tocar nada :,v)
        string fechaHora = mes + " " + dia + " " + hora;

        // Extraer solo la IP (sin puerto)
        size_t dosPuntos = ipPuerto.find(':');
        string ip;
        if (dosPuntos == string::npos) {
            ip = ipPuerto;
        } else {
            ip = ipPuerto.substr(0, dosPuntos);
        }

        // Guardar en la HashTable
        bitacoraHash.put(ip, fechaHora);
    }
    archivo.close();

    cout << "¡Listo papu! Se cargaron " << bitacoraHash.size << " IPs únicas :,v" << endl << endl;

    // Búsqueda interactiva
    int continuar = 1;
    while (continuar == 1) {
        cout << "Ingresa la IP que quieres consultar (solo la dirección, sin puerto): ";
        string ipBuscada;
        cin >> ipBuscada;

        if (!bitacoraHash.contains(ipBuscada)) {
            cout << "Esa IP no existe en la bitácora :,v sad papu" << endl;
        } else {
            cout << ipBuscada << endl;
            vector<string> fechas = bitacoraHash.get(ipBuscada);
            for (const string& f : fechas) {
                cout << f << endl;
            }
        }

        cout << "\n¿Consultar otra IP? (1 = sí, 0 = no): ";
        cin >> continuar;
        cin.clear();
        cin.ignore(10000, '\n');
    }

    cout << "\nAsi nomas quedo plebada" << endl;
    return 0;
}