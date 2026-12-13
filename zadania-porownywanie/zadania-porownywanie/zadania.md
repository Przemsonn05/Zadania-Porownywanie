# Porównywanie w C++20: zadania

Każde zadanie ma katalog z plikiem `main.cpp` i `CMakeLists.txt`. Testy są gotowe, uzupełniasz miejsca z `TODO`. Program na końcu wypisuje `Wszystko OK.`, gdy wszystko działa. Jak kompilować, opisane jest w [README.md](README.md).

| Nr | Poziom | Temat | Rozdziały materiałów |
| --- | --- | --- | --- |
| 1 | najprostsze | wersje programu, `= default` | 1, 2, 3, 11 |
| 2 | najprostsze | wynik `<=>`, porównania `int` z `unsigned` | 3, 8 |
| 3 | konkretne | własny `operator<=>` | 3, 5, 7 |
| 4 | praktyczne | zawody biegowe | 5, 6, 9 |
| 5 | praktyczne | helpdesk | 5, 9 (dla chętnych też 4 i 10) |

Zaliczenie: program kompiluje się z `-Wall -Wextra` bez ostrzeżeń, wypisuje `Wszystko OK.`, testy są niezmienione, a w rozwiązaniu użyte są mechanizmy podane w treści.

Testy operatorów są napisane jako szablony z `if constexpr`. Dzięki temu program kompiluje się, zanim dopiszesz operatory, a brak operatora daje zwykły `[BLAD]`. Nie trzeba tego rozumieć, żeby zrobić zadania.

## Zadanie 1: wersje programu

Część A. W `main` jest dziesięć porównań z odpowiedzią `"???"`. Zanim uruchomisz program, wpisz swoje odpowiedzi: `true`/`false` albo `strong`/`weak`/`partial`. Potem sprawdź, gdzie się pomyliłeś i dlaczego. Typy `Score`, `Clock` i `Sample` są gotowe i mają `= default`. W `Clock` minuta jest zadeklarowana przed godziną.

Warto pamiętać, że napisy porównuje się znak po znaku według kodów (wielkie litery są przed małymi, `"10"` jest przed `"9"`), a struktura dostaje najsłabszy rodzaj porządku spośród swoich pól.

Część B:

- `Version`: dopisz jedną linijkę, która da wszystkie sześć operatorów (`auto operator<=>(const Version&) const = default;`).
- `Point`: punkty da się tylko sprawdzić pod kątem równości. Dopisz samo `==`. Test sprawdza też, że `<` nie istnieje.
- `Date`: ma już `= default`, a daty porównują się źle. Napraw to bez pisania własnego operatora. Wskazówka: w jakiej kolejności porównywane są pola?
- `Release`: wersja i nazwa kodowa, porównanie domyślne. Zadziała dopiero po zrobieniu `Version`.

## Zadanie 2: wynik `<=>` i bezpieczne porównania

Część A. `describe` zwraca `"less"`, `"equivalent"`, `"greater"` albo `"unordered"`. Wynik `<=>` porównuje się z zerem (`o < 0`, `o == 0`, `o > 0`). Dla `unordered` wszystkie trzy dają `false`. Parametr ma typ `partial_ordering`, ale można przekazać też `strong_ordering` i `weak_ordering`, bo konwertują się same.

Część B:

- `compare_ints(a, b)`: zwraca `a <=> b`.
- `to_sign(o)`: zamienia wynik na `-1`, `0` albo `1`. Użyj `std::is_lt`, `std::is_eq`, `std::is_gt`.
- `compare_abs(a, b)`: porównanie według `std::abs`. `-3` i `3` są wtedy równoważne, dlatego wynik to `weak_ordering`.

Część C. Przy porównaniu `int` z liczbą bez znaku `-1` zamienia się w ogromną liczbę. Nie używaj tu zwykłych `<`, `>`, `==` ani rzutowania.

- `longer_than(text, limit)`: czy tekst ma więcej znaków niż `limit`. Limit może być ujemny. Użyj `std::cmp_greater`.
- `fits_in_byte(value)`: czy liczba zmieści się w `unsigned char`. Użyj `std::in_range`.
- `count_less_than(values, limit)`: ile liczb jest mniejszych od `limit`. Użyj `std::cmp_less`.

## Zadanie 3: własny `operator<=>`

`Fraction` to ułamek `num/den`, mianownik jest zawsze dodatni, ułamek nie jest skracany. Porównanie domyślne nie pasuje: `1/2` i `2/4` mają różne pola, a `1/2` wyszłoby mniejsze od `1/3`.

Część A. Dopisz `std::weak_ordering operator<=>(const Fraction&) const` i `bool operator==(const Fraction&) const`. Przy dodatnich mianownikach `a/b < c/d` wtedy, gdy `a*d < c*b`. Mnóż na `long long`, bo w testach są liczby, których iloczyn nie mieści się w `int`. `==` można zapisać jako `(*this <=> o) == 0`. Domyślne `==` nie zadziała, bo porównałoby pola.

Część B. Dopisz `<=>` i `==` z argumentem `int`. Liczba `n` to ułamek `n/1`. Wystarczy wersja z ułamkiem po lewej, bo w C++20 kompilator sam spróbuje zamienić operandy, więc `2 == f` i `1 < f` też zadziałają.

Część C. `Reading` to odczyt z czujnika. Jeśli `valid == false`, odczytu nie da się z niczym porównać, tak jak `NaN`. `operator<=>` zwraca wtedy `partial_ordering::unordered`, a w pozostałych przypadkach porównuje `celsius`. `==` ma dawać `true` tylko dla dwóch poprawnych odczytów z tą samą temperaturą.

## Zadanie 4: zawody biegowe

Część A:

- `Runner`: dopisz porównanie domyślne (nazwisko, imię, rok urodzenia).
- `unique_sorted`: posortowana lista bez powtórzeń. Najprościej przez `std::set<Runner>`.
- `start_report`: dla każdego zawodnika wiersz w postaci `"Nowak Jan 1990: 2"`, ułożone jak w `Runner`. Policz starty w `std::map<Runner, int>`.

Bez `<=>` w `Runner` kod z `std::set` i `std::map` się nie skompiluje, więc zacznij od `Runner`.

Część B. `sort_ranking`: punkty malejąco, potem czas rosnąco, potem nazwisko rosnąco. Użyj `std::sort` z lambdą i `std::tie`. Żeby pole było porównane malejąco, weź je z `b` po lewej stronie, a z `a` po prawej.

Część C. Zmień `Registry` na `std::set<std::string, std::less<>>` i w `is_registered` szukaj przez `find(name)`, gdzie `name` to `std::string_view`. Z `std::less<>` nie trzeba tworzyć tymczasowego `std::string`. To jest w rozdziale 9 jako ciekawostka, w kodzie jest wszystko, co potrzebne.

Część D:

- `same_podium`: czy `vector` i `list` mają te same elementy w tej samej kolejności. Użyj `std::equal` z czterema iteratorami.
- `compare_laps`: porównanie dwóch list czasów okrążeń. Porównuj elementy po kolei przez `<=>`, a na końcu długości, tak jak `Login` w rozdziale 5. `std::vector` ma własny `<=>`, ale starsze biblioteki (np. w Xcode 15) jeszcze go nie mają.

## Zadanie 5: helpdesk

`Ticket` ma `id`, priorytet (`enum class`, który ma wbudowany `<=>`) i datę.

Część A:

- `operator<=>`: najpierw wyższy priorytet, potem starsza data, potem mniejsze `id`. Kolejne kryteria można sprawdzać przez `if (auto c = ... <=> ...; c != 0) return c;`. Dla priorytetu zamień strony, bo ma iść malejąco. Dopisz też `==` (tu może być `= default`).
- `processing_order`: `std::sort` bez komparatora, potem przepisanie `id`.
- `serve`: `std::priority_queue<Ticket, std::vector<Ticket>, std::greater<>>`, zdejmij co najwyżej `count` zgłoszeń. Zwykła kolejka daje na `top()` największy element, a tu potrzebny jest najmniejszy.

Część B (koncepty są w rozdziale 9 jako ciekawostka):

- `clamp_to`: przycina wartość do przedziału. Zamień `class T` na `std::totally_ordered T`.
- `compare_text`: opis wyniku jak w zadaniu 2, porównanie przez `std::compare_three_way{}(a, b)`. Zamień `class T` na `std::three_way_comparable T`.

Testy sprawdzają, że dla typu `Color`, który ma tylko `==`, te funkcje się nie kompilują.

Część C jest dla chętnych i nie wpływa na `Wszystko OK.`:

- C1: `Invoice` ma pole `LegacyMoney` z samymi `==` i `<`. Z `auto` domyślny `<=>` zostanie usunięty, z jawnym `std::weak_ordering` zadziała. Wymaga GCC 11 lub nowszego.
- C2: sortowanie z `NaN` na końcu. Zwykłe `<` z `NaN` psuje `std::sort`. Użyj `std::strong_order(a, b) < 0` albo własnej lambdy ze `std::isnan`.
