#ifndef BSTREE_DICT_H
#define BSTREE_DICT_H
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"
template <typename V>
class BSTreeDict : public Dict<V> {
private:
    BSTree<TableEntry<V>>* tree;
public:
    BSTreeDict() : tree(new BSTree<TableEntry<V>>()) {}
    ~BSTreeDict() override { delete tree; }
    BSTreeDict(const BSTreeDict&) = delete;
    BSTreeDict& operator=(const BSTreeDict&) = delete;
    void insert(std::string key, V value) override { tree->insert(TableEntry<V>(key, value)); }
    V search(std::string key) override { return tree->search(TableEntry<V>(key)).value; }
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
