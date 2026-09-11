// Часть 1. Сильные типы
// Пример 05: Пользовательские литералы (UDL) для сильных типов.

#include <iostream>
#include <cassert>

namespace modern_cpp {

    template <typename T, typename Tag>
    struct TypeWrapper {
        T value;
        explicit constexpr TypeWrapper(T v) : value(v) {}
    };

    struct MetersTag {};
    using Meters = TypeWrapper<double, MetersTag>;

    struct SecondsTag {};
    using Seconds = TypeWrapper<double, SecondsTag>;

    // 1. Литералы для дробных чисел (100.0_m, 5.0_s):
    constexpr Meters operator""_m(long double x) {
        return Meters{static_cast<double>(x)};
    }
    constexpr Seconds operator""_s(long double x) {
        return Seconds{static_cast<double>(x)};
    }

    // 2. Литералы для целых чисел (100_m, 5_s):
    constexpr Meters operator""_m(unsigned long long x) {
        return Meters{static_cast<double>(x)};
    }
    constexpr Seconds operator""_s(unsigned long long x) {
        return Seconds{static_cast<double>(x)};
    }

    constexpr double speed(Meters d, Seconds t) {
        return d.value / t.value;
    }

    void run() {
        // Лаконичный вызов с защитой от перепутанных аргументов:
        auto v1 = speed(100.0_m, 5.0_s); // Через long double
        auto v2 = speed(100_m, 5_s);     // Через unsigned long long

        // speed(5_s, 100_m); // Ошибка компиляции: типы не совпадают!

        std::cout << "[05] UDL speed (floating): " << v1 << " m/s\n";
        std::cout << "[05] UDL speed (integer):  " << v2 << " m/s\n";

        assert(v1 == 20.0);
        assert(v2 == 20.0);
    }

} // namespace modern_cpp

int main() {
    modern_cpp::run();
    return 0;
}
