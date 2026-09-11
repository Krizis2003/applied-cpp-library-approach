// Часть 1. Сильные типы
// Пример 06: Parameter Object и обозначенные инициализаторы (C++20).

#include <iostream>
#include <cassert>

namespace ui {

    struct WindowConfig {
        double x{0.0};
        double y{0.0};
        double width{800.0};
        double height{600.0};
        double opacity{1.0};
        bool visible{true};
    };

    // Внутри функции поля остаются обычными double
    void create_window(WindowConfig config) {
        // Проверка входных параметров:
        assert(config.width > 0);
        assert(config.height > 0);
        assert(config.opacity >= 0.0 && config.opacity <= 1.0);

        std::cout << "Window created at (" << config.x << ", " << config.y 
                  << ") size " << config.width << "x" << config.height 
                  << " opacity: " << config.opacity << "\n";
    }

} // namespace ui

int main() {
    using namespace ui;

    // Вызов стал наглядным и безопасным:
    create_window({
        .x = 100.0, 
        .y = 150.0, 
        .width = 1024.0, 
        .height = 768.0, 
        .opacity = 0.85
    });

    // create_window({ .height = 768.0, .width = 1024.0 }); 
    // Ошибка компиляции C++20: нарушен порядок полей при инициализации!

    return 0;
}
