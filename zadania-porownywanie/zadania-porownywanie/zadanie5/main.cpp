// Zadanie 5: helpdesk, kolejka zgłoszeń (praktyczne)
//
// Zgłoszenia obsługujemy od najpilniejszych, a przy tym samym priorytecie
// od najstarszych. Ten porządek nie zgadza się z kolejnością pól, więc
// operator<=> piszesz sam.
// Część A: Ticket, sortowanie i kolejka priorytetowa.
// Część B: szablony ograniczone konceptami.
// Część C (dla chętnych): stary typ z samymi == i <, sortowanie z NaN.
// Do "Wszystko OK." wystarczą części A i B. Pełna treść w zadania.md.

#include <algorithm>
#include <cmath>
#include <compare>
#include <concepts>
#include <exception>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <type_traits>
#include <vector>

// ---- Narzędzia testowe (nie zmieniaj) ----

static int failures = 0;
static int extra_failures = 0;  // część C, nie blokuje zaliczenia

inline void report(bool ok, const char* text) {
    std::cout << (ok ? "[OK]   " : "[BLAD] ") << text << '\n';
    if (!ok) ++failures;
}

inline void report_extra(bool ok, const char* text) {
    std::cout << (ok ? "[OK]   " : "[BLAD] ") << text << '\n';
    if (!ok) ++extra_failures;
}

#define CHECK(...) report(static_cast<bool>(__VA_ARGS__), #__VA_ARGS__)
#define CHECK_EXTRA(...) report_extra(static_cast<bool>(__VA_ARGS__), #__VA_ARGS__)

inline void fail(const std::string& message) {
    std::cout << "[BLAD] " << message << '\n';
    ++failures;
}

inline void fail_extra(const std::string& message) {
    std::cout << "[BLAD] " << message << '\n';
    ++extra_failures;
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

// ---- Gotowe typy ----

// enum class ma wbudowany <=>: Low < Normal < High < Critical
enum class Priority { Low, Normal, High, Critical };

struct Date {
    int year;
    int month;
    int day;
    auto operator<=>(const Date&) const = default;
};

// ---- Twoje zadanie ----

// A1. Zgłoszenie jest "mniejsze", jeśli ma być obsłużone wcześniej:
// najpierw wyższy priorytet, przy tym samym priorytecie starsza data,
// przy tej samej dacie mniejsze id. Uzupełnij operator<=> i dopisz ==.
// Kolejne kryteria najwygodniej sprawdzać tak:
//     if (auto c = ... <=> ...; c != 0) return c;
// Priorytet ma iść malejąco, więc tam zamień strony (o.priority <=> priority).
struct Ticket {
    int id;
    Priority priority;
    Date created;

    std::strong_ordering operator<=>(const Ticket& o) const {
        (void)o;
        return std::strong_ordering::equal;  // TODO
    }

    // TODO: operator==
};

// A2. Zwróć id zgłoszeń w kolejności obsługi. Wystarczy std::sort bez
// komparatora.
std::vector<int> processing_order(std::vector<Ticket> tickets) {
    (void)tickets;
    return {};
}

// A3. Włóż zgłoszenia do kolejki
//     std::priority_queue<Ticket, std::vector<Ticket>, std::greater<>>
// zdejmij z niej co najwyżej count zgłoszeń i zwróć ich id.
// Zwykła priority_queue zwraca na top() największy element, a nam chodzi
// o najmniejszy, stąd std::greater<>.
std::vector<int> serve(const std::vector<Ticket>& arrivals, int count) {
    (void)arrivals;
    (void)count;
    return {};
}

// B1. Zwróć low, gdy value < low, high, gdy high < value, a w przeciwnym
// razie value. Zamień "class T" na std::totally_ordered T, żeby dla typu
// bez < wywołanie w ogóle się nie kompilowało.
template <class T>  // TODO
const T& clamp_to(const T& value, const T& low, const T& high) {
    (void)low;
    (void)high;
    return value;
}

// B2. Zwróć "less", "equivalent", "greater" albo "unordered". Porównaj
// przez std::compare_three_way{}(a, b), zapisz wynik do zmiennej typu
// std::partial_ordering i sprawdź jak w zadaniu 2. Ogranicz szablon
// konceptem std::three_way_comparable.
template <class T>  // TODO
std::string compare_text(const T& a, const T& b) {
    (void)a;
    (void)b;
    return "TODO";
}

// Część C, dla chętnych. C1 nie działa na GCC 10 (potrzebny GCC 11+).

// Typ ze starej biblioteki, ma tylko == i < (gotowe).
struct LegacyMoney {
    long long grosze;
    bool operator==(const LegacyMoney& o) const { return grosze == o.grosze; }
    bool operator<(const LegacyMoney& o) const { return grosze < o.grosze; }
};

// C1. Dopisz porównanie domyślne: najpierw kwota, potem numer. Z "auto"
// operator zostanie usunięty, bo kompilator nie zna typu wyniku dla
// LegacyMoney. Podaj typ jawnie: std::weak_ordering.
struct Invoice {
    LegacyMoney amount;
    int number;
    // TODO
};

// C2. Posortuj rosnąco, a NaN przenieś na koniec. Zwykłe < przy NaN psuje
// std::sort. Użyj komparatora ze std::strong_order(a, b) < 0 (nowsze
// kompilatory) albo własnej lambdy ze std::isnan.
void sort_with_nan(std::vector<double>& values) {
    (void)values;
}

// ---- Testy (nie zmieniaj) ----

struct Color {
    int r, g, b;
    bool operator==(const Color&) const = default;
};

template <class T>
constexpr bool can_clamp = requires(const T& x) { clamp_to(x, x, x); };
template <class T>
constexpr bool can_compare_text = requires(const T& x) { compare_text(x, x); };

static std::vector<Ticket> sample_tickets() {
    return {
        {101, Priority::Normal, {2024, 3, 10}},
        {102, Priority::Critical, {2024, 3, 12}},
        {103, Priority::Low, {2024, 1, 5}},
        {104, Priority::Critical, {2024, 3, 11}},
        {105, Priority::Normal, {2024, 3, 10}},
        {106, Priority::High, {2024, 2, 1}},
        {107, Priority::Normal, {2023, 12, 31}},
    };
}

template <class T = Ticket>
static void test_ticket_operators() {
    const T critical_new{1, Priority::Critical, {2024, 5, 2}};
    const T critical_old{2, Priority::Critical, {2024, 5, 1}};
    const T low_old{3, Priority::Low, {2020, 1, 1}};
    const T normal_a{4, Priority::Normal, {2024, 5, 1}};
    const T normal_b{5, Priority::Normal, {2024, 5, 1}};

    CHECK(critical_new < low_old);
    CHECK(critical_old < critical_new);
    CHECK(normal_a < normal_b);
    CHECK(low_old > normal_b);
    CHECK((critical_old <=> critical_old) == 0);

    if constexpr (has_equality<T>) {
        CHECK(normal_a == T{4, Priority::Normal, {2024, 5, 1}});
        CHECK(normal_a != normal_b);
    } else {
        fail("Ticket nie ma operatora == (recznie napisany <=> go nie daje)");
    }
}

template <class T = Ticket>
static void test_compare_text_ticket() {
    if constexpr (can_compare_text<T>) {
        const T urgent{1, Priority::Critical, {2024, 1, 1}};
        const T later{2, Priority::Low, {2023, 1, 1}};
        CHECK(compare_text(urgent, later) == "less");
        CHECK(compare_text(later, urgent) == "greater");
    } else {
        fail("compare_text nie przyjmuje Ticket "
             "(three_way_comparable wymaga tez operatora == w Ticket)");
    }
}

template <class T = Invoice>
static void test_invoice() {
    if constexpr (has_ordering<T> && has_equality<T>) {
        const T cheap{{1000}, 7};
        const T expensive{{250000}, 1};
        CHECK_EXTRA((std::is_same_v<decltype(cheap <=> expensive), std::weak_ordering>));
        CHECK_EXTRA(cheap < expensive);
        CHECK_EXTRA((T{{1000}, 1} < T{{1000}, 2}));
        CHECK_EXTRA((T{{1000}, 1} == T{{1000}, 1}));
        CHECK_EXTRA(expensive >= cheap);
    } else {
        fail_extra("Invoice nie ma operatorow porownania (C1 niezrobione)");
    }
}

int main() {
    section("CZESC A1: Ticket", [] { test_ticket_operators(); });

    section("CZESC A2: processing_order", [] {
        CHECK(processing_order(sample_tickets()) ==
              (std::vector<int>{104, 102, 106, 107, 101, 105, 103}));
        CHECK(processing_order({}).empty());
    });

    section("CZESC A3: serve", [] {
        CHECK(serve(sample_tickets(), 3) == (std::vector<int>{104, 102, 106}));
        CHECK(serve(sample_tickets(), 100) ==
              (std::vector<int>{104, 102, 106, 107, 101, 105, 103}));
        CHECK(serve(sample_tickets(), 0).empty());
        CHECK(serve({}, 5).empty());
    });

    section("CZESC B1: clamp_to", [] {
        CHECK(clamp_to(15, 0, 10) == 10);
        CHECK(clamp_to(-3, 0, 10) == 0);
        CHECK(clamp_to(7, 0, 10) == 7);
        CHECK(clamp_to(std::string("m"), std::string("b"), std::string("k")) == "k");
        const Date lo{2024, 1, 1};
        const Date hi{2024, 12, 31};
        CHECK(clamp_to(Date{2023, 6, 1}, lo, hi) == lo);
        CHECK(can_clamp<int> && can_clamp<std::string> && can_clamp<Date>);
        CHECK(!can_clamp<Color>);
    });

    section("CZESC B2: compare_text", [] {
        const double nan = std::numeric_limits<double>::quiet_NaN();
        CHECK(compare_text(1, 2) == "less");
        CHECK(compare_text(2.5, 2.5) == "equivalent");
        CHECK(compare_text(std::string("b"), std::string("a")) == "greater");
        CHECK(compare_text(1.0, nan) == "unordered");
        CHECK(compare_text(Date{2024, 1, 2}, Date{2024, 1, 1}) == "greater");
        test_compare_text_ticket();
        CHECK(can_compare_text<int> && can_compare_text<double> && can_compare_text<Date>);
        CHECK(!can_compare_text<Color>);
    });

    section("CZESC C1 (dla chetnych): Invoice", [] { test_invoice(); });

    section("CZESC C2 (dla chetnych): sort_with_nan", [] {
        const double nan = std::numeric_limits<double>::quiet_NaN();
        std::vector<double> v{3.5, nan, -1.0, 2.0, nan, 0.0, 10.0, nan};
        sort_with_nan(v);
        CHECK_EXTRA(v.size() == 8);
        CHECK_EXTRA(v[0] == -1.0 && v[1] == 0.0 && v[2] == 2.0 && v[3] == 3.5 && v[4] == 10.0);
        CHECK_EXTRA(std::isnan(v[5]) && std::isnan(v[6]) && std::isnan(v[7]));
        std::vector<double> no_nan{5.0, 1.0, 3.0};
        sort_with_nan(no_nan);
        CHECK_EXTRA(no_nan == (std::vector<double>{1.0, 3.0, 5.0}));
    });

    if (failures == 0) {
        std::cout << "\nWszystko OK.\n";
        if (extra_failures > 0) {
            std::cout << "(Czesc C dla chetnych: " << extra_failures
                      << " test(y) do poprawy, nie blokuje zaliczenia.)\n";
        }
    } else {
        std::cout << "\nSa bledy - popraw kod.\n";
    }
    return failures == 0 ? 0 : 1;
}
