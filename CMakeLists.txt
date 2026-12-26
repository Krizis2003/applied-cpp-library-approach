cmake_minimum_required(VERSION 3.15)
project(applied_cpp_library_approach CXX)

# Общие настройки для всех примеров цикла
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

# Подключаем части цикла по мере готовности
add_subdirectory(01_strong_types)

# add_subdirectory(02_tag_dispatching)
# add_subdirectory(03_customization_points)
# add_subdirectory(04_type_traits)
