#ifndef HASH_TABLE_H
#define HASH_TABLE_H
#include <stdexcept>
#include "Dict.h"
#include "ListLinked.h"
#include "TableEntry.h"
template <typename V>
// Diccionario con un array de cubetas; cada cubeta es una lista enlazada.
class HashTable : public Dict<V> {
private:
    // n cuenta las entradas y max indica cuántas cubetas tiene la tabla.
    int n;
    int max;
    ListLinked<TableEntry<V>>* table;
    // Calculamos la cubeta sumando los bytes de la clave y aplicando el resto.
    int h(std::string key) {
        unsigned int sum = 0;
        // Aplicar el resto en cada suma mantiene el mismo resultado final.
        for (unsigned char c : key) sum = (sum + c) % max;
        return static_cast<int>(sum);
    }
public:
    HashTable(int size) : n(0), max(size), table(nullptr) {
        // La tabla necesita al menos una cubeta para poder calcular el resto.
        if (size <= 0) throw std::invalid_argument("Capacidad no válida");
        table = new ListLinked<TableEntry<V>>[size];
    }
    ~HashTable() override { delete[] table; }
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
    int capacity() { return max; }
    int entries() override { return n; }
    // Buscamos la cubeta y añadimos la entrada si la clave no está repetida.
    void insert(std::string key, V value) override {
        int bucket = h(key);
        // Si la clave ya aparece en su lista, no permitimos duplicarla.
        if (table[bucket].search(TableEntry<V>(key)) != -1)
            throw std::runtime_error("Clave duplicada");
        table[bucket].append(TableEntry<V>(key, value));
        ++n;
    }
    // Buscamos la clave dentro de la lista de su cubeta.
    V search(std::string key) override {
        int bucket = h(key);
        int pos = table[bucket].search(TableEntry<V>(key));
        // Si la lista no contiene la clave, avisamos con una excepción.
        if (pos == -1) throw std::runtime_error("Clave no encontrada");
        return table[bucket].get(pos).value;
    }
    // Retiramos la entrada de la cubeta y devolvemos su valor.
    V remove(std::string key) override {
        int bucket = h(key);
        int pos = table[bucket].search(TableEntry<V>(key));
        // Si la lista no contiene la clave, avisamos con una excepción.
        if (pos == -1) throw std::runtime_error("Clave no encontrada");
        V result = table[bucket].remove(pos).value;
        --n;
        return result;
    }
    V operator[](std::string key) { return search(key); }
    friend std::ostream& operator<<(std::ostream& out, const HashTable& dict) {
        out << "Entradas: " << dict.n << ", capacidad: " << dict.max << '\n';
        // Mostramos las listas de todas las cubetas, incluidas las vacías.
        for (int i = 0; i < dict.max; ++i) out << i << ": " << dict.table[i] << '\n';
        return out;
    }
};
#endif
