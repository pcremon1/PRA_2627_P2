#ifndef NODE_H
#define NODE_H
#include <ostream>
template <typename T>
// Nodo de la lista: guarda un dato y el enlace al siguiente nodo.
class Node {
public:
    T data;
    Node<T>* next;
    // Si no se indica siguiente nodo, next se inicializa a nullptr.
    Node(T data, Node<T>* next = nullptr) : data(data), next(next) {}
    friend std::ostream& operator<<(std::ostream& out, const Node& node) {
        return out << node.data;
    }
};
#endif
