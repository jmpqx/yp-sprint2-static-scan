#pragma once

#include <array>
#include <expected>
#include <stdexcept>

#include "types.hpp"

namespace stdx::details {

template <fixed_string str>
struct format_string;

// Функция для получения количества плейсхолдеров и проверки корректности формирующей строки
template <fixed_string str>
consteval std::expected<size_t, parse_error> get_number_placeholders_impl() {
    constexpr size_t N = str.size();
    if (!N)
        return 0;
    size_t placeholder_count = 0;
    size_t pos = 0;
    const size_t size = N - 1;  // -1 для игнорирования нуль-терминатора

    while (pos < size) {
        // Пропускаем все символы до '{'
        if (str.data[pos] != '{') {
            ++pos;
            continue;
        }

        // Проверяем незакрытый плейсхолдер
        if (pos + 1 >= size) {
            return std::unexpected(parse_error{"Unclosed last placeholder"});
        }

        // Начало плейсхолдера
        ++placeholder_count;
        ++pos;

        // Проверка спецификатора формата
        if (str.data[pos] == '%') {
            ++pos;
            if (pos >= size) {
                return std::unexpected(parse_error{"Unclosed last placeholder"});
            }

            // Проверяем допустимые спецификаторы
            const char spec = str.data[pos];
            constexpr char valid_specs[] = {'d', 'u', 'f', 's'};
            bool valid = false;

            for (const char s : valid_specs) {
                if (spec == s) {
                    valid = true;
                    break;
                }
            }

            if (!valid) {
                return std::unexpected(parse_error{"Invalid specifier."});
            }
            ++pos;
        }

        // Проверяем закрывающую скобку
        if (pos >= size || str.data[pos] != '}') {
            return std::unexpected(parse_error{"\'}\' hasn't been found in appropriate place"});
        }
        ++pos;
    }

    return placeholder_count;
}

// Функция для получения позиций плейсхолдеров
template <fixed_string str>
consteval format_string<str>::placeholder_positions_t get_placeholder_positions_impl() {
    using return_type = format_string<str>::placeholder_positions_t;
    constexpr auto number_placeholders = format_string<str>::number_placeholders;

    if constexpr (number_placeholders == 0u)
        return return_type{};
    return_type positions{};
    auto current_position = positions.begin();

    size_t pos = 0;
    const size_t size = str.size() - 1;  // -1 для игнорирования нуль-терминатора

    while (pos < size) {
        // Пропускаем все символы до '{'
        if (str.data[pos] != '{') {
            ++pos;
            continue;
        }

        std::pair<size_t, size_t> position{pos, 0};

        while (str.data[++pos] != '}') {
            continue;
        }

        position.second = pos;
        *current_position++ = std::move(position);

        ++pos;
    }

    return positions;
}

// Шаблонный класс для хранения форматирующей строчки и ее особенностей
template <fixed_string str>
struct format_string {
    static constexpr auto number_placeholders = [] {
        constexpr auto result = get_number_placeholders_impl<str>();
        if constexpr (!result.has_value()) {
            constexpr auto err = result.error();
            static_assert(false, err);
        }

        return result.value();
    }();
    using placeholder_positions_t = std::array<std::pair<size_t, size_t>, number_placeholders>;
    static constexpr auto placeholder_positions = get_placeholder_positions_impl<str>();

    consteval static std::expected<size_t, parse_error> get_number_placeholders();
    consteval static placeholder_positions_t get_placeholder_positions();
    static constexpr fixed_string fmt = str;
};

// Пользовательский литерал

template <fixed_string str>
consteval auto operator""_fs() {
    return format_string<str>{};
}

template <fixed_string str>
consteval std::expected<size_t, parse_error> format_string<str>::get_number_placeholders() {
    return get_number_placeholders_impl<str>();
}

template <fixed_string str>
consteval typename format_string<str>::placeholder_positions_t format_string<str>::get_placeholder_positions() {
    return get_placeholder_positions_impl<str>();
}

}  // namespace stdx::details
