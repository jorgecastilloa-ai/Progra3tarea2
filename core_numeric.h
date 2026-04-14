#pragma once

#include <concepts>
#include <iterator>
#include <type_traits>

namespace core_numeric {

template <typename C>
concept Iterable = requires(C c) {
    std::begin(c);
    std::end(c);
};

template <typename T>
concept Addable = requires(T a, T b) {
    { a + b } -> std::same_as<T>;
};

template <typename T>
concept Divisible = requires(T a, std::size_t n) {
    { a / n } -> std::same_as<T>;
};

template <typename T>
concept Comparable = requires(T a, T b) {
    { a > b } -> std::convertible_to<bool>;
};

template <Iterable C>
requires Addable<typename C::value_type>
auto sum(const C& container) {
    using T = typename C::value_type;
    T result{};
    for (const auto& val : container)
        result = result + val;
    return result;
}

template <Iterable C>
requires Addable<typename C::value_type> && Divisible<typename C::value_type>
auto mean(const C& container) {
    using T = typename C::value_type;
    auto total = sum(container);

    if constexpr (std::is_integral_v<T>) {
        return static_cast<double>(total) / container.size();
    } else {
        return total / container.size();
    }
}

template <Iterable C>
requires Addable<typename C::value_type>
auto variance(const C& container) {
    using T = typename C::value_type;

    T m = mean(container);
    T result{};

    for (const auto& val : container) {
        result = result + (val - m) * (val - m);
    }

    return result / container.size();
}

template <Iterable C>
requires Comparable<typename C::value_type>
auto max(const C& container) {
    auto it = std::begin(container);
    auto max_val = *it;

    for (const auto& val : container) {
        if (val > max_val)
            max_val = val;
    }

    return max_val;
}

template <Iterable C, typename Func>
requires Addable<typename C::value_type>
auto transform_reduce(const C& container, Func f) {
    using T = typename C::value_type;
    T result{};

    for (const auto& val : container)
        result = result + f(val);

    return result;
}

template <Addable T, typename... Args>
auto sum_variadic(T first, Args... args) {
    return (first + ... + args);
}

template <Addable T, typename... Args>
auto mean_variadic(T first, Args... args) {
    auto total = (first + ... + args);
    return total / (1 + sizeof...(args));
}

template <Addable T, typename... Args>
auto variance_variadic(T first, Args... args) {
    auto m = mean_variadic(first, args...);
    auto var = (((first - m)*(first - m)) + ... + ((args - m)*(args - m)));
    return var / (1 + sizeof...(args));
}

template <Comparable T, typename... Args>
auto max_variadic(T first, Args... args) {
    T max_val = first;
    ((max_val = (args > max_val ? args : max_val)), ...);
    return max_val;
}

}
