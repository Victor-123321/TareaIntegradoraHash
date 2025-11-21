#ifndef MYLINKEDLIST_H
#define MYLINKEDLIST_H

#include <ostream>
#include <string>
#include <vector>

struct MyNodoLL {
    std::string key;
    std::vector<std::string> data;
    MyNodoLL* next;

    MyNodoLL(std::string key, std::vector<std::string> data, MyNodoLL* next) {
        this->key = key;
        this->data = data;
        this->next = next;
    }

    MyNodoLL(std::string key, std::vector<std::string> data) : MyNodoLL(key, data, nullptr) {
    }
};

class MyLinkedList {
public:
    int size;
    MyNodoLL* head;
    MyNodoLL* tail;

    MyLinkedList();
    ~MyLinkedList();

    bool isEmpty();
    bool contains(std::string key) const;
    void insertLast(std::string key, std::string data);
    std::vector<std::string>& get(std::string key);
    void clear();

    friend std::ostream& operator<<(std::ostream& os, const MyLinkedList& ll);
};

#endif