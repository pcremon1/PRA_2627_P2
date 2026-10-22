#ifndef LIST_LINKED_H
#define LIST_LINKED_H
#include <ostream>
#include <stdexcept>
#include "List.h"
#include "Node.h"
template <typename T>
class ListLinked : public List<T> {
private:
    Node<T>* first;
    int n;
    Node<T>* node_at(int pos) {
        if (pos < 0 || pos >= n) throw std::out_of_range("Posición inválida");
        Node<T>* current = first;
        for (int i = 0; i < pos; ++i) current = current->next;
        return current;
    }
public:
    ListLinked() : first(nullptr), n(0) {}
    ~ListLinked() override {
        while (first) {
            Node<T>* next = first->next;
            delete first;
            first = next;
        }
    }
    ListLinked(const ListLinked&) = delete;
    ListLinked& operator=(const ListLinked&) = delete;
    void insert(int pos, T e) override {
        if (pos < 0 || pos > n) throw std::out_of_range("Posición inválida");
        if (pos == 0) first = new Node<T>(e, first);
        else {
            Node<T>* previous = node_at(pos - 1);
            previous->next = new Node<T>(e, previous->next);
        }
        ++n;
    }
    void append(T e) override { insert(n, e); }
    void prepend(T e) override { insert(0, e); }
    T remove(int pos) override {
        Node<T>* victim = node_at(pos);
        T result = victim->data;
        if (pos == 0) first = victim->next;
        else node_at(pos - 1)->next = victim->next;
        delete victim;
        --n;
        return result;
    }
    T get(int pos) override { return node_at(pos)->data; }
    T operator[](int pos) { return get(pos); }
    int search(T e) override {
        Node<T>* current = first;
        for (int i = 0; current; ++i, current = current->next)
            if (current->data == e) return i;
        return -1;
    }
    bool empty() override { return n == 0; }
    int size() override { return n; }
    friend std::ostream& operator<<(std::ostream& out, const ListLinked& list) {
        out << "[";
        for (Node<T>* current = list.first; current; current = current->next)
            out << " " << current->data;
        return out << " ]";
    }
};
#endif
