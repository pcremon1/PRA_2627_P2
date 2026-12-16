#ifndef DICT_H
#define DICT_H
#include <string>
template <typename V>
// Interfaz de diccionario: relaciona claves de texto con valores de tipo V.
class Dict {
public:
    // El destructor virtual permite usar correctamente clases derivadas mediante Dict<V>*.
    virtual ~Dict() = default;
    virtual void insert(std::string key, V value) = 0;
    virtual V search(std::string key) = 0;
    virtual V remove(std::string key) = 0;
    virtual int entries() = 0;
};
#endif
