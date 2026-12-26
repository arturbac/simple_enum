# `enum_view`

## Overview

`enum_view` is a class template that provides a range view over an enumeration, facilitating iteration over its values. It conforms to `std::ranges::view_interface`, ensuring compatibility with the Standard Library's ranges.

## Requirements

- `enumeration`: The enum type over which the view is created must satisfy `bounded_enum`, see [bounds](enum_bounds.md).

## Constructors

- **Default Constructor**: Initializes the view to cover the entire range of the enumeration.
  
- **Range Constructor**: Initializes the view with custom first and last enumeration values provided. The view has only
  the values inside of the [bounds](enum_bounds.md); it is empty when there are none or when last is before first.

## The Last Value

The view includes its last value inside of the bounds, also when it is the largest value of the underlying type
(`enum class e : bool`, bounds 0 to 255 of `uint8_t`) and when the enumeration has no given underlying type. The iterator of
such an enumeration ([`last_without_successor`](concepts.md)) holds the state "past the end" next to the value and is
larger by it; the iterator of every other enumeration holds only the value.

The arithmetic of the iterator and `size()` need a number of values that fits in `std::ptrdiff_t`.

## Example Usage

```cpp
constexpr auto view_over_lorem_ipsum = enum_view<lorem_ipsum>{} | std::views::transform(enum_name);
std::cout << "simple_enum " SIMPLE_ENUM_NAME_VERSION "\n";
for(auto data: view_over_lorem_ipsum)
    std::cout << " " << data << '\n';
```

This example demonstrates creating an `enum_view` over the `lorem_ipsum` enumeration, transforming it with `enum_name` for string representation, and iterating over the values to print them.

## Deduction Guides

- `enum_view(enumeration) -> enum_view<enumeration>;`
- `enum_view(enumeration, enumeration) -> enum_view<enumeration>;`

These guides assist in the automatic deduction of the `enum_view` template arguments, simplifying its usage.

## Notes

- `enum_view` leverages compile-time metadata to enable efficient iteration over enum ranges.
- It integrates seamlessly with C++20 ranges, offering a modern approach to enum iteration.

