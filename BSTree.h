#ifndef BSTREE_H
#define BSTREE_H
#include <ostream>
#include <stdexcept>
#include "BSNode.h"
template <typename T>
// Árbol binario de búsqueda: los menores van a la izquierda y los mayores a la derecha.
class BSTree {
private:
    int nelem;
    BSNode<T>* root;
    // Buscamos recursivamente el elemento en el subárbol que empieza en node.
    BSNode<T>* search(BSNode<T>* node, T e) const {
        // Si llegamos a un enlace vacío, el elemento no está en el árbol.
        if (!node) throw std::runtime_error("Elemento no encontrado");
        // Si es menor buscamos en el subárbol izquierdo; si es mayor, en el derecho.
        if (e < node->elem) return search(node->left, e);
        if (e > node->elem) return search(node->right, e);
        return node;
    }
    // Descendemos hasta el hueco que corresponde al nuevo elemento.
    BSNode<T>* insert(BSNode<T>* node, T e) {
        // Al encontrar un enlace vacío creamos el nodo.
        if (!node) return new BSNode<T>(e);
        // Elegimos la rama según el orden; una igualdad se rechaza como duplicado.
        if (e < node->elem) node->left = insert(node->left, e);
        else if (e > node->elem) node->right = insert(node->right, e);
        else throw std::runtime_error("Elemento duplicado");
        return node;
    }
    // Visitamos izquierda, nodo y derecha para mostrar los elementos ordenados.
    void print_inorder(std::ostream& out, BSNode<T>* node) const {
        // Un subárbol vacío termina esta llamada recursiva.
        if (!node) return;
        print_inorder(out, node->left);
        out << node->elem << " ";
        print_inorder(out, node->right);
    }
    // El mayor elemento de un subárbol está siguiendo los enlaces derechos.
    T max(BSNode<T>* node) const {
        // No hay máximo si el subárbol está vacío.
        if (!node) throw std::runtime_error("Árbol vacío");
        if (node->right) return max(node->right);
        return node->elem;
    }
    // Borramos el máximo conservando su posible hijo izquierdo.
    BSNode<T>* remove_max(BSNode<T>* node) {
        // Mientras exista un hijo derecho, seguimos buscando el máximo.
        if (node->right) {
            node->right = remove_max(node->right);
            return node;
        }
        BSNode<T>* child = node->left;
        delete node;
        return child;
    }
    // Buscamos recursivamente el nodo que se debe borrar.
    BSNode<T>* remove(BSNode<T>* node, T e) {
        // Si llegamos a un enlace vacío, el elemento no está en el árbol.
        if (!node) throw std::runtime_error("Elemento no encontrado");
        // Descendemos por la rama izquierda o derecha según el valor buscado.
        if (e < node->elem) node->left = remove(node->left, e);
        else if (e > node->elem) node->right = remove(node->right, e);
        // Si tiene dos hijos, lo sustituimos por el máximo del subárbol izquierdo.
        else if (node->left && node->right) {
            // Reemplaza por el mayor del subárbol izquierdo.
            node->elem = max(node->left);
            node->left = remove_max(node->left);
        // Si tiene cero o un hijo, su hijo ocupa su lugar antes de liberarlo.
        } else {
            BSNode<T>* child = node->left ? node->left : node->right;
            delete node;
            return child;
        }
        return node;
    }
    // Liberamos primero ambos subárboles y después el nodo actual.
    void delete_cascade(BSNode<T>* node) {
        // Un subárbol vacío termina esta llamada recursiva.
        if (!node) return;
        delete_cascade(node->left);
        delete_cascade(node->right);
        delete node;
    }
public:
    // El árbol empieza vacío, con raíz nula y cero elementos.
    BSTree() : nelem(0), root(nullptr) {}
    ~BSTree() { delete_cascade(root); }
    BSTree(const BSTree&) = delete;
    BSTree& operator=(const BSTree&) = delete;
    int size() const { return nelem; }
    T search(T e) const { return search(root, e)->elem; }
    T operator[](T e) const { return search(e); }
    // Los métodos públicos arrancan la recursión en la raíz y actualizan el tamaño.
    void insert(T e) { root = insert(root, e); ++nelem; }
    void remove(T e) { root = remove(root, e); --nelem; }
    friend std::ostream& operator<<(std::ostream& out, const BSTree& tree) {
        tree.print_inorder(out, tree.root);
        return out;
    }
};
#endif
