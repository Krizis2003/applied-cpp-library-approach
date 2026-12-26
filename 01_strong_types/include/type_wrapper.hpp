#pragma once

#include <compare>
#include <utility>

template <typename T, typename Tag>
struct TypeWrapper {
    T value;

    explicit constexpr TypeWrapper(T v) : value(std::move(v)) {}

    auto operator<=>(const TypeWrapper&) const = default;
};
