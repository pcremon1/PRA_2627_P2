#ifndef HASH_TABLE_H
#define HASH_TABLE_H
#include <stdexcept>
#include "Dict.h"
#include "ListLinked.h"
#include "TableEntry.h"
template <typename V>
class HashTable : public Dict<V> {
private:
    int n;
    int max;
    ListLinked<TableEntry<V>>* table;
    int h(std::string key) {
        unsigned int sum = 0;
        for (unsigned char c : key) sum = (sum + c) % max;
        return static_cast<int>(sum);
    }
public:
    HashTable(int size) : n(0), max(size), table(nullptr) {
        if (size <= 0) throw std::invalid_argument("Capacidad no válida");
        table = new ListLinked<TableEntry<V>>[size];
    }
    ~HashTable() override { delete[] table; }
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
    int capacity() { return max; }
    int entries() override { return n; }
    void insert(std::string key, V value) override {
        int bucket = h(key);
        if (table[bucket].search(TableEntry<V>(key)) != -1)
            throw std::runtime_error("Clave duplicada");
        table[bucket].append(TableEntry<V>(key, value));
        ++n;
    }
    V search(std::string key) override {
        int bucket = h(key);
        int pos = table[bucket].search(TableEntry<V>(key));
        if (pos == -1) throw std::runtime_error("Clave no encontrada");
        return table[bucket].get(pos).value;
    }
    V remove(std::string key) override {
        int bucket = h(key);
        int pos = table[bucket].search(TableEntry<V>(key));
        if (pos == -1) throw std::runtime_error("Clave no encontrada");
        V result = table[bucket].remove(pos).value;
        --n;
        return result;
    }
    V operator[](std::string key) { return search(key); }
    friend std::ostream& operator<<(std::ostream& out, const HashTable& dict) {
        out << "Entradas: " << dict.n << ", capacidad: " << dict.max << '\n';
        for (int i = 0; i < dict.max; ++i) out << i << ": " << dict.table[i] << '\n';
        return out;
    }
};
#endif
