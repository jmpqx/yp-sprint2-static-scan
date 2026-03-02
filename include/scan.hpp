#pragma once

#include <tuple>
#include <utility>

#include "format_string.hpp"
#include "parse.hpp"
#include "types.hpp"

namespace stdx {

template <details::format_string fmt, details::fixed_string source, typename tuple, int... seq>
consteval auto scan_impl(std::integer_sequence<int, seq...>) {
    return details::scan_result<std::decay_t<std::tuple_element_t<seq, tuple>>...>{
        details::parse_input<seq, fmt, source, std::tuple_element_t<seq, tuple>>()...};
}

// Главная функция
template <details::format_string fmt, details::fixed_string source, typename... Ts,
          typename seq = std::make_integer_sequence<int, sizeof...(Ts)>>
consteval auto scan() {
    static_assert(fmt.number_placeholders == sizeof...(Ts), "Number of placeholders must match the number of types");
    return scan_impl<fmt, source, std::tuple<Ts...>>(seq{});
}

}  // namespace stdx
