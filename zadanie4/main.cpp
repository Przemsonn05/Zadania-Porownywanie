// Zadanie 4: zawody biegowe (praktyczne)
//
// Jeden domyślny operator<=> wystarcza, żeby własny typ dało się sortować,
// wstawiać do std::set i używać jako klucza std::map.
// Część A: Runner, lista bez powtórzeń, raport startów.
// Część B: ranking sortowany po kilku polach przez std::tie.
// Część C: std::set z std::less<> i wyszukiwanie przez std::string_view.
// Część D: porównywanie kontenerów.
// Pełna treść w zadania.md.

#include <algorithm>
#include <compare>
#include <concepts>
#include <cstddef>
#include <exception>
#include <functional>
#include <iostream>
#include <list>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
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

template <class T>
constexpr bool has_all_six = requires(const T& a, const T& b) {
    { a == b } -> std::convertible_to<bool>;
    { a != b } -> std::convertible_to<bool>;
    { a < b } -> std::convertible_to<bool>;
    { a <= b } -> std::convertible_to<bool>;
    { a > b } -> std::convertible_to<bool>;
    { a >= b } -> std::convertible_to<bool>;
};

template <class Set>
constexpr bool has_transparent_compare =
    requires { typename Set::key_compare::is_transparent; };

// ---- Twoje zadanie ----

// A1. Zawodnicy mają być ułożeni jak na liście startowej: nazwisko, imię,
// rok urodzenia. Kolejność pól już się zgadza, dopisz porównanie domyślne.
struct Runner {
    std::string last_name;
    std::string first_name;
    int birth_year;
    // TODO
};

// gotowe, np. "Nowak Jan 1990"
std::string to_text(const Runner& r) {
    return r.last_name + " " + r.first_name + " " + std::to_string(r.birth_year);
}

// A2. Część osób zapisała się kilka razy. Zwróć posortowaną listę bez
// powtórzeń. Najprościej przez std::set<Runner> zbudowany z wektora,
// a potem wektor zbudowany ze zbioru.
std::vector<Runner> unique_sorted(const std::vector<Runner>& runners) {
    return runners;
}

// A3. starts ma jeden wpis za każdy bieg, w którym ktoś wystartował.
// Zwróć wiersze w postaci to_text(zawodnik) + ": " + liczba startów,
// np. "Nowak Jan 1990: 3", ułożone jak w A1. Policz starty
// w std::map<Runner, int>, a potem przejdź pętlą po mapie.
std::vector<std::string> start_report(const std::vector<Runner>& starts) {
    (void)starts;
    return {};
}

// Wynik w biegu punktowanym (gotowe).
struct Result {
    std::string runner;
    int points;
    int time_s;
};

// B. Posortuj wyniki od najlepszego: punkty malejąco, potem czas rosnąco,
// potem nazwisko rosnąco. Użyj std::sort z lambdą i std::tie.
// std::tie porównuje zawsze rosnąco. Żeby pole szło malejąco, weź je z b
// po lewej stronie, a z a po prawej.
void sort_ranking(std::vector<Result>& results) {
    (void)results;
}

// C. Nazwiska przychodzą jako std::string_view. Zwykły std::set<std::string>
// nie ma find() dla string_view, trzeba by tworzyć tymczasowy std::string.
// Zmień Registry tak, żeby używał std::less<> (drugi argument szablonu),
// a w is_registered szukaj przez registry.find(name).
using Registry = std::set<std::string>;  // TODO

bool is_registered(const Registry& registry, std::string_view name) {
    (void)registry;
    (void)name;
    return false;
}

// D1. Czy wektor i lista mają te same nazwiska w tej samej kolejności?
// == nie porówna dwóch różnych kontenerów, użyj std::equal z czterema
// iteratorami (ta wersja sprawdza też długości).
bool same_podium(const std::vector<std::string>& judge,
                 const std::list<std::string>& timing) {
    (void)judge;
    (void)timing;
    return false;
}

// D2. Porównaj czasy kolejnych okrążeń: decyduje pierwsze okrążenie, przy
// remisie drugie itd. Jeśli jedna lista jest początkiem drugiej, mniejsza
// jest krótsza. Napisz to pętlą, jak operator<=> dla Login w materiałach:
// porównuj a[i] <=> b[i], przy różnicy zwróć wynik, na końcu porównaj
// rozmiary. (std::vector ma własny <=>, ale starsze biblioteki go nie mają.)
std::strong_ordering compare_laps(const std::vector<int>& a, const std::vector<int>& b) {
    (void)a;
    (void)b;
    return std::strong_ordering::equal;
}

// ---- Testy (nie zmieniaj) ----

static std::vector<std::string> texts(const std::vector<Runner>& runners) {
    std::vector<std::string> result;
    for (const Runner& r : runners) result.push_back(to_text(r));
    return result;
}

static std::vector<std::string> names(const std::vector<Result>& results) {
    std::vector<std::string> result;
    for (const Result& r : results) result.push_back(r.runner);
    return result;
}

using Names = std::vector<std::string>;

template <class T = Runner>
static void test_runner_operators() {
    if constexpr (has_all_six<T>) {
        CHECK((T{"Nowak", "Jan", 1990} < T{"Nowak", "Piotr", 1980}));
        CHECK((T{"Kowalski", "Zenon", 2000} < T{"Nowak", "Adam", 1970}));
        CHECK((T{"Nowak", "Jan", 1990} < T{"Nowak", "Jan", 1995}));
        CHECK((T{"Nowak", "Jan", 1990} == T{"Nowak", "Jan", 1990}));
        CHECK((T{"Nowak", "Jan", 1990} != T{"Nowak", "Jan", 1991}));
    } else {
        fail("Runner nie ma wszystkich szesciu operatorow porownania");
    }
}

int main() {
    const std::vector<Runner> entries{
        {"Nowak", "Jan", 1990},
        {"Kowalska", "Anna", 1995},
        {"Nowak", "Adam", 2001},
        {"Nowak", "Jan", 1990},
        {"Wisniewska", "Ewa", 1988},
        {"Kowalska", "Anna", 1995},
        {"Nowak", "Jan", 1985},
    };

    section("CZESC A1: Runner", [] { test_runner_operators(); });

    section("CZESC A2: unique_sorted", [&entries] {
        CHECK(texts(unique_sorted(entries)) == (Names{
            "Kowalska Anna 1995",
            "Nowak Adam 2001",
            "Nowak Jan 1985",
            "Nowak Jan 1990",
            "Wisniewska Ewa 1988"}));
        CHECK(unique_sorted({}).empty());
    });

    section("CZESC A3: start_report", [&entries] {
        CHECK(start_report(entries) == (Names{
            "Kowalska Anna 1995: 2",
            "Nowak Adam 2001: 1",
            "Nowak Jan 1985: 1",
            "Nowak Jan 1990: 2",
            "Wisniewska Ewa 1988: 1"}));
        CHECK(start_report({{"Zalewski", "Olek", 1999}}) == (Names{"Zalewski Olek 1999: 1"}));
        CHECK(start_report({}).empty());
    });

    section("CZESC B: sort_ranking", [] {
        std::vector<Result> results{
            {"Lis", 80, 3000},
            {"Bury", 95, 3300},
            {"Kot", 95, 3100},
            {"Sowa", 80, 3000},
            {"Wilk", 100, 3500},
            {"Jez", 80, 2900},
        };
        sort_ranking(results);
        CHECK(names(results) == (Names{"Wilk", "Kot", "Bury", "Jez", "Lis", "Sowa"}));

        std::vector<Result> empty;
        sort_ranking(empty);
        CHECK(empty.empty());
    });

    section("CZESC C: Registry", [] {
        CHECK(has_transparent_compare<Registry>);

        const Registry registry{"Kowalska", "Nowak", "Wisniewska"};
        const std::string line = "Nowak;Zielinski;Kowalska";
        const std::string_view all = line;
        CHECK(is_registered(registry, all.substr(0, 5)));
        CHECK(!is_registered(registry, all.substr(6, 9)));
        CHECK(is_registered(registry, all.substr(all.size() - 8)));
        CHECK(!is_registered(registry, "Nowa"));
        CHECK(!is_registered(registry, ""));
        CHECK(!is_registered(Registry{}, "Nowak"));
    });

    section("CZESC D1: same_podium", [] {
        CHECK(same_podium({"Wilk", "Kot", "Bury"}, {"Wilk", "Kot", "Bury"}));
        CHECK(!same_podium({"Wilk", "Kot", "Bury"}, {"Wilk", "Bury", "Kot"}));
        CHECK(!same_podium({"Wilk", "Kot"}, {"Wilk", "Kot", "Bury"}));
        CHECK(!same_podium({"Wilk", "Kot", "Bury"}, {"Wilk", "Kot"}));
        CHECK(same_podium({}, {}));
    });

    section("CZESC D2: compare_laps", [] {
        CHECK(compare_laps({60, 62, 65}, {61, 59, 58}) == std::strong_ordering::less);
        CHECK(compare_laps({60, 62, 65}, {60, 62, 64}) == std::strong_ordering::greater);
        CHECK(compare_laps({60, 62}, {60, 62}) == std::strong_ordering::equal);
        CHECK(compare_laps({60, 62}, {60, 62, 70}) == std::strong_ordering::less);
        CHECK(compare_laps({}, {1}) < 0);
        CHECK(compare_laps({70}, {60, 50, 40}) == std::strong_ordering::greater);
    });

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
