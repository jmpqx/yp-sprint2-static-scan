#pragma once

#include <charconv>
#include <concepts>
#include <cstdint>
#include <optional>
#include <string_view>
#include <system_error>
#include <type_traits>

#include "format_string.hpp"
#include "types.hpp"

namespace stdx::details {

// Шаблонная функция, возвращающая пару позиций в строке с исходными данными, соотвествующих I-ому плейсхолдеру
template <int I, format_string fmt, fixed_string source>
consteval auto get_current_source_for_parsing() {
    static_assert(I >= 0 && I < fmt.number_placeholders, "Invalid placeholder index");

    constexpr auto to_sv = [](const auto &fs) { return std::string_view(fs.data, fs.size() - 1); };

    constexpr auto fmt_sv = to_sv(fmt.fmt);
    constexpr auto src_sv = to_sv(source);
    constexpr auto &positions = fmt.placeholder_positions;

    // Получаем границы текущего плейсхолдера в формате
    constexpr auto pos_i = positions[I];
    constexpr size_t fmt_start = pos_i.first, fmt_end = pos_i.second;

    // Находим начало в исходной строке
    constexpr auto src_start = [&] {
        if constexpr (I == 0) {
            return fmt_start;
        } else {
            // Находим конец предыдущего плейсхолдера в исходной строке
            constexpr auto prev_bounds = get_current_source_for_parsing<I - 1, fmt, source>();
            const auto prev_end = prev_bounds.second;

            // Получаем разделитель между текущим и предыдущим плейсхолдерами
            constexpr auto prev_fmt_end = positions[I - 1].second;
            constexpr auto sep = fmt_sv.substr(prev_fmt_end + 1, fmt_start - (prev_fmt_end + 1));

            // Ищем разделитель после предыдущего значения
            auto pos = src_sv.find(sep, prev_end);
            return pos != std::string_view::npos ? pos + sep.size() : src_sv.size();
        }
    }();

    // Находим конец в исходной строке
    constexpr auto src_end = [&] {
        // Получаем разделитель после текущего плейсхолдера
        if constexpr (fmt_end == (fmt_sv.size() - 1)) {
            return src_sv.size();
        }
        constexpr auto sep =
            fmt_sv.substr(fmt_end + 1, (I < fmt.number_placeholders - 1) ? positions[I + 1].first - (fmt_end + 1)
                                                                         : fmt_sv.size() - (fmt_end + 1));
        // Ищем разделитель после текущего значения
        constexpr auto pos = src_sv.find(sep, src_start);
        return pos != std::string_view::npos ? pos : src_sv.size();
    }();
    return std::pair{src_start, src_end};
}

enum class fmt_specifier : uint8_t { integral = 0u, unsigned_integral, floating_point, string };

template <int I, format_string fmt>
consteval auto get_format_specifier() {
    static_assert(I >= 0 && I < fmt.number_placeholders, "Invalid placeholder index");
    constexpr auto &pos = fmt.placeholder_positions[I];

    if constexpr (pos.second - pos.first < 2) {
        return fmt_specifier{};
    } else {
        constexpr auto specifier = fmt.fmt.data[pos.first + 2];

        if constexpr (specifier == 'd') {
            return fmt_specifier::integral;
        } else if constexpr (specifier == 'u') {
            return fmt_specifier::unsigned_integral;
        } else if constexpr (specifier == 'f') {
            return fmt_specifier::floating_point;
        } else if constexpr (specifier == 's') {
            return fmt_specifier::string;
        } else {
            static_assert(false, "Invalid format specifier");
        }
    }
}

// clang-format off
template <typename T>
concept fmt_unsigned_integral_type =
    std::is_same_v<std::decay_t<T>, uint8_t> ||
    std::is_same_v<std::decay_t<T>, uint16_t> ||
    std::is_same_v<std::decay_t<T>, uint32_t> ||
    std::is_same_v<std::decay_t<T>, uint64_t> ||
    std::is_same_v<std::decay_t<T>, unsigned int> ||
    std::is_same_v<std::decay_t<T>, unsigned long> ||
    std::is_same_v<std::decay_t<T>, unsigned long long>;

template <typename T>
concept fmt_integral_type =
    std::is_same_v<std::decay_t<T>, int8_t> ||
    std::is_same_v<std::decay_t<T>, int16_t> ||
    std::is_same_v<std::decay_t<T>, int32_t> ||
    std::is_same_v<std::decay_t<T>, int64_t> ||
    std::is_same_v<std::decay_t<T>, int> ||
    std::is_same_v<std::decay_t<T>, long> ||
    std::is_same_v<std::decay_t<T>, long long>;

template <typename T>
concept fmt_floating_point_type =
    std::is_same_v<std::decay_t<T>, float> ||
    std::is_same_v<std::decay_t<T>, double> ||
    std::is_same_v<std::decay_t<T>, long double>;

template <typename T>
concept fmt_string_type = std::is_same_v<std::decay_t<T>, std::string_view>;
// clang-format on

template <fixed_string input, typename T, fmt_specifier fmt_spec>
consteval auto parse_value() -> std::expected<T, parse_error> {
    static_assert(false, "Unsupported type for parsing");
}

template <fixed_string input, fmt_integral_type T, fmt_specifier fmt_spec>
consteval auto parse_value() -> std::expected<T, parse_error> {
    if constexpr (fmt_spec != fmt_specifier{} && fmt_spec != fmt_specifier::integral) {
        return std::unexpected(parse_error{"Format specifier %d doesn't match the type"});
    }

    constexpr auto value = [] -> std::expected<T, parse_error> {
        T val{};

        if (std::from_chars(input.data, input.data + input.size(), val).ec != std::errc{}) {
            return std::unexpected(parse_error{"Failed to parse integral value"});
        }

        return val;
    }();

    return value;
}

template <fixed_string input, fmt_unsigned_integral_type T, fmt_specifier fmt_spec>
consteval auto parse_value() -> std::expected<T, parse_error> {
    if constexpr (fmt_spec != fmt_specifier{} && fmt_spec != fmt_specifier::unsigned_integral) {
        return std::unexpected(parse_error{"Format specifier %u doesn't match the type"});
    }

    constexpr auto value = [] -> std::expected<T, parse_error> {
        T val{};

        if (std::from_chars(input.data, input.data + input.size(), val).ec != std::errc{}) {
            return std::unexpected(parse_error{"Failed to parse unsigned integral value"});
        }

        return val;
    }();

    return value;
}

template <fixed_string input, fmt_floating_point_type T, fmt_specifier fmt_spec>
consteval auto parse_value() -> std::expected<T, parse_error> {
    static_assert(false, "Floating point parsing is not implemented");
}

template <fixed_string input, fmt_string_type T, fmt_specifier fmt_spec>
consteval auto parse_value() -> std::expected<T, parse_error> {
    if constexpr (fmt_spec != fmt_specifier{} && fmt_spec != fmt_specifier::string) {
        return std::unexpected(parse_error{"Format specifier %s doesn't match the type"});
    }

    return T{input.data, input.size() - 1};
}

// Шаблонная функция, выполняющая преобразования исходных данных в конкретный тип на основе I-го плейсхолдера
template <int I, format_string fmt, fixed_string source, typename T>
consteval auto parse_input() {
    constexpr auto positions = get_current_source_for_parsing<I, fmt, source>();
    constexpr auto pos_start = source.data + positions.first;
    constexpr auto pos_end = source.data + positions.second;
    constexpr auto distance = std::distance(pos_start, pos_end) + 1;
    constexpr auto input_value = fixed_string<distance>{pos_start, pos_end};

    constexpr auto fmt_spec = get_format_specifier<I, fmt>();

    constexpr auto result = parse_value<input_value, std::decay_t<T>, fmt_spec>();
    if constexpr (!result.has_value()) {
        constexpr auto err = result.error();
        static_assert(false, err);
    }

    return result.value();
}

}  // namespace stdx::details
