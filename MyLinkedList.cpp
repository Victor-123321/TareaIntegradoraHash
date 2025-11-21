#include "MyLinkedList.h"
#include <stdexcept>
#include <vector>
#include <string>
#include <ostream>

MyLinkedList::MyLinkedList() {
    size = 0;
    head = tail = nullptr;
}

MyLinkedList::~MyLinkedList() {
    clear();
}
bool MyLinkedList::isEmpty() {
    return size == 0;
}

void MyLinkedList::clear() {
    MyNodoLL* current = head;
    while (current != nullptr) {
        MyNodoLL* temp = current;
        current = current->next;
        delete temp;
    }
    head = tail = nullptr;
    size = 0;
}

// O(n) pero solo se llama dentro de una lista de colisión (pocas veces)
bool MyLinkedList::contains(std::string key) const {
    MyNodoLL* current = head;
    while (current != nullptr) {
        if (current->key == key) return true;
        current = current->next;
    }
    return false;
}

// Si existe la key, solo agrega el dato al vector
// Si no existe, crea nodo nuevo al final
void MyLinkedList::insertLast(std::string key, std::string data) {
    if (contains(key)) {
        // Aquí ya no hay riesgo porque contains() ya verificó que existe
        get(key).push_back(data);
        return;
    }

    // Si no existe, creamos nuevo nodo
    std::vector<std::string> vec;
    vec.push_back(data);
    MyNodoLL* nuevo = new MyNodoLL(key, vec, nullptr);

    if (isEmpty()) {
        head = tail = nuevo;
    } else {
        tail->next = nuevo;
        tail = nuevo;
    }
    size++;
}

// Devuelve referencia para poder hacer push_back desde afuera :,v
std::vector<std::string>& MyLinkedList::get(std::string key) {
    MyNodoLL* current = head;
    while (current != nullptr) {
        if (current->key == key) {
            return current->data;
        }
        current = current->next;
    }
    throw std::runtime_error("Key no encontrada :,v");
}

std::ostream& operator<<(std::ostream& os, const MyLinkedList& ll) {
    MyNodoLL* current = ll.head;
    while (current != nullptr) {
        os << current->key << ": ";
        for (const std::string& fecha : current->data) {
            os << fecha << " ";
        }
        os << "\n";
        current = current->next;
    }
    return os;
}