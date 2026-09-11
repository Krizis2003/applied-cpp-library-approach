#include <iostream>
#include <cassert>

// Часть 1. Сильные типы
// Пример 02: Контроль прикладной логики.

namespace logic_and_price {

    // Контроль прикладной логики:
    struct Meters {
        double value;

        // Разрешаем только те действия, которые имеют смысл для метров:
        constexpr Meters operator+(Meters other) const { return Meters{value + other.value}; }
        constexpr Meters operator-(Meters other) const { return Meters{value - other.value}; }
    };

    struct Seconds {
        double value;
    };

    // Тип результата вычисления:
    struct Speed {
        double value;
    };

    // Деление метров на секунды порождает новый тип Speed:
    constexpr Speed operator/(Meters d, Seconds t) {
        return Speed{d.value / t.value};
    }

    // Контроль использования параметров внутри функции:
    Speed calculate_speed(Meters d, Seconds t) {
        // auto err = d + t; // Ошибка компиляции: сложение метров и секунд заблокировано!

        return d / t;        // OK: Meters / Seconds -> Speed
    }

    // Рутина ручного описания операторов для каждого нового типа:
    struct Kilograms {
        double value;
        Kilograms operator+(Kilograms o) const { return {value + o.value}; }
        bool operator==(Kilograms o) const { return value == o.value; }
        // ... и ещё 5-6 подобных операторов для каждой сущности
    };

    void run() {
        Meters m1{10.0}, m2{5.0};
        auto total = m1 + m2;
        // m1 + 5.0; // Ошибка: неявное приведение заблокировано

        std::cout << "[02] Logic protection (Meters): " << total.value << " m\n";
        assert(total.value == 15.0);

        // Проверка вычисления скорости:
        auto s = calculate_speed(Meters{100.0}, Seconds{5.0});
        std::cout << "[02] Dimensional analysis (Speed): " << s.value << " m/s\n";
        assert(s.value == 20.0);
    }

} // namespace logic_and_price

int main() {
    logic_and_price::run();
    return 0;
}
