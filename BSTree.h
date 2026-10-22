#ifndef BSTREE_H
#define BSTREE_H
#include <ostream>
#include <stdexcept>
#include "BSNode.h"
template <typename T>
class BSTree {
private:
    int nelem;
    BSNode<T>* root;
    BSNode<T>* search(BSNode<T>* node, T e) const {
        if (!node) throw std::runtime_error("Elemento no encontrado");
        if (e < node->elem) return search(node->left, e);
        if (e > node->elem) return search(node->right, e);
        return node;
    }
    BSNode<T>* insert(BSNode<T>* node, T e) {
        if (!node) return new BSNode<T>(e);
        if (e < node->elem) node->left = insert(node->left, e);
        else if (e > node->elem) node->right = insert(node->right, e);
        else throw std::runtime_error("Elemento duplicado");
        return node;
    }
    void print_inorder(std::ostream& out, BSNode<T>* node) const {
        if (!node) return;
        print_inorder(out, node->left);
        out << node->elem << " ";
        print_inorder(out, node->right);
    }
    T max(BSNode<T>* node) const {
        if (!node) throw std::runtime_error("Árbol vacío");
        if (node->right) return max(node->right);
        return node->elem;
    }
    BSNode<T>* remove_max(BSNode<T>* node) {
        if (node->right) {
            node->right = remove_max(node->right);
            return node;
        }
        BSNode<T>* child = node->left;
        delete node;
        return child;
    }
    BSNode<T>* remove(BSNode<T>* node, T e) {
        if (!node) throw std::runtime_error("Elemento no encontrado");
        if (e < node->elem) node->left = remove(node->left, e);
        else if (e > node->elem) node->right = remove(node->right, e);
        else if (node->left && node->right) {
            // Reemplaza por el mayor del subárbol izquierdo.
            node->elem = max(node->left);
            node->left = remove_max(node->left);
        } else {
            BSNode<T>* child = node->left ? node->left : node->right;
            delete node;
            return child;
        }
        return node;
    }
    void delete_cascade(BSNode<T>* node) {
        if (!node) return;
        delete_cascade(node->left);
        delete_cascade(node->right);
        delete node;
    }
public:
    BSTree() : nelem(0), root(nullptr) {}
    ~BSTree() { delete_cascade(root); }
    BSTree(const BSTree&) = delete;
    BSTree& operator=(const BSTree&) = delete;
    int size() const { return nelem; }
    T search(T e) const { return search(root, e)->elem; }
    T operator[](T e) const { return search(e); }
    void insert(T e) { root = insert(root, e); ++nelem; }
    void remove(T e) { root = remove(root, e); --nelem; }
    friend std::ostream& operator<<(std::ostream& out, const BSTree& tree) {
        tree.print_inorder(out, tree.root);
        return out;
    }
};
#endif
