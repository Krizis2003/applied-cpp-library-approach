#include <cstdint>

// Явная инициализация агрегатов (C++20) и Parameter Object
namespace designated_init {

struct WindowConfig {
    double width;
    double height;
    double opacity;
};

void create_window(WindowConfig) {}

void check() {
    create_window({
        .width = 800.0,
        .height = 600.0,
        .opacity = 0.9
    });
}

} // namespace designated_init

// enum class с базовым типом (C++17)
namespace enum_strong_types {

enum class Meters  : std::uint64_t {};
enum class Seconds : std::uint64_t {};

void process(Meters, Seconds) {}

void check() {
    process(Meters{100}, Seconds{5});
    // process(100, 5);                  // Ошибка: неявное приведение запрещено
    // process(Seconds{5}, Meters{100}); // Ошибка: несовпадение типов
    // auto sum = Meters{1} + Meters{2}; // Ошибка: арифметика не определена
}

} // namespace enum_strong_types

int main() {
    designated_init::check();
    enum_strong_types::check();
    return 0;
}
