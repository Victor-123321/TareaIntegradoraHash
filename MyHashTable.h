#ifndef MYHASHTABLE_H
#define MYHASHTABLE_H

#include "MyLinkedList.h"
#include <string>
#include <vector>

class MyHashTable {
public:
    MyLinkedList* tabla;
    int size;
    int sizeA;

    MyHashTable();
    ~MyHashTable();

    void put(std::string key, std::string fechaHora);
    std::vector<std::string> get(std::string key) const;
    bool contains(std::string key) const;
    bool isEmpty();

private:
    int getPos(std::string key) const;
    void rehashing();
};

#endif