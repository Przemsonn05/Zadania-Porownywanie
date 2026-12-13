// Zadanie 3: własny operator<=> (konkretne)
//
// = default porównuje pola po kolei, a to nie zawsze ma sens: 1/2 i 2/4
// mają różne pola, a są równe. Wtedy operator<=> piszemy sami i sami
// wybieramy typ wyniku. Ręcznie napisany <=> nie daje operatora ==.
// Część A: Fraction <=> Fraction (weak_ordering).
// Część B: Fraction porównywany z int.
// Część C: Reading (partial_ordering).
// Pełna treść w zadania.md.

#include <algorithm>
#include <compare>
#include <concepts>
#include <exception>
#include <iostream>
#include <set>
#include <string>
#include <type_traits>
#include <vector>

// ---- Narzędzia testowe (nie zmieniaj) ----

static int failures = 0;

inline void report(bool ok, const char* text) {
    std::cout << (ok ? "[OK]   " : "[BLAD] ") << text << '\n';
    if (!ok) ++failures;
}

#define CHECK(...) report(static_cast<bool>(__VA_ARGS__), #__VA_ARGS__)

inline void fail(const std::string& message) {
    std::cout << "[BLAD] " << message << '\n';
    ++failures;
}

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

template <class A, class B = A>
constexpr bool has_equality = requires(const A& a, const B& b) {
    { a == b } -> std::convertible_to<bool>;
    { b == a } -> std::convertible_to<bool>;
    { a != b } -> std::convertible_to<bool>;
    { b != a } -> std::convertible_to<bool>;
};
template <class A, class B = A>
constexpr bool has_ordering = requires(const A& a, const B& b) {
    { a < b } -> std::convertible_to<bool>;
    { b < a } -> std::convertible_to<bool>;
    { a <= b } -> std::convertible_to<bool>;
    { a > b } -> std::convertible_to<bool>;
    { b >= a } -> std::convertible_to<bool>;
};
template <class A, class B = A>
constexpr bool has_spaceship = requires(const A& a, const B& b) { a <=> b; };

// ---- Twoje zadanie ----

// Ułamek num/den. Mianownik jest zawsze dodatni, ułamek nie jest skracany
// (Fraction{2, 4} przechowuje 2 i 4).
//
// Część A. Dopisz:
//   std::weak_ordering operator<=>(const Fraction& o) const
//   bool operator==(const Fraction& o) const
// Porównuj wartości ułamków: przy dodatnich mianownikach a/b < c/d wtedy,
// gdy a*d < c*b. Mnóż na long long, bo iloczyn może nie zmieścić się w int.
// == możesz zapisać jako (*this <=> o) == 0.
//
// Część B. Dopisz jeszcze wersje dla int:
//   std::weak_ordering operator<=>(int value) const
//   bool operator==(int value) const
// Liczba n to ułamek n/1. Wystarczy ułamek po lewej stronie, bo kompilator
// sam spróbuje zamienić operandy (2 == f, 1 < f też zadziałają).
struct Fraction {
    int num;
    int den;

    // TODO
};

// Część C. Odczyt z czujnika. Gdy valid == false, odczytu nie da się
// porównać z niczym, tak jak NaN. Dopisz:
//   std::partial_ordering operator<=>(const Reading& o) const
//     - unordered, jeśli któryś odczyt jest błędny,
//     - w przeciwnym razie porównanie pól celsius,
//   bool operator==(const Reading& o) const
//     - true tylko dla dwóch poprawnych odczytów z tą samą temperaturą.
// Nie porównuj celsius w błędnym odczycie, może tam być cokolwiek.
struct Reading {
    double celsius;
    bool valid;

    // TODO
};

// ---- Testy (nie zmieniaj) ----

// Testy są szablonami, żeby program kompilował się bez operatorów.

template <class F = Fraction>
static void test_fraction() {
    if constexpr (!has_spaceship<F>) {
        fail("Fraction nie ma operatora <=>");
    } else {
        CHECK((std::is_same_v<decltype(F{1, 2} <=> F{1, 3}), std::weak_ordering>));
        CHECK(F{1, 3} < F{1, 2});
        CHECK(F{1, 2} > F{1, 3});
        CHECK(F{-1, 2} < F{1, 3});
        CHECK(F{-1, 2} < F{-1, 3});
        CHECK(F{3, 4} >= F{6, 8});
        CHECK(F{3, 4} <= F{6, 8});
        CHECK(F{2, 3} > F{3, 5});
        CHECK((F{1, 2} <=> F{2, 4}) == 0);
        CHECK(F{1000000000, 1} > F{2000000000, 3});
        CHECK(F{2000000000, 3} < F{1000000000, 1});
    }

    if constexpr (!has_equality<F>) {
        fail("Fraction nie ma operatora == (recznie napisany <=> go nie daje)");
    } else {
        CHECK(F{1, 2} == F{2, 4});
        CHECK(F{2, 4} == F{1, 2});
        CHECK(F{0, 5} == F{0, 1});
        CHECK(F{1, 2} != F{1, 3});
        CHECK(!(F{1, 2} != F{3, 6}));
    }

    if constexpr (has_ordering<F> && has_equality<F>) {
        std::set<F> unique{F{1, 2}, F{2, 4}, F{3, 6}, F{1, 3}, F{2, 3}};
        CHECK(unique.size() == 3);
        CHECK(unique.begin()->num == 1 && unique.begin()->den == 3);

        std::vector<F> v{F{3, 4}, F{-2, 3}, F{1, 8}, F{1, 2}};
        std::sort(v.begin(), v.end());
        CHECK(v[0] == F{-2, 3} && v[1] == F{1, 8} && v[2] == F{1, 2} && v[3] == F{3, 4});
    }
}

template <class F = Fraction>
static void test_fraction_int() {
    if constexpr (!has_spaceship<F, int> || !has_ordering<F, int>) {
        fail("brak operatora <=> dla Fraction i int");
    } else {
        CHECK((std::is_same_v<decltype(F{1, 2} <=> 1), std::weak_ordering>));
        CHECK(F{1, 2} < 1);
        CHECK(F{3, 2} > 1);
        CHECK(1 < F{3, 2});
        CHECK(0 > F{-1, 4});
        CHECK(F{-7, 2} < -3);
        CHECK(F{9, 3} <= 3);
        CHECK((F{1, 2} <=> 0) > 0);
        CHECK(F{1000000000, 3} < 800000000);
    }

    if constexpr (!has_equality<F, int>) {
        fail("brak operatora == dla Fraction i int");
    } else {
        CHECK(F{4, 2} == 2);
        CHECK(2 == F{4, 2});
        CHECK(F{0, 7} == 0);
        CHECK(F{5, 2} != 2);
        CHECK(3 != F{5, 2});
    }
}

template <class R = Reading>
static void test_reading() {
    if constexpr (!has_spaceship<R>) {
        fail("Reading nie ma operatora <=>");
    } else {
        const R cold{-5.0, true};
        const R warm{21.5, true};
        const R broken{0.0, false};
        const R broken_hot{999.0, false};

        CHECK((std::is_same_v<decltype(cold <=> warm), std::partial_ordering>));
        CHECK((cold <=> warm) == std::partial_ordering::less);
        CHECK((warm <=> cold) == std::partial_ordering::greater);
        CHECK((warm <=> R{21.5, true}) == std::partial_ordering::equivalent);
        CHECK((cold <=> broken) == std::partial_ordering::unordered);
        CHECK((broken <=> cold) == std::partial_ordering::unordered);
        CHECK((broken <=> broken) == std::partial_ordering::unordered);
        CHECK(cold < warm);
        CHECK(!(cold < broken) && !(cold > broken) && !(cold <= broken) && !(cold >= broken));
        CHECK(!(broken_hot > cold));
    }

    if constexpr (!has_equality<R>) {
        fail("Reading nie ma operatora == (recznie napisany <=> go nie daje)");
    } else {
        const R warm{21.5, true};
        const R broken{0.0, false};
        CHECK(warm == R{21.5, true});
        CHECK(warm != R{21.0, true});
        CHECK(!(broken == broken));
        CHECK(broken != broken);
        CHECK(!(warm == R{21.5, false}));
    }
}

int main() {
    section("CZESC A: Fraction <=> Fraction", [] { test_fraction(); });
    section("CZESC B: Fraction <=> int", [] { test_fraction_int(); });
    section("CZESC C: Reading", [] { test_reading(); });

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
