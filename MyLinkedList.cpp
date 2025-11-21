#include "MyLinkedList.h"
#include <stdexcept>

MyLinkedList::MyLinkedList() {
    size = 0;
    head = tail = nullptr;
}

MyLinkedList::~MyLinkedList() {
    clear();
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
bool MyLinkedList::contains(string key) const {
    MyNodoLL* current = head;
    while (current != nullptr) {
        if (current->key == key) return true;
        current = current->next;
    }
    return false;
}

// Si existe la key, solo agrega el dato al vector
// Si no existe, crea nodo nuevo al final
void MyLinkedList::insertLast(string key, string data) {
    if (contains(key)) {
        get(key).push_back(data);
        return;
    }

    vector<string> vec = {data};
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
vector<string>& MyLinkedList::get(string key) {
    MyNodoLL* current = head;
    while (current != nullptr) {
        if (current->key == key) {
            return current->data;
        }
        current = current->next;
    }
    throw runtime_error("Key no encontrada :,v");
}

ostream& operator<<(ostream& os, const MyLinkedList& ll) {
    MyNodoLL* current = ll.head;
    while (current != nullptr) {
        os << current->key << ": ";
        for (const string& fecha : current->data) {
            os << fecha << " ";
        }
        os << "\n";
        current = current->next;
    }
    return os;
}