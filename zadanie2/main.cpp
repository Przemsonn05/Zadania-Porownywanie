// Zadanie 2: wynik operatora <=> i bezpieczne porównania liczb (najprostsze)
//
// a <=> b zwraca strong_ordering, weak_ordering albo partial_ordering.
// Taki wynik porównuje się z 0 albo sprawdza funkcjami std::is_lt, is_eq...
// W części C porównujesz int z liczbami bez znaku przez std::cmp_*.
// Program wypisuje [OK] albo [BLAD] przy każdym teście, a na końcu
// "Wszystko OK.", gdy wszystko się zgadza. Pełna treść w zadania.md.

#include <compare>
#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <limits>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// ---- Narzędzia testowe (nie zmieniaj) ----

static int failures = 0;

inline void report(bool ok, const char* text) {
    std::cout << (ok ? "[OK]   " : "[BLAD] ") << text << '\n';
    if (!ok) ++failures;
}

#define CHECK(...) report(static_cast<bool>(__VA_ARGS__), #__VA_ARGS__)

template <class F>
static void section(const char* title, F body) {
    std::cout << "\n== " << title << " ==\n";
    try {
        body();
    } catch (const std::exception& e) {
        std::cout << "[BLAD] wyjatek: " << e.what() << '\n';
        ++failures;
    }
}

// ---- Twoje zadanie ----

// A. Zwróć "less", "equivalent", "greater" albo "unordered" (np. gdy w
// porównaniu był NaN). Porównuj wynik z zerem: o < 0, o == 0, o > 0.
// Dla unordered wszystkie trzy dają false.
std::string describe(std::partial_ordering o) {
    (void)o;
    return "TODO";
}

// B1. Zwróć wynik porównania a i b operatorem <=>.
std::strong_ordering compare_ints(int a, int b) {
    (void)a;
    (void)b;
    return std::strong_ordering::equal;
}

// B2. Zamień wynik na -1, 0 albo 1 (tak działa <=> w Perlu i Ruby).
// Użyj std::is_lt, std::is_eq, std::is_gt zamiast porównań z zerem.
int to_sign(std::strong_ordering o) {
    (void)o;
    return 42;
}

// B3. Porównaj liczby według wartości bezwzględnej (std::abs). Wtedy -3 i 3
// są równoważne, choć to różne liczby, dlatego typ wyniku to weak_ordering.
// int <=> int daje strong_ordering, który sam zamieni się na weak_ordering.
std::weak_ordering compare_abs(int a, int b) {
    (void)a;
    (void)b;
    return std::weak_ordering::equivalent;
}

// Część C. Przy porównaniu int z liczbą bez znaku int jest zamieniany na typ
// bez znaku, więc -1 staje się ogromną liczbą. Użyj funkcji z <utility>,
// bez zwykłych <, >, == i bez rzutowania.

// C1. Czy tekst ma więcej znaków niż limit? Limit może być ujemny
// (-1 oznacza brak limitu). Użyj std::cmp_greater.
bool longer_than(const std::string& text, int limit) {
    (void)text;
    (void)limit;
    return false;
}

// C2. Czy liczba zmieści się w unsigned char? Użyj std::in_range.
bool fits_in_byte(int value) {
    (void)value;
    return true;
}

// C3. Ile liczb z wektora jest mniejszych od limit? Limit może być ujemny.
// Użyj std::cmp_less w pętli.
int count_less_than(const std::vector<unsigned int>& values, int limit) {
    (void)values;
    (void)limit;
    return -1;
}

// ---- Testy (nie zmieniaj) ----

int main() {
    section("CZESC A: describe", [] {
        const double nan = std::numeric_limits<double>::quiet_NaN();
        CHECK(describe(1.0 <=> 2.0) == "less");
        CHECK(describe(2.0 <=> 2.0) == "equivalent");
        CHECK(describe(3.0 <=> 2.0) == "greater");
        CHECK(describe(1.0 <=> nan) == "unordered");
        CHECK(describe(nan <=> nan) == "unordered");
        CHECK(describe(3 <=> 5) == "less");
        CHECK(describe(7 <=> 7) == "equivalent");
        CHECK(describe(std::weak_ordering::greater) == "greater");
    });

    section("CZESC B1: compare_ints", [] {
        CHECK(compare_ints(1, 2) == std::strong_ordering::less);
        CHECK(compare_ints(7, 7) == std::strong_ordering::equal);
        CHECK(compare_ints(9, -9) == std::strong_ordering::greater);
        CHECK(compare_ints(-5, -4) < 0);
    });

    section("CZESC B2: to_sign", [] {
        CHECK(to_sign(std::strong_ordering::less) == -1);
        CHECK(to_sign(std::strong_ordering::equal) == 0);
        CHECK(to_sign(std::strong_ordering::greater) == 1);
        CHECK(to_sign(10 <=> 3) == 1);
    });

    section("CZESC B3: compare_abs", [] {
        CHECK((std::is_same_v<decltype(compare_abs(1, 2)), std::weak_ordering>));
        CHECK(compare_abs(-3, 3) == 0);
        CHECK(compare_abs(-3, 3) == std::weak_ordering::equivalent);
        CHECK(compare_abs(2, -5) < 0);
        CHECK(compare_abs(-10, 4) > 0);
    });

    section("CZESC C1: longer_than", [] {
        CHECK(longer_than("Ala ma kota", 5));
        CHECK(!longer_than("kot", 3));
        CHECK(!longer_than("", 0));
        CHECK(longer_than("", -1));
        CHECK(longer_than("abc", -1000));
        CHECK(!longer_than("abc", std::numeric_limits<int>::max()));
    });

    section("CZESC C2: fits_in_byte", [] {
        CHECK(fits_in_byte(0));
        CHECK(fits_in_byte(200));
        CHECK(fits_in_byte(255));
        CHECK(!fits_in_byte(256));
        CHECK(!fits_in_byte(-1));
        CHECK(!fits_in_byte(100000));
    });

    section("CZESC C3: count_less_than", [] {
        const std::vector<unsigned int> values{0u, 3u, 10u, 4000000000u, 7u};
        CHECK(count_less_than(values, 5) == 2);
        CHECK(count_less_than(values, 11) == 4);
        CHECK(count_less_than(values, 0) == 0);
        CHECK(count_less_than(values, -1) == 0);
        CHECK(count_less_than(values, std::numeric_limits<int>::max()) == 4);
        CHECK(count_less_than({}, 100) == 0);
    });

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
