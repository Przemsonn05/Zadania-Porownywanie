# Porównywanie w C++20: zadania

Pięć zadań do materiałów „Porównywanie w C++20: `operator<=>`, `= default`”. Treść jest w [zadania.md](zadania.md).

- zadanie 1 (najprostsze): porównanie domyślne, kolejność pól
- zadanie 2 (najprostsze): wynik `<=>`, `std::cmp_*`, `std::in_range`
- zadanie 3 (konkretne): własny `operator<=>` dla ułamków i odczytów z czujnika
- zadanie 4 (praktyczne): zawody biegowe, `std::set`, `std::map`, `std::tie`
- zadanie 5 (praktyczne): kolejka zgłoszeń, `priority_queue`, koncepty

## Wymagania

Potrzebny jest kompilator z C++20:

- GCC 10 lub nowszy,
- Clang 10 lub nowszy (z `libc++` co najmniej wersja 16),
- na macOS Xcode 15 lub nowszy; ze starszym Xcode zainstaluj `gcc` przez Homebrew,
- Visual Studio 2019 16.10 lub nowsze.

CMake jest opcjonalny, ale musi być w wersji co najmniej 3.12.

Część C1 w zadaniu 5 (dla chętnych) nie zadziała na GCC 10. Test wtedy pokaże `[BLAD]`, ale nie blokuje zaliczenia.

## Kompilacja

Bez CMake, w katalogu zadania:

```
g++ -std=c++20 -Wall -Wextra -pedantic main.cpp -o program
./program
```

Na macOS zamiast `g++` można użyć `clang++`. W Visual Studio (Developer Command Prompt):

```
cl /EHsc /std:c++20 /utf-8 /W4 main.cpp /Fe:program.exe
program.exe
```

Z CMake, w katalogu głównym:

```
cmake -S zadanie1 -B zadanie1/build
cmake --build zadanie1/build
./zadanie1/build/program
```

Na Windowsie z Visual Studio program będzie w `zadanie1\build\Debug\program.exe`.

## Jak pracować

Uzupełniasz miejsca oznaczone `TODO` w `main.cpp`. Testów nie zmieniasz (wyjątkiem są odpowiedzi `"???"` w zadaniu 1). Linie `(void)x;` są tylko po to, żeby kompilator nie ostrzegał o nieużywanym argumencie, można je usunąć.

Na początku program się kompiluje i pokazuje błędy. Zadanie jest zrobione, kiedy na końcu wypisze `Wszystko OK.`

## Typowe problemy

- `use of deleted function ... operator<=>`: któreś pole nie umie się porównać, więc domyślny `<=>` został usunięty.
- `no match for 'operator=='` po napisaniu własnego `<=>`: trzeba dopisać `==`, ręczny `<=>` go nie daje.
- Ostrzeżenie `-Wsign-compare`: porównujesz `int` z liczbą bez znaku, użyj `std::cmp_*`.
- Na macOS błąd przy porównywaniu `std::string` albo usunięty `<=>` w strukturze z napisem: za stary Xcode.
- `CXX_STANDARD is set to invalid value '20'`: za stary CMake.
