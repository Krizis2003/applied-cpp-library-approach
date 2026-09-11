#include <iostream>
#include <functional>
#include <compare>

// Часть 1. Сильные типы
// Пример 03: Шаблон TypeWrapper и типы-теги.

template <typename T, typename Tag>
struct TypeWrapper {
    T value;

    explicit constexpr TypeWrapper(T v) : value(v) {}
    
    // Явное приведение обратно к базовому типу
    explicit constexpr operator T() const { return value; }

    // C++20: генерирует все 6 операторов сравнения
    auto operator<=>(const TypeWrapper&) const = default;
};

// Пустые теги служат маркерами типов:
struct MetersTag {};
using Meters = TypeWrapper<double, MetersTag>;

struct SecondsTag {};
using Seconds = TypeWrapper<double, SecondsTag>;

// Сильный тип над структурой (системы координат, как в статье):
struct Rect { int x, y, width, height; };
struct ScreenCoordsTag {};
using ScreenRect = TypeWrapper<Rect, ScreenCoordsTag>;
struct ClientCoordsTag {};
using ClientRect = TypeWrapper<Rect, ClientCoordsTag>;

// Подключение к STL через специализацию std::hash:
namespace std {
    template <typename T, typename Tag>
    struct hash<TypeWrapper<T, Tag>> {
        std::size_t operator()(const TypeWrapper<T, Tag>& w) const {
            return std::hash<T>{}(w.value);
        }
    };
}

int main() {
    Meters m{100.0};
    Seconds s{5.0};

    // if (m == s) {} // Ошибка компиляции: у Meters и Seconds разные теги!

    // Безопасность есть, но удобства мало: нужен каст или .value
    double raw_m = static_cast<double>(m);
    
    std::cout << "Meters: " << raw_m << "\n";
    std::cout << "Hash of Meters: " << std::hash<Meters>{}(m) << "\n";

    // Проверка операторов сравнения (operator<=>):
    Meters m2{200.0};
    if (m < m2) {
        std::cout << "Spaceship operator works: " << static_cast<double>(m) 
                  << " is less than " << static_cast<double>(m2) << "\n";
    }

    return 0;
}
