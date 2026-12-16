#ifndef BSTREE_DICT_H
#define BSTREE_DICT_H
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"
template <typename V>
// Diccionario que guarda entradas clave-valor en un árbol ordenado por clave.
class BSTreeDict : public Dict<V> {
private:
    // El árbol se reserva dinámicamente y se libera en el destructor.
    BSTree<TableEntry<V>>* tree;
public:
    BSTreeDict() : tree(new BSTree<TableEntry<V>>()) {}
    ~BSTreeDict() override { delete tree; }
    BSTreeDict(const BSTreeDict&) = delete;
    BSTreeDict& operator=(const BSTreeDict&) = delete;
    // Creamos una entrada y delegamos la inserción en el árbol.
    void insert(std::string key, V value) override { tree->insert(TableEntry<V>(key, value)); }
    // Buscamos por clave y devolvemos el valor guardado.
    V search(std::string key) override { return tree->search(TableEntry<V>(key)).value; }
    // Primero recuperamos el valor y después eliminamos la entrada del árbol.
    V remove(std::string key) override {
        V result = search(key);
        tree->remove(TableEntry<V>(key));
        return result;
    }
    int entries() override { return tree->size(); }
    V operator[](std::string key) { return search(key); }
    friend std::ostream& operator<<(std::ostream& out, const BSTreeDict& dict) {
        return out << *dict.tree;
    }
};
#endif
