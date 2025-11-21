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
// Act 5.2 - Integradora Hash Table :,v

int main() {
    MyHashTable bitacoraHash; // tamaño 601 ya está en el constructor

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

        // Tomamos directamente: Mes Día Hora IP:puerto
        ss >> mes >> dia >> hora >> ipPuerto;

        // La fecha+hora tal cual la queremos imprimir (sin tocar nada :,v)
        std::string fechaHora = mes + " " + dia + " " + hora;

        // Extraer solo la IP (sin puerto)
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

    std::cout << "¡Listo papu! Se cargaron " << bitacoraHash.size 
              << " IPs únicas :,v" << std::endl << std::endl;

    // Búsqueda interactiva
    int continuar = 1;
    while (continuar == 1) {
        std::cout << "Ingresa la IP que quieres consultar (solo la dirección, sin puerto): ";
        std::string ipBuscada;
        std::cin >> ipBuscada;

        if (!bitacoraHash.contains(ipBuscada)) {
            std::cout << "Esa IP no existe en la bitácora :,v sad papu" << std::endl;
        } else {
            std::cout << ipBuscada << std::endl;
            std::vector<std::string> fechas = bitacoraHash.get(ipBuscada);
            for (const std::string& f : fechas) {
                std::cout << f << std::endl;
            }
        }

        std::cout << "\n¿Consultar otra IP? (1 = sí, 0 = no): ";
        std::cin >> continuar;

        std::cin.clear();
        std::cin.ignore();
    }

    std::cout << "\nAsi nomas quedo plebada" << std::endl;
    return 0;
}