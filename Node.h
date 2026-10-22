#ifndef NODE_H
#define NODE_H
#include <ostream>
template <typename T>
class Node {
public:
    T data;
    Node<T>* next;
    Node(T data, Node<T>* next = nullptr) : data(data), next(next) {}
    friend std::ostream& operator<<(std::ostream& out, const Node& node) {
        return out << node.data;
    }
};
#endif
