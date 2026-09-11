#include <iostream>
#include <cassert>

// Часть 1. Сильные типы
// Пример 01: Эволюция контроля параметров функции.

// 1. Старый API (принимающий сырые double):
constexpr double speed(double distance, double time) {
    return distance / time;
}

// 2. Новый API: сильные типы
struct Meters {
    double value;
};

struct Seconds {
    double value;
};

// Теперь типы несут смысл. Порядок аргументов защищён на уровне компиляции.
[[nodiscard]] constexpr double speed(Meters d, Seconds t) {
    return d.value / t.value;
}

// 3. Обёртки с неявным приведением (опасная уступка при рефакторинге):
struct MetersImplicit {
    double value;
    constexpr operator double() const { return value; } // Неявное приведение
};

struct SecondsImplicit {
    double value;
    constexpr operator double() const { return value; } // Неявное приведение
};

[[nodiscard]] constexpr double speed(MetersImplicit d, SecondsImplicit t) {
    return d.value / t.value;
}

// 4. Явное приведение (ключевое слово explicit):
struct MetersExplicit {
    double value;
    constexpr explicit operator double() const { return value; }
};

struct SecondsExplicit {
    double value;
    constexpr explicit operator double() const { return value; }
};

// Функция из старой части системы, принимающая сырые числа:
constexpr double speed_legacy(double d, double t) {
    return d / t;
}

int main() {
    // 1. Primitive Obsession
    double distance = 100.0;
    double time = 5.0;
    
    // Ошибка: перепутали порядок аргументов (а для компилятора всё правильно)
    auto v1 = speed(time, distance); 
    std::cout << "speed(time, distance): " << v1 << "\n";

    // 2. Сильные типы
    // speed(Seconds{5.0}, Meters{100.0}); // Ошибка компиляции: типы не совпадают
    auto v2 = speed(Meters{100.0}, Seconds{5.0});
    std::cout << "speed(Meters, Seconds): " << v2 << " m/s\n";

    // 3. Ловушка неявного приведения:
    MetersImplicit mi{100.0};
    SecondsImplicit si{5.0};
    
    auto v3 = speed(mi, si); // OK: вызван speed(MetersImplicit, SecondsImplicit)
    assert(v3 == 20.0);

    // Аргументы перепутаны: оба типа неявно приводятся к double,
    // поэтому компилятор тихо вызовет старый speed(double, double).
    auto silent_bug = speed(si, mi);
    std::cout << "speed(SecondsImplicit, MetersImplicit) тихо вызвал speed(double, double): " 
              << silent_bug << "\n";
    assert(silent_bug == 0.05);

    // 4. Явное приведение:
    MetersExplicit me{100.0};
    SecondsExplicit se{5.0};

    // speed_legacy(se, me); // Ошибка компиляции: неявное приведение заблокировано!

    // Прямая инициализация вызывает explicit operator автоматически (без static_cast):
    double raw_d{me}; // OK: сработает explicit operator double()
    // double copy_d = me; // Ошибка компиляции: explicit operator запрещает copy-initialization!
    std::cout << "double raw_d{me}: " << raw_d << "\n";

    // Для передачи в старую функцию приходится распаковывать базовый тип явно:
    auto v4 = speed_legacy(double{me}, double{se});                           // Явный вызов по имени типа
    auto v5 = speed_legacy(static_cast<double>(me), static_cast<double>(se)); // static_cast
    auto v6 = speed_legacy(me.value, se.value);                               // Прямой доступ к .value

    std::cout << "speed_legacy(double{me}): " << v4 << "\n";
    std::cout << "speed_legacy(static_cast): " << v5 << "\n";
    std::cout << "speed_legacy(.value): " << v6 << "\n";

    return 0;
}
