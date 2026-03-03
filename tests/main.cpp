#include "scan.hpp"
#include "types.hpp"
#include <cstdint>
#include <tuple>

namespace tests {
namespace fmt_str {
using namespace stdx::details;

constexpr auto specs_four_values = "test{%u}    {%d} {%s} {%s}"_fs;
constexpr auto two_values = "value1: {}, value2: {}"_fs;
constexpr auto three_values = "value1: {}, value2: {}, value3: {}"_fs;
constexpr auto three_empty_values_in_a_row = "{} {} {}"_fs;
constexpr auto three_specs_values_in_a_row = "{%u} {%d} {%s}"_fs;

// uncomment to test error handling
// constexpr auto error_last_parenthesis_unclosed = "test{"_fs;
// constexpr auto error_unclosed_placeholder = "test{test"_fs;
// constexpr auto error_only_invalid_specifier = "test{%x}"_fs;
// constexpr auto error_valid_invalid_specifiers = "test{%x} test2{%s} test3{%d}"_fs;
// constexpr auto error_parse_error_overflow = parse_error{"qweasdzxcqweasdzxcqweasdzxcqweasdzxcqweasdzxc"};
}  // namespace fmt_str

namespace fixed_str {
using namespace stdx::details;

constexpr auto four_specs = fixed_string{"test789    -456 hello world"};

constexpr auto two_uint_values = fixed_string{"value1: 456, value2: 789"};
constexpr auto two_int_values = fixed_string{"value1: -456, value2: -789"};
constexpr auto two_int_and_uint_values = fixed_string{"value1: 456, value2: -789"};

constexpr auto three_uint_values = fixed_string{"value1: 456, value2: 789, value3: 123"};
constexpr auto three_int_values = fixed_string{"value1: -456, value2: -789, value3: -123"};
constexpr auto three_int_and_uint_values = fixed_string{"value1: -456, value2: 789, value3: -123"};

constexpr auto three_uint_values_in_a_row = fixed_string{"456 789 123"};
constexpr auto three_int_values_in_a_row = fixed_string{"-456 -789 -123"};
constexpr auto three_int_and_uint_values_in_a_row = fixed_string{"-456 789 -123"};

constexpr auto three_specs_in_a_row = fixed_string{"456 -789 my first constexpr experience"};
}  // namespace fixed_str
}  // namespace tests

int main() {
    using namespace stdx::details;
    using namespace tests;
    using sv = std::string_view;

    // format string tests
    static_assert(fmt_str::specs_four_values.number_placeholders == 4, "Incorrect number of placeholders");
    static_assert(fmt_str::specs_four_values.placeholder_positions.size() == 4, "Incorrect placeholder positions size");
    static_assert(fmt_str::specs_four_values.placeholder_positions[0].first == 4 &&
                      fmt_str::specs_four_values.placeholder_positions[0].second == 7,
                  "Incorrect placeholder positions");
    static_assert(fmt_str::specs_four_values.placeholder_positions[1].first == 12 &&
                      fmt_str::specs_four_values.placeholder_positions[1].second == 15,
                  "Incorrect placeholder positions");
    static_assert(fmt_str::specs_four_values.placeholder_positions[2].first == 17 &&
                      fmt_str::specs_four_values.placeholder_positions[2].second == 20,
                  "Incorrect placeholder positions");
    static_assert(fmt_str::specs_four_values.placeholder_positions[3].first == 22 &&
                      fmt_str::specs_four_values.placeholder_positions[3].second == 25,
                  "Incorrect placeholder positions");

    static_assert(fmt_str::three_empty_values_in_a_row.number_placeholders == 3, "Incorrect number of placeholders");
    static_assert(fmt_str::three_empty_values_in_a_row.placeholder_positions.size() == 3,
                  "Incorrect placeholder positions size");
    static_assert(fmt_str::three_empty_values_in_a_row.placeholder_positions[0].first == 0 &&
                      fmt_str::three_empty_values_in_a_row.placeholder_positions[0].second == 1,
                  "Incorrect placeholder positions");
    static_assert(fmt_str::three_empty_values_in_a_row.placeholder_positions[1].first == 3 &&
                      fmt_str::three_empty_values_in_a_row.placeholder_positions[1].second == 4,
                  "Incorrect placeholder positions");
    static_assert(fmt_str::three_empty_values_in_a_row.placeholder_positions[2].first == 6 &&
                      fmt_str::three_empty_values_in_a_row.placeholder_positions[2].second == 7,
                  "Incorrect placeholder positions");

    // scan tests
    // uncomment to test error handling

    // type count mismatch
    // constexpr auto four_specs_test = stdx::scan<fmt_str::specs_four_values, fixed_str::four_specs, int, int>();

    // unsupported type
    // constexpr auto four_specs_test = stdx::scan<fmt_str::specs_four_values, fixed_str::four_specs, uint16_t, int,
    // const char*, sv>();

    // integral overflow
    // constexpr auto four_specs_test = stdx::scan<fmt_str::specs_four_values, fixed_str::four_specs, uint8_t, int, sv,
    // sv>();

    // spec mismatch
    // constexpr auto four_specs_test = stdx::scan<fmt_str::specs_four_values, fixed_str::four_specs, int, int, sv,
    // sv>();

    constexpr auto four_specs_test =
        stdx::scan<fmt_str::specs_four_values, fixed_str::four_specs, const uint16_t&, const int, sv, sv>();
    static_assert(std::tuple_size_v<decltype(four_specs_test.values())> == 4, "Incorrect number of parsed values");
    static_assert(std::get<0>(four_specs_test.values()) == 789u, "Incorrect parsed value");
    static_assert(std::get<1>(four_specs_test.values()) == -456, "Incorrect parsed value");
    static_assert(std::get<2>(four_specs_test.values()) == "hello", "Incorrect parsed value");
    static_assert(std::get<3>(four_specs_test.values()) == "world", "Incorrect parsed value");

    // two values
    constexpr auto two_uint_test = stdx::scan<fmt_str::two_values, fixed_str::two_uint_values, uint&&, uint>();
    static_assert(std::tuple_size_v<decltype(two_uint_test.values())> == 2, "Incorrect number of parsed values");
    static_assert(std::get<0>(two_uint_test.values()) == 456u, "Incorrect parsed value");
    static_assert(std::get<1>(two_uint_test.values()) == 789u, "Incorrect parsed value");

    constexpr auto two_int_test = stdx::scan<fmt_str::two_values, fixed_str::two_int_values, int, int>();
    static_assert(std::tuple_size_v<decltype(two_int_test.values())> == 2, "Incorrect number of parsed values");
    static_assert(std::get<0>(two_int_test.values()) == -456, "Incorrect parsed value");
    static_assert(std::get<1>(two_int_test.values()) == -789, "Incorrect parsed value");

    constexpr auto two_int_and_uint_test =
        stdx::scan<fmt_str::two_values, fixed_str::two_int_and_uint_values, uint&&, int>();
    static_assert(std::tuple_size_v<decltype(two_int_and_uint_test.values())> == 2,
                  "Incorrect number of parsed values");
    static_assert(std::get<0>(two_int_and_uint_test.values()) == 456u, "Incorrect parsed value");
    static_assert(std::get<1>(two_int_and_uint_test.values()) == -789, "Incorrect parsed value");

    // three values
    constexpr auto three_uint_test = stdx::scan<fmt_str::three_values, fixed_str::three_uint_values, uint, const sv, uint>();
    static_assert(std::tuple_size_v<decltype(three_uint_test.values())> == 3, "Incorrect number of parsed values");
    static_assert(std::get<0>(three_uint_test.values()) == 456u, "Incorrect parsed value");
    static_assert(std::get<1>(three_uint_test.values()) == "789", "Incorrect parsed value");
    static_assert(std::get<2>(three_uint_test.values()) == 123u, "Incorrect parsed value");

    constexpr auto three_int_test = stdx::scan<fmt_str::three_values, fixed_str::three_int_values, sv, const int&, sv>();
    static_assert(std::tuple_size_v<decltype(three_int_test.values())> == 3, "Incorrect number of parsed values");
    static_assert(std::get<0>(three_int_test.values()) == "-456", "Incorrect parsed value");
    static_assert(std::get<1>(three_int_test.values()) == -789, "Incorrect parsed value");
    static_assert(std::get<2>(three_int_test.values()) == "-123", "Incorrect parsed value");

    constexpr auto three_int_and_uint_test =
        stdx::scan<fmt_str::three_values, fixed_str::three_int_and_uint_values, sv, uint64_t, int>();
    static_assert(std::tuple_size_v<decltype(three_int_and_uint_test.values())> == 3,
                  "Incorrect number of parsed values");
    static_assert(std::get<0>(three_int_and_uint_test.values()) == "-456", "Incorrect parsed value");
    static_assert(std::get<1>(three_int_and_uint_test.values()) == 789u, "Incorrect parsed value");
    static_assert(std::get<2>(three_int_and_uint_test.values()) == -123, "Incorrect parsed value");

    // three values in a row
    constexpr auto three_uint_in_a_row_test =
        stdx::scan<fmt_str::three_empty_values_in_a_row, fixed_str::three_uint_values_in_a_row, uint, sv, uint>();
    static_assert(std::tuple_size_v<decltype(three_uint_in_a_row_test.values())> == 3,
                  "Incorrect number of parsed values");
    static_assert(std::get<0>(three_uint_in_a_row_test.values()) == 456u, "Incorrect parsed value");
    static_assert(std::get<1>(three_uint_in_a_row_test.values()) == "789", "Incorrect parsed value");
    static_assert(std::get<2>(three_uint_in_a_row_test.values()) == 123u, "Incorrect parsed value");

    constexpr auto three_int_in_a_row_test =
        stdx::scan<fmt_str::three_empty_values_in_a_row, fixed_str::three_int_values_in_a_row, const int&, const int, sv>();
    static_assert(std::tuple_size_v<decltype(three_int_in_a_row_test.values())> == 3,
                  "Incorrect number of parsed values");
    static_assert(std::get<0>(three_int_in_a_row_test.values()) == -456, "Incorrect parsed value");
    static_assert(std::get<1>(three_int_in_a_row_test.values()) == -789, "Incorrect parsed value");
    static_assert(std::get<2>(three_int_in_a_row_test.values()) == "-123", "Incorrect parsed value");

    constexpr auto three_int_and_uint_in_a_row_test =
        stdx::scan<fmt_str::three_empty_values_in_a_row, fixed_str::three_int_and_uint_values_in_a_row, int, uint64_t&&,
                   sv>();
    static_assert(std::tuple_size_v<decltype(three_int_and_uint_in_a_row_test.values())> == 3,
                  "Incorrect number of parsed values");
    static_assert(std::get<0>(three_int_and_uint_in_a_row_test.values()) == -456, "Incorrect parsed value");
    static_assert(std::get<1>(three_int_and_uint_in_a_row_test.values()) == 789u, "Incorrect parsed value");
    static_assert(std::get<2>(three_int_and_uint_in_a_row_test.values()) == "-123", "Incorrect parsed value");

    // three specs in a row
    constexpr auto three_specs_in_a_row_test =
        stdx::scan<fmt_str::three_specs_values_in_a_row, fixed_str::three_specs_in_a_row, const uint&, int&&, const sv>();
    static_assert(std::tuple_size_v<decltype(three_specs_in_a_row_test.values())> == 3,
                  "Incorrect number of parsed values");
    static_assert(std::get<0>(three_specs_in_a_row_test.values()) == 456u, "Incorrect parsed value");
    static_assert(std::get<1>(three_specs_in_a_row_test.values()) == -789, "Incorrect parsed value");
    static_assert(std::get<2>(three_specs_in_a_row_test.values()) == "my first constexpr experience",
                  "Incorrect parsed value");
}
