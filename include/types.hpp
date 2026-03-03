#pragma once

// #include <cstddef>

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <string>

namespace stdx::details {

// Шаблонный класс, хранящий C-style строку фиксированной длины

template <std::size_t N>
struct fixed_string {
    char data[N]{};

    constexpr fixed_string(const char (&str)[N]) { std::copy_n(str, N, data); }

    template <std::size_t M>
    constexpr fixed_string(const char (&str)[M])
        requires(M <= N)
    {
        std::copy_n(str, M, data);
    }

    template <std::input_iterator InputIt, std::sentinel_for<InputIt> Sentinel>
    constexpr fixed_string(InputIt iter1, Sentinel iter2) {
        std::copy_n(iter1, std::distance(iter1, iter2), data);
    }

    constexpr auto size() const { return N; }
};

// Шаблонный класс, хранящий fixed_string достаточной длины для хранения ошибки парсинга

struct parse_error : fixed_string<44> {
    constexpr auto data() const { return fixed_string<44>::data; }
};

// Шаблонный класс для хранения результатов парсинга

template <typename... Ts>
struct scan_result {
    template <typename... ResultsT>
    constexpr scan_result(ResultsT &&...values) : _values(std::forward<ResultsT>(values)...) {}

    constexpr auto values() const { return _values; }

private:
    std::tuple<Ts...> _values;
};

}  // namespace stdx::details
