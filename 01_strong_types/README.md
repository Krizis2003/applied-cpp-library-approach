# Часть 1. Сильные типы

Примеры кода к первой части цикла статей на Хабре «Техники за пределами прикладного минимума».

## Структура каталога

- `include/type_wrapper.hpp` — шаблон `TypeWrapper<T, Tag>` с `operator<=>` (C++20).
- `src/demo.cpp` — основные примеры из статьи в порядке изложения:
  1. Перегрузка функций (`discount`) и независимость от порядка аргументов.
  2. Ловушка неявного приведения при наличии старой перегрузки.
  3. Явный оператор приведения (`explicit`).
  4. Контроль операций (`remaining_distance`, `friend operator/`, `calculate_speed`).
  5. `TypeWrapper`, пользовательские литералы (`_m`, `_s`), `operator<=>` и разграничение структур (`ScreenRect` / `ClientRect`).
- `src/alternatives.cpp` — инструменты современного C++:
  1. Явная инициализация агрегатов (C++20) и `WindowConfig`.
  2. `enum class` с указанием базового типа (C++17).

## Сборка и запуск

```bash
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Для Visual Studio:

```powershell
cmake -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```
