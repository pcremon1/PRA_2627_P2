#ifndef TABLE_ENTRY_H
#define TABLE_ENTRY_H
#include <ostream>
#include <string>
template <typename V>
// Representa una entrada del diccionario: una clave y su valor.
class TableEntry {
public:
    std::string key;
    V value;
    TableEntry() : key(""), value() {}
    TableEntry(std::string key) : key(key), value() {}
    TableEntry(std::string key, V value) : key(key), value(value) {}
    // Las comparaciones usan solo la clave, no el valor.
    friend bool operator==(const TableEntry& a, const TableEntry& b) { return a.key == b.key; }
    friend bool operator!=(const TableEntry& a, const TableEntry& b) { return !(a == b); }
    // El árbol ordenará las entradas por sus claves de texto.
    friend bool operator<(const TableEntry& a, const TableEntry& b) { return a.key < b.key; }
    friend bool operator>(const TableEntry& a, const TableEntry& b) { return a.key > b.key; }
    friend std::ostream& operator<<(std::ostream& out, const TableEntry& e) {
        return out << "('" << e.key << "' => " << e.value << ")";
    }
};
#endif
