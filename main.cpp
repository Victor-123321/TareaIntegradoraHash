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
// Act 5.2 - Integradora Hash Table

int main() {
    MyHashTable bitacoraHash;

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
        
        // Tomamos directamente la fecha e ip
        ss >> mes >> dia >> hora >> ipPuerto;
        string fechaHora = mes + " " + dia + " " + hora;

        // Extraemos la IP sin puerto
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

    cout << "Ya quedo, se cargaron " << bitacoraHash.size << " IPs unicas" << endl;

    // Búsqueda interactiva
    int continuar = 1;
    while (continuar == 1) {
        cout << "Ingresa la IP que quieres consultar (la pura direccion, sin puerto): ";
        string ipBuscada;
        cin >> ipBuscada;

        if (!bitacoraHash.contains(ipBuscada)) {
            cout << "Esa IP no existe en la bitacora :,v sad papu" << endl;
        } else {
            cout << ipBuscada << endl;
            vector<string> fechas = bitacoraHash.get(ipBuscada);
            for (const string& f : fechas) {
                cout << f << endl;
            }
        }

        cout << "\n¿Consultar otra IP? (1 = si, 0 = no): ";
        cin >> continuar;
        cin.clear();
        cin.ignore();
    }

    cout << "\nAsi nomas quedo plebada" << endl;
    return 0;
}