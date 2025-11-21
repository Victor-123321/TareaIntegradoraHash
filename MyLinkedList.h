#ifndef MYLINKEDLIST_H
#define MYLINKEDLIST_H

#include <string>
#include <vector>
#include <ostream>
using namespace std;

struct MyNodoLL {
    string key;
    vector<string> data;   // aquí van las fechas con hora
    MyNodoLL* next;
    MyNodoLL(string k = "", vector<string> d = {}, MyNodoLL* n = nullptr)
        : key(k), data(d), next(n) {}
};

class MyLinkedList {
public:
    int size;
    MyNodoLL* head;
    MyNodoLL* tail;

    MyLinkedList();
    ~MyLinkedList();

    int length() const { return size; }
    bool isEmpty() const { return size == 0; }

    // Inserta al final (si existe la key, solo agrega el dato)
    void insertLast(string key, string data);

    // Busca si existe la key
    bool contains(string key) const;

    // Obtiene el vector de datos de una key
    vector<string>& get(string key);

    // Operador << para imprimir bonito
    friend ostream& operator<<(ostream& os, const MyLinkedList& ll);

    void clear();  // lo usamos en el rehashing
private:
    // solo para debugging, pero lo dejamos porque somos chidos
    void printList(ostream& os, MyNodoLL* node) const;
};

#endif