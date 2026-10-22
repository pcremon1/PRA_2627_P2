#include <cassert>
#include <iostream>
#include <sstream>
#include "HashTable.h"
#include "BSTreeDict.h"

template <class D> void test_dict(D& dict) {
    assert(dict.entries() == 0);
    dict.insert("ab", 1);
    dict.insert("ba", 2); // Misma suma de caracteres: colisión en la tabla hash.
    dict.insert("", 3);
    assert(dict.search("ab") == 1 && dict.search("ba") == 2);
    assert(dict.remove("ab") == 1);
    assert(dict.search("ba") == 2);
    assert(dict.remove("") == 3);
    assert(dict.entries() == 1);
    bool caught = false;
    try { dict.insert("ba", 99); } catch (const std::runtime_error&) { caught = true; }
    assert(caught && dict.entries() == 1 && dict.search("ba") == 2);
    caught = false;
    try { dict.remove("ab"); } catch (const std::runtime_error&) { caught = true; }
    assert(caught && dict.entries() == 1);
    caught = false;
    try { dict.search("missing"); } catch (const std::runtime_error&) { caught = true; }
    assert(caught);
    assert(dict.remove("ba") == 2 && dict.entries() == 0);
}

int main() {
    HashTable<int> hash(1); // Todos los elementos comparten cubeta.
    BSTreeDict<int> dict;
    test_dict(hash);
    test_dict(dict);
    bool caught = false;
    try { HashTable<int> invalid(0); } catch (const std::invalid_argument&) { caught = true; }
    assert(caught);
    BSTree<int> tree;
    for (int e : {15, 7, 18, 3, 11, 9, 21}) tree.insert(e);
    std::ostringstream out;
    out << tree;
    assert(out.str() == "3 7 9 11 15 18 21 ");
    // Hoja, nodo con un hijo, nodo con dos hijos y raíz.
    for (int e : {3, 18, 7, 15, 9, 11, 21}) {
        int before = tree.size();
        tree.remove(e);
        assert(tree.size() == before - 1);
        caught = false;
        try { tree.search(e); } catch (const std::runtime_error&) { caught = true; }
        assert(caught);
    }
    assert(tree.size() == 0);
    caught = false;
    try { tree.remove(100); } catch (const std::runtime_error&) { caught = true; }
    assert(caught && tree.size() == 0);
    for (int i = 0; i < 100; ++i) tree.insert(i);
    for (int i = 99; i >= 0; --i) { assert(tree[i] == i); tree.remove(i); }
    std::cout << "Pruebas de colisiones y borrado del árbol: OK\n";
}
