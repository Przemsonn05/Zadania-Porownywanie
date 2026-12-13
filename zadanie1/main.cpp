// Zadanie 1: wersje programu i porównanie domyślne (najprostsze)
//
// auto operator<=>(const T&) const = default; daje wszystkie sześć operatorów
// porównania. Pola są porównywane po kolei, w kolejności deklaracji.
// Część A: wpisz swoje odpowiedzi w miejsce "???" w main.
// Część B: dopisz porównania do Version, Point i Release, napraw Date.
// Program wypisuje [OK] albo [BLAD] przy każdym teście, a na końcu
// "Wszystko OK.", gdy wszystko się zgadza. Pełna treść w zadania.md.

#include <algorithm>
#include <compare>
#include <concepts>
#include <exception>
#include <iostream>
#include <limits>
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

inline void check(const std::string& expr, const std::string& actual,
                  const std::string& expected) {
    const bool ok = (actual == expected);
    std::cout << (ok ? "[OK]   " : "[BLAD] ") << expr << " -> " << actual;
    if (!ok) std::cout << "   (oczekiwano: " << expected << ")";
    std::cout << '\n';
    if (!ok) ++failures;
}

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

inline std::string yes_no(bool value) { return value ? "true" : "false"; }

template <class Ordering>
static std::string ordering_name() {
    if constexpr (std::is_same_v<Ordering, std::strong_ordering>) return "strong";
    else if constexpr (std::is_same_v<Ordering, std::weak_ordering>) return "weak";
    else if constexpr (std::is_same_v<Ordering, std::partial_ordering>) return "partial";
    else return "inny typ";
}

template <class T>
constexpr bool has_equality = requires(const T& a, const T& b) {
    { a == b } -> std::convertible_to<bool>;
    { a != b } -> std::convertible_to<bool>;
};
template <class T>
constexpr bool has_ordering = requires(const T& a, const T& b) {
    { a < b } -> std::convertible_to<bool>;
    { a <= b } -> std::convertible_to<bool>;
    { a > b } -> std::convertible_to<bool>;
    { a >= b } -> std::convertible_to<bool>;
};
template <class T>
constexpr bool has_spaceship = requires(const T& a, const T& b) { a <=> b; };

// ---- Gotowe typy do części A ----

struct Score {
    int points;
    int bonus;
    auto operator<=>(const Score&) const = default;
};

// godzina zapisana odwrotnie: najpierw minuta, potem godzina
struct Clock {
    int minute;
    int hour;
    auto operator<=>(const Clock&) const = default;
};

struct Sample {
    int id;
    double value;
    auto operator<=>(const Sample&) const = default;
};

// ---- Twoje zadanie ----

// Część A jest w main. Zanim uruchomisz program, zamień każde "???" na
// true/false albo strong/weak/partial. Potem sprawdź, gdzie się pomyliłeś.

// B1. Wersje mają się porównywać jak numery wersji programów: major, potem
// minor, potem patch. Wystarczy jedna linijka z = default.
struct Version {
    int major;
    int minor;
    int patch;
    // TODO
};

// B2. Punkty można tylko sprawdzić pod kątem równości. Dopisz samo ==,
// tak żeby p1 < p2 się nie kompilowało.
struct Point {
    int x;
    int y;
    // TODO
};

// B3. Date ma porównanie domyślne, a mimo to 31.01.2024 wychodzi później niż
// 01.02.2024. Napraw to bez pisania własnego operator<=>.
struct Date {
    int day = 0;
    int month = 0;
    int year = 0;

    Date(int y, int m, int d) {
        year = y;
        month = m;
        day = d;
    }

    auto operator<=>(const Date&) const = default;
};

// B4. Wydania porównujemy najpierw po wersji, potem po nazwie kodowej.
// Dopisz porównanie domyślne. Zadziała dopiero wtedy, gdy Version też
// umie się porównywać.
struct Release {
    Version version;
    std::string codename;
    // TODO
};

// ---- Testy (nie zmieniaj, poza odpowiedziami "???") ----

// Testy operatorów są szablonami, żeby program kompilował się także wtedy,
// gdy operatorów jeszcze nie ma.

template <class T = Version>
static void test_version() {
    if constexpr (has_equality<T> && has_ordering<T> && has_spaceship<T>) {
        const T a{1, 2, 3};
        const T b{1, 10, 0};
        const T c{1, 2, 3};
        CHECK(a < b);
        CHECK(a <= b);
        CHECK(b > a);
        CHECK(b >= a);
        CHECK(a == c);
        CHECK(a != b);
        CHECK(T{2, 0, 0} > T{1, 99, 99});
        CHECK(T{1, 2, 4} > T{1, 2, 3});
        CHECK((std::is_same_v<decltype(a <=> b), std::strong_ordering>));
    } else {
        fail("Version nie ma wszystkich szesciu operatorow porownania");
    }
}

template <class T = Point>
static void test_point() {
    if constexpr (has_equality<T>) {
        CHECK(T{1, 2} == T{1, 2});
        CHECK(T{1, 2} != T{2, 1});
    } else {
        fail("Point nie ma operatora ==");
    }
    if constexpr (has_ordering<T> || has_spaceship<T>) {
        fail("Point nie powinien miec operatora < ani <=> (tylko ==)");
    } else {
        std::cout << "[OK]   Point nie ma operatora < (tak ma byc)\n";
    }
}

static void test_date() {
    CHECK(Date(2024, 1, 31) < Date(2024, 2, 1));
    CHECK(Date(2023, 12, 31) < Date(2024, 1, 1));
    CHECK(Date(2024, 5, 17) == Date(2024, 5, 17));
    CHECK(Date(2024, 5, 18) > Date(2024, 5, 17));

    std::vector<Date> dates{Date(2024, 3, 1), Date(2023, 12, 24), Date(2024, 1, 15)};
    std::sort(dates.begin(), dates.end());
    CHECK(dates[0].year == 2023 && dates[1].month == 1 && dates[2].month == 3);
}

template <class T = Release>
static void test_release() {
    if constexpr (has_equality<T> && has_ordering<T>) {
        const T old_release{{1, 9, 0}, "Zebra"};
        const T new_release{{2, 0, 0}, "Antylopa"};
        CHECK(old_release < new_release);
        CHECK(T{{2, 0, 0}, "Alfa"} < T{{2, 0, 0}, "Beta"});
        CHECK(T{{2, 0, 0}, "Alfa"} == T{{2, 0, 0}, "Alfa"});
        CHECK(T{{2, 0, 0}, "Alfa"} != T{{2, 0, 1}, "Alfa"});
    } else {
        fail("Release nie ma operatorow porownania "
             "(czy Version ma juz swoje porownanie?)");
    }
}

int main() {
    section("CZESC A: przewidywanie", [] {
        const double nan = std::numeric_limits<double>::quiet_NaN();

        check("Score{10, 0} < Score{9, 50}",
              yes_no(Score{10, 0} < Score{9, 50}), "???");
        check("Score{10, 5} <= Score{10, 5}",
              yes_no(Score{10, 5} <= Score{10, 5}), "???");
        check("Clock{50, 9} < Clock{10, 10}",
              yes_no(Clock{50, 9} < Clock{10, 10}), "???");
        check("std::string(\"Zebra\") < std::string(\"antylopa\")",
              yes_no(std::string("Zebra") < std::string("antylopa")), "???");
        check("std::string(\"kot\") < std::string(\"kotek\")",
              yes_no(std::string("kot") < std::string("kotek")), "???");
        check("std::string(\"10\") < std::string(\"9\")",
              yes_no(std::string("10") < std::string("9")), "???");
        check("rodzaj porzadku: 3 <=> 5",
              ordering_name<decltype(3 <=> 5)>(), "???");
        check("rodzaj porzadku: 2.5 <=> 1.0",
              ordering_name<decltype(2.5 <=> 1.0)>(), "???");
        check("rodzaj porzadku: Sample{} <=> Sample{}",
              ordering_name<decltype(Sample{} <=> Sample{})>(), "???");
        check("1.0 < nan || 1.0 > nan || 1.0 == nan",
              yes_no(1.0 < nan || 1.0 > nan || 1.0 == nan), "???");
    });

    section("CZESC B1: Version", [] { test_version(); });
    section("CZESC B2: Point", [] { test_point(); });
    section("CZESC B3: Date", [] { test_date(); });
    section("CZESC B4: Release", [] { test_release(); });

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
