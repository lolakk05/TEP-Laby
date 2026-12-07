# Szablony

## C++ a JAVA

Java:

- nazwa: generyczne
- co: klasy, funkcje
- parametry: typy (klasy)
- implementacja:  `ArrayList<T>` (T) -> kompilacja, wycieranie typów -> (Object) `ArrayList`  (typ surowy)
- plusy: oszczędzanie pamięci (jedna implementacja)

C++:

- nazwa: szablony
- co: klasy, funkcje (zmienne od C++17)
- parametry: type (dowolne), wartości(całkowitoliczbowe, logiczne, string), szablony
- `std::vector<T>` -> osobne niezależne klasy
- minusy: pulchnięcie kodu (ang. code bloat)
- plusy: generowanie jedynie wykorzystywany kod, możliwość definiowania implementacji dedykowanych dla wybranych parametrów

## Szablony w C++

Dwa terminy:

- konkretyzacja (instantiation) - okresla moment w który zostanie wygenerowany kod
- specjalizacja (specialization) - dedykowana implementacja
  - pełna (full/explicit specialization) - wszystkie parametry dane - klasy czy funkcje
  - częściowa (partial specialization) - konkretne typy czy wartosci, część parametrów nieznana - tylko klasy, bo funkcje można przeciążąć

Szablony deklarujemy i definiujemy w plikach nagłówkowych

## Przykład

```cpp
//I
//Cell.hpp
//przypomina jave wiec tak nie lubimy
template<typename/class T>
class Cell {
    public: 
        Cell(const& T value): value(value) {}
        T& get() { return value; }
    private:
        T value;
};

//II
//Cell.hpp
template<typename T> 
class Cell {
    public:
        Cell(const& T value);
        T& get();
    private:
        T value;
}

template<typename T>
Cell<T>::Cell(const& T value): value(value) {}

template<typename T>
T& Cell<T>::get() { return value; }

//III
//Cell.hpp  
#include "Cell.tpp"
//Cell.tpp
```

```cpp
//cell.tpp
template<typename T, typename<class> Collection>
void sort(Collection<T>& collection);


"Od ogółu do szczegółu" 
template<typename T>
class Cell {
    //...
}
template<>
class Cell<int> {
    public:
        Cell(int value);
        int& get();
    private:
        int value;
}

//main.cpp
Cell<int> cell(5);
CellOfInt cell2(5);

//Cell.cpp
Cell<int>::Cell(int value): value(value) {}
//Cell<int> to zwykła klasa => jej metody to zwykłe funkcje

template<typename T>
class Cell<T*> {
    public:
        Cell(T* const ptr);
}
```
