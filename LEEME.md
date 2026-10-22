# Práctica 2: estructuras de datos

```bash
make test
```

## Parte 1: tabla hash

- `Dict.h`: interfaz de diccionario.
- `TableEntry.h`: par clave y valor; compara por clave.
- `HashTable.h`: suma los caracteres de la clave y calcula el resto.
  Las claves que caen en la misma cubeta se guardan en una lista enlazada.
- `List.h`, `Node.h` y `ListLinked.h`: reutilizados de P1.

## Parte 2: árbol binario de búsqueda

- `BSNode.h`: elemento e hijos izquierdo y derecho.
- `BSTree.h`: busca, inserta y borra de forma recursiva.
  Al borrar un nodo con dos hijos usa el mayor del subárbol izquierdo.
- `BSTreeDict.h`: usa un árbol de TableEntry como diccionario.

Una clave duplicada o inexistente lanza `std::runtime_error`.
Las clases propietarias de memoria no se copian. Se usa C++17 para las
inicializaciones del tipo `BSTree<int> tree = BSTree<int>()` de los tests.

## Pruebas

Los cuatro tests descargados prueban TableEntry, HashTable, BSTree y BSTreeDict.
`testBSNode` comprueba los enlaces de un nodo.
`testLimites` comprueba colisiones, claves vacías, duplicados, búsquedas fallidas,
y borrado de hojas, nodos con uno o dos hijos y la raíz.

GitHub queda pendiente.
