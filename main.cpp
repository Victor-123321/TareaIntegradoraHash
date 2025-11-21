#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "MyHashTable.h"

// Paul Aureliano Sarmiento Baldenebro A00227824
// Victor André Velázquez Salcido     A01647326
// Nestor Efrain Caceres Claros        A01646134
// Jose Alfredo Vergara                A01645391
// Act 5.2 - Integradora Hash Table

int main() {
    MyHashTable bitacoraHash;

    std::ifstream archivo("bitacora3.txt");
    if (!archivo.is_open()) {
        std::cout << "No se encontró el archivo :,v" << std::endl;
        return 1;
    }

    std::cout << "Cargando la bitacora..." << std::endl;
    std::string linea;

    while (std::getline(archivo, linea)) {
        if (linea.empty()) continue;

        std::stringstream ss(linea);
        std::string mes, dia, hora, ipPuerto;

        // Tomamos directamente la fecha e ip
        ss >> mes >> dia >> hora >> ipPuerto;

        std::string fechaHora = mes + " " + dia + " " + hora;

        // Extraemos la IP sin puerto
        std::size_t dosPuntos = ipPuerto.find(':');
        std::string ip;
        if (dosPuntos == std::string::npos) {
            ip = ipPuerto;
        } else {
            ip = ipPuerto.substr(0, dosPuntos);
        }

        // Guardar en la HashTable
        bitacoraHash.put(ip, fechaHora);
    }
    archivo.close();

    std::cout << "Ya quedo, se cargaron " << bitacoraHash.size << " IPs unicas" << std::endl;

    // Búsqueda interactiva
    int continuar = 1;
    while (continuar == 1) {
        std::cout << "Ingresa la IP que quieres consultar (la pura direccion, sin puerto): ";
        std::string ipBuscada;
        std::cin >> ipBuscada;

        if (!bitacoraHash.contains(ipBuscada)) {
            std::cout << "Esa IP no existe en la bitacora :,v sad papu" << std::endl;
        } else {
            std::cout << ipBuscada << std::endl;
            std::vector<std::string> fechas = bitacoraHash.get(ipBuscada);
            for (const std::string& f : fechas) {
                std::cout << f << std::endl;
            }
        }

        std::cout << "\n¿Consultar otra IP? (1 = si, 0 = no): ";
        std::cin >> continuar;
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

    std::cout << "\nAsi nomas quedo plebada" << std::endl;
    return 0;
}