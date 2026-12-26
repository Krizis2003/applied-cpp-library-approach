#include "type_wrapper.hpp"

// Перегрузка функций и независимость от порядка аргументов
namespace overloading {

struct Price   { double value; };
struct Percent { double value; };
struct Rubles  { double value; };

constexpr Price discount(Price p, Percent pct) {
    return Price{p.value * (1.0 - pct.value / 100.0)};
}

constexpr Price discount(Price p, Rubles off) {
    return Price{p.value - off.value};
}

constexpr Price discount(Rubles off, Price p) {
    return discount(p, off);
}

static_assert(discount(Price{1000.0}, Percent{10.0}).value == 900.0);
static_assert(discount(Price{1000.0}, Rubles{150.0}).value == 850.0);
static_assert(discount(Rubles{150.0}, Price{1000.0}).value == 850.0);

} // namespace overloading

// Ловушка неявного приведения при наличии старой перегрузки
namespace implicit_trap {

struct Meters {
    double value;
    constexpr operator double() const { return value; }
};

struct Seconds {
    double value;
    constexpr operator double() const { return value; }
};

constexpr double speed(double d, double t) { return d / t; }
constexpr double speed(Meters d, Seconds t) { return d.value / t.value; }

static_assert(speed(Meters{100.0}, Seconds{5.0}) == 20.0);
// Аргументы перепутаны — вызовется старая перегрузка для double:
static_assert(speed(Seconds{5.0}, Meters{100.0}) == 0.05);

} // namespace implicit_trap

// Явный оператор приведения (explicit)
namespace explicit_cast {

struct Meters {
    double value;
    constexpr explicit operator double() const { return value; }
};

struct Seconds {
    double value;
    constexpr explicit operator double() const { return value; }
};

constexpr double speed_legacy(double d, double t) { return d / t; }

void check() {
    Meters m{100.0};
    Seconds s{5.0};

    // speed_legacy(s, m); // Ошибка: неявное приведение запрещено
    // double bad = m;     // Ошибка: copy-initialization запрещена

    double raw_d{m}; // direct-initialization учитывает explicit
    (void)raw_d;

    (void)speed_legacy(double{m}, double{s});
    (void)speed_legacy(static_cast<double>(m), static_cast<double>(s));
    (void)speed_legacy(m.value, s.value);
}

} // namespace explicit_cast

// Контроль операций и friend operator/
namespace operations {

struct Speed { double value; };

class Seconds;

class Meters {
    double value;
public:
    explicit constexpr Meters(double v) : value(v) {}

    constexpr Meters operator+(Meters other) const {
        return Meters{value + other.value};
    }
    constexpr Meters operator-(Meters other) const {
        return Meters{value - other.value};
    }

    friend constexpr Speed operator/(Meters d, Seconds t);
};

class Seconds {
    double value;
public:
    explicit constexpr Seconds(double v) : value(v) {}

    friend constexpr Speed operator/(Meters d, Seconds t);
};

constexpr Speed operator/(Meters d, Seconds t) {
    return Speed{d.value / t.value};
}

constexpr Meters remaining_distance(Meters total, Meters passed) {
    // auto err = total + 10.0;    // Ошибка: смешивание с double
    // auto err2 = total * passed; // Ошибка: умножение не определено
    return total - passed;
}

constexpr Speed calculate_speed(Meters d, Seconds t) {
    // auto err = d + t;           // Ошибка: сложение не определено
    // auto err2 = d.value;        // Ошибка: поле value приватное
    return d / t;
}

static_assert(calculate_speed(remaining_distance(Meters{120.0}, Meters{20.0}),
                              Seconds{5.0}).value == 20.0);

} // namespace operations

// TypeWrapper, UDL, operator<=> и разграничение структур
namespace type_wrapper {

struct MetersTag {};
struct SecondsTag {};

using Meters  = TypeWrapper<double, MetersTag>;
using Seconds = TypeWrapper<double, SecondsTag>;

constexpr double speed(Meters d, Seconds t) {
    return d.value / t.value;
}

constexpr Meters operator""_m(unsigned long long x) {
    return Meters{static_cast<double>(x)};
}
constexpr Meters operator""_m(long double x) {
    return Meters{static_cast<double>(x)};
}
constexpr Seconds operator""_s(unsigned long long x) {
    return Seconds{static_cast<double>(x)};
}
constexpr Seconds operator""_s(long double x) {
    return Seconds{static_cast<double>(x)};
}

static_assert(speed(Meters{100.0}, Seconds{5.0}) == 20.0);
static_assert(speed(100_m, 5_s) == 20.0);
// speed(5_s, 100_m);  // Ошибка компиляции
// speed(100.0, 5.0);  // Ошибка компиляции

static_assert(100_m < 200_m);
static_assert(100_m != 200_m);
static_assert(100_m == 100.0_m);

struct Rect { int x; int y; int width; int height; };

struct ScreenCoordsTag {};
struct ClientCoordsTag {};

using ScreenRect = TypeWrapper<Rect, ScreenCoordsTag>;
using ClientRect = TypeWrapper<Rect, ClientCoordsTag>;

void show_context_menu(ScreenRect) {}

void check() {
    ScreenRect screen{Rect{100, 200, 400, 300}};
    ClientRect client{Rect{10, 20, 400, 300}};
    show_context_menu(screen);
    // show_context_menu(client); // Ошибка компиляции
    (void)client;
}

} // namespace type_wrapper

int main() {
    explicit_cast::check();
    type_wrapper::check();
    return 0;
}
