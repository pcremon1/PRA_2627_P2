#ifndef BSNODE_H
#define BSNODE_H
#include <ostream>
template <typename T>
// Nodo del árbol: contiene un elemento y enlaces a los hijos izquierdo y derecho.
class BSNode {
public:
    T elem;
    BSNode<T>* left;
    BSNode<T>* right;
    BSNode(T elem, BSNode<T>* left = nullptr, BSNode<T>* right = nullptr)
        : elem(elem), left(left), right(right) {}
    friend std::ostream& operator<<(std::ostream& out, const BSNode& node) {
        return out << node.elem;
    }
};
#endif
