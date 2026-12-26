// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#ifndef SIMPLE_ENUM_CXX_MODULE
#include <simple_enum/enum_bitfield.h>
#endif
#include "simple_enum_tests.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <memory>
#include <new>
#include <vector>

using simple_enum::detail::enum_mask_v;
using simple_enum::enum_bitfield_t;
using simple_enum::enum_size_v;

// clang-format off
// used only in range-for test
enum struct range_for_e { v0, v1, v2, first = v0, last = v2 };

// Enum that should use uint8_t
enum struct color_t { red, green, blue, yellow, first = red, last = yellow };

// Enum that should also use uint16_t 16 - 4 + 1
enum struct permission_t { read = 4, write = 8, execute = 16, first = read, last = execute };

// Enum that should use uint16_t (9 values)
enum struct medium_enum_t { v0 = 5, v1, /*v2,*/ v3 =8, v4, v5, v6, v7, v8, first = v0, last = v8 };

// Enum that should use uint64_t (40 values)
enum struct large_enum_t {
    v0, v1, v2, v3, v4, v5, v6, v7, v8, v9,
    v10, v11, v12, /*v13,*/ v14=14, v15, v16, v17, v18, v19,
    v20, v21, v22, v23, v24, v25, v26, v27, v28, v29,
    v30, v31, v32, /*v33,*/ v34 = 34, v35, v36, v37, v38, v39,
    first = v0, last = v39
};

// before_first and far are enumerators outside of the bounds, they have no bit
enum struct with_outside_e : uint8_t { before_first, v0, v1, v2, far = 8 };
consteval auto adl_enum_bounds(with_outside_e) { return simple_enum::adl_info{with_outside_e::v0, with_outside_e::v2}; }

static_assert( enum_mask_v<with_outside_e> == 0b111);
static_assert( enum_mask_v<color_t> == 0b1111);
static_assert( enum_mask_v<permission_t> == 0b1000000010001);
static_assert( enum_mask_v<large_enum_t> == 0b11111101'11111111'11111111'11011111'11111111
);
// clang-format on

int main()
  {
  auto obj{enum_mask_v<permission_t>};
  std::cout << "-->[" << std::format("{:b}", obj) << std::endl;

  "enum_bitfield"_test = []
  {
    "bitfield_logic"_test = []
    {
      enum_bitfield_t<color_t> colors;
      expect(colors.empty());
      colors[color_t::green] = true;
      expect(not colors.empty());
      expect(colors[color_t::green]);
      expect(not colors[color_t::red]);
      expect(not colors[color_t::yellow]);

      colors[color_t::yellow] = true;

      expect(colors[color_t::green]);
      expect(colors[color_t::yellow]);
      expect(not colors[color_t::red]);

      colors[color_t::green] = false;
      expect(not colors[color_t::green]);
      expect(not colors.empty());

      enum_bitfield_t<color_t> const copy{colors};
      // copy[color_t::green] = true; parent should be const
      auto proxy{copy[color_t::green]};
      static_assert(std::is_reference_v<decltype(proxy.parent_)>);
      static_assert(std::is_const_v<std::remove_reference_t<decltype(proxy.parent_)>>);

      expect(not copy[color_t::green]);
      expect(copy[color_t::yellow]);
      expect(not copy[color_t::red]);

      colors[color_t::yellow] = false;
      colors[color_t::red] = true;
      expect(not colors[color_t::green]);
      expect(not colors[color_t::yellow]);
      expect(not colors.at(color_t::yellow));
      colors.at(color_t::yellow) = true;
      expect(colors.at(color_t::yellow) == true);
      expect(colors[color_t::red]);
    };

    "storage_size"_test = []
    {
      // Test case 1: 4 values -> should use uint8_t
      expect(enum_size_v<color_t> == 4);
      using color_bitfield_t = enum_bitfield_t<color_t>;
      static_assert(std::is_same_v<color_bitfield_t::storage_t, uint8_t>);
      expect(sizeof(color_bitfield_t) == sizeof(uint8_t));

      expect(enum_size_v<permission_t> == 13);
      using permission_bitfield_t = enum_bitfield_t<permission_t>;
      static_assert(std::is_same_v<permission_bitfield_t::storage_t, uint16_t>);
      expect(sizeof(permission_bitfield_t) == sizeof(uint16_t));

      // Test case 2: 9 values -> should use uint16_t
      expect(enum_size_v<medium_enum_t> == 9);
      using medium_bitfield_t = enum_bitfield_t<medium_enum_t>;
      static_assert(std::is_same_v<medium_bitfield_t::storage_t, uint16_t>);
      expect(sizeof(medium_bitfield_t) == sizeof(uint16_t));

      // Test case 3: 40 values -> should use uint64_t
      expect(enum_size_v<large_enum_t> == 40);
      using large_bitfield_t = enum_bitfield_t<large_enum_t>;
      static_assert(std::is_same_v<large_bitfield_t::storage_t, uint64_t>);
      expect(sizeof(large_bitfield_t) == sizeof(uint64_t));
    };

    "storage_construct_masks_holes"_test = []
    {
      using enum medium_enum_t;
      using medium_bitfield_t = enum_bitfield_t<medium_enum_t>;
      // index 2 is a hole, indexes above 8 are past last
      medium_bitfield_t const all{uint16_t(0xffffu)};
      expect(all == medium_bitfield_t::full_mask());
      expect(std::ranges::distance(all.begin(), all.end()) == 8);
      medium_bitfield_t const hole_only{uint16_t(1u << 2u)};
      expect(hole_only.empty());
      expect(hole_only == medium_bitfield_t{});
      expect(hole_only.begin() == hole_only.end());
    };

    "write_outside_of_the_bounds"_test = []
    {
      using enum with_outside_e;
      for(with_outside_e const outside: {before_first, far})
        {
        enum_bitfield_t<with_outside_e> bits{v1};
        bits[outside] = true;
        expect(bits == enum_bitfield_t{v1}) << "setting a value without a bit changed the bits to" << int(bits.bits_);
        bits.at(outside) = false;
        expect(bits == enum_bitfield_t{v1}) << "clearing a value without a bit changed the bits to" << int(bits.bits_);
        bits.set_values(outside, v2);
        expect(bits == enum_bitfield_t{v1, v2}) << "expected the bits of v1 and v2, got" << int(bits.bits_);
        expect(enum_bitfield_t{outside}.empty()) << "a bitfield of a value without a bit is not empty";
        }
    };

    "write_to_a_hole"_test = []
    {
      using enum medium_enum_t;
      // 7 is inside of the bounds and has no enumerator
      constexpr auto hole{static_cast<medium_enum_t>(7)};
      enum_bitfield_t<medium_enum_t> bits{v1};
      bits[hole] = true;
      expect(bits == enum_bitfield_t{v1}) << "setting a hole changed the bits to" << int(bits.bits_);
      expect(not(bits != enum_bitfield_t{v1})) << "a hole makes equal bitfields different";
      expect(not bits[hole] and not bits.at(hole)) << "a hole is set";
      expect(std::ranges::distance(bits.begin(), bits.end()) == 1) << "the iterator returns a hole";
      bits.at(hole) = false;
      expect(bits == enum_bitfield_t{v1}) << "clearing a hole changed the bits to" << int(bits.bits_);
      bits.set_values(hole, v3);
      expect(bits == enum_bitfield_t{v1, v3}) << "expected the bits of v1 and v3, got" << int(bits.bits_);
      expect(enum_bitfield_t{hole}.empty()) << "a bitfield of a hole is not empty";
      expect(enum_bitfield_t{v0, v1, hole, v3, v4, v5, v6, v7, v8} == enum_bitfield_t<medium_enum_t>::full_mask())
        << "all values with a hole differ from the full mask";
    };

    "unused_bits_are_zero"_test = []
    {
      using enum medium_enum_t;
      using bitfield_t = enum_bitfield_t<medium_enum_t>;
      constexpr auto mask{bitfield_t::bits_mask};
      constexpr auto hole{static_cast<medium_enum_t>(7)};
      bitfield_t const garbage{uint16_t(0xffffu)};
      bitfield_t const with_hole{v0, hole};
      expect((garbage.bits_ & ~mask) == 0) << "construction from a number";
      expect((bitfield_t{simple_enum::enum_bitfield_full_e{}}.bits_ & ~mask) == 0) << "construction with all values";
      expect(((~bitfield_t{}).bits_ & ~mask) == 0 and ~bitfield_t{} == garbage) << "operator ~";
      expect(((garbage | with_hole).bits_ & ~mask) == 0) << "operator |";
      expect(((garbage & with_hole).bits_ & ~mask) == 0) << "operator &";
      expect(((garbage ^ with_hole).bits_ & ~mask) == 0) << "operator ^";

      // the default initialization in memory with garbage
      alignas(bitfield_t) std::array<std::byte, sizeof(bitfield_t)> memory{};
      std::ranges::fill(memory, std::byte{0xff});
      auto * const made{::new(static_cast<void *>(memory.data())) bitfield_t};
      expect(*made == bitfield_t{} and not(*made != bitfield_t{})) << "garbage in a new bitfield" << int(made->bits_);
      std::destroy_at(made);
    };

    "read_outside_of_the_bounds"_test = []
    {
      using enum with_outside_e;
      auto const all{enum_bitfield_t<with_outside_e>::full_mask()};
      for(with_outside_e const outside: {before_first, far})
        {
        expect(not all[outside]) << "a value without a bit is set in the full mask:" << static_cast<int>(outside);
        expect(not all.at(outside)) << "a value without a bit is set in the full mask:" << static_cast<int>(outside);
        }
      expect(all[v0] and all[v1] and all[v2]) << "the full mask lacks a value inside of the bounds";
    };

    "iterator_arrow"_test = []
    {
      using enum medium_enum_t;
      enum_bitfield_t a{v3, v8};
      auto it{a.begin()};
      expect(*it.operator->() == v3);
      ++it;
      expect(*it.operator->() == v8);
    };

    "large_bitfield_logic"_test = []
    {
      enum_bitfield_t<large_enum_t> large_bf;

      // Test a bit at a high index (> 32)
      large_bf[large_enum_t::v35] = true;
      large_bf[large_enum_t::v39] = true;

      expect(large_bf[large_enum_t::v35]);
      expect(large_bf[large_enum_t::v39]);
      expect(not large_bf[large_enum_t::v0]);
      expect(not large_bf[large_enum_t::v38]);

      // Read via proxy
      bool const has_v35 = large_bf[large_enum_t::v35];
      expect(has_v35);

      // Clear bit and re-verify
      large_bf[large_enum_t::v35] = false;
      expect(not large_bf[large_enum_t::v35]);
    };

    "bitfield_multi_construct"_test = []
    {
      {
      enum_bitfield_t colors{color_t::red};
      expect(not colors[color_t::green]);
      expect(not colors[color_t::yellow]);
      expect(colors[color_t::red]);
      }
      {
      enum_bitfield_t colors{color_t::red, color_t::green};
      expect(colors[color_t::green]);
      expect(not colors[color_t::yellow]);
      expect(colors[color_t::red]);
      }
      {
      using enum large_enum_t;
      enum_bitfield_t large_bf{v35, v31, v12, v17, v1};
      expect(not large_bf[v34]);
      expect(large_bf[v35]);
      expect(not large_bf[v36]);

      expect(not large_bf[v30]);
      expect(large_bf[v31]);
      expect(not large_bf[v32]);

      expect(not large_bf[v16]);
      expect(large_bf[v17]);
      expect(not large_bf[v18]);

      expect(large_bf[v1]);
      expect(not large_bf[v2]);

      enum_bitfield_t neg{~large_bf};
      enum_bitfield_t exp_neg{v0,  v2,  v3,  v4,  v5,  v6,  v7,  v8,  v9,  v10, v11, v14, v15, v16, v18, v19, v20,
                              v21, v22, v23, v24, v25, v26, v27, v28, v29, v30, v32, v34, v36, v37, v38, v39};
      expect(neg == exp_neg);
      enum_bitfield_t neg2{~neg};
      expect(large_bf == neg2);
      }
    };

    "operator=="_test = []
    {
      {
      using enum color_t;
      expect(enum_bitfield_t{red} != enum_bitfield_t{green});
      expect(enum_bitfield_t{yellow} == enum_bitfield_t{yellow});
      expect(enum_bitfield_t{yellow, red} == enum_bitfield_t{yellow, red});
      static_assert(enum_bitfield_t{red} != enum_bitfield_t{green});
      static_assert(enum_bitfield_t{yellow} == enum_bitfield_t{yellow});
      static_assert(enum_bitfield_t{yellow, red} == enum_bitfield_t{yellow, red});
      }
      {
      using enum large_enum_t;
      expect(enum_bitfield_t{v36, v21} != enum_bitfield_t{v21});
      expect(enum_bitfield_t{v16, v31} == enum_bitfield_t{v16, v31});
      static_assert(enum_bitfield_t{v36, v21} != enum_bitfield_t{v21});
      static_assert(enum_bitfield_t{v16, v31} == enum_bitfield_t{v16, v31});
      }
    };

    "operator ~"_test = []
    {
      {
      using enum color_t;
      expect((~enum_bitfield_t{red}) != enum_bitfield_t{red});
      expect((~enum_bitfield_t{red, green}) == enum_bitfield_t{blue, yellow});
      expect((~enum_bitfield_t{green}) == enum_bitfield_t{red, blue, yellow});
      static_assert((~enum_bitfield_t{red, green}) == enum_bitfield_t{blue, yellow});
      static_assert((~enum_bitfield_t{green}) == enum_bitfield_t{red, blue, yellow});
      }
      {
      using enum medium_enum_t;
      expect((~enum_bitfield_t{v1, v5, v6, v7}) == enum_bitfield_t{v0, v3, v4, v8});
      static_assert((~enum_bitfield_t{v1, v5, v6, v7}) == enum_bitfield_t{v0, v3, v4, v8});
      }
    };

    "operator ^"_test = []
    {
      using enum medium_enum_t;
      expect((enum_bitfield_t{v1, v5, v6, v7} ^ enum_bitfield_t{v5, v6}) == enum_bitfield_t{v1, v7});
      expect((enum_bitfield_t{v1, v3} ^ enum_bitfield_t{v5, v6}) == enum_bitfield_t{v1, v3, v5, v6});

      static_assert((enum_bitfield_t{v1, v3, v5, v6, v7} ^ enum_bitfield_t{v3, v5, v6}) == enum_bitfield_t{v1, v7});
      static_assert((enum_bitfield_t{v1, v3} ^ enum_bitfield_t{v5, v6}) == enum_bitfield_t{v1, v3, v5, v6});
    };

    "operator ^="_test = []
    {
      using enum medium_enum_t;
      enum_bitfield_t a{v1, v5, v6, v7};
      a ^= enum_bitfield_t{v5, v6};
      expect(a == enum_bitfield_t{v1, v7});

      enum_bitfield_t b{v1};
      b ^= enum_bitfield_t{v5, v6};
      expect(b == enum_bitfield_t{v1, v5, v6});

      auto constexpr fn_a = []()
      {
        enum_bitfield_t x{v1, v3, v5, v6, v7};
        x ^= enum_bitfield_t{v3, v5, v6};
        return x;
      };
      static_assert(fn_a() == enum_bitfield_t{v1, v7});

      auto constexpr fn_b = []()
      {
        enum_bitfield_t x{v1, v3};
        x ^= enum_bitfield_t{v5, v6};
        return x;
      };
      static_assert(fn_b() == enum_bitfield_t{v1, v3, v5, v6});
    };

    "operator |"_test = []
    {
      using enum large_enum_t;
      expect((enum_bitfield_t{v36} | enum_bitfield_t{v21}) == enum_bitfield_t{v21, v36});
      expect((enum_bitfield_t{v16, v21} | enum_bitfield_t{v31, v5}) == enum_bitfield_t{v21, v16, v5, v31});
      static_assert((enum_bitfield_t{v36} | enum_bitfield_t{v21}) == enum_bitfield_t{v21, v36});
      static_assert((enum_bitfield_t{v16, v21} | enum_bitfield_t{v31, v5}) == enum_bitfield_t{v21, v16, v5, v31});
    };

    "operator |="_test = []
    {
      using enum large_enum_t;
      enum_bitfield_t a{v36};
      a |= enum_bitfield_t{v21};
      expect(a == enum_bitfield_t{v21, v36});

      enum_bitfield_t b{v16, v21};
      b |= enum_bitfield_t{v31, v5};
      expect(b == enum_bitfield_t{v21, v16, v5, v31});

      auto constexpr fn_a = []()
      {
        enum_bitfield_t x{v36};
        x |= enum_bitfield_t{v21};
        return x;
      };
      static_assert(fn_a() == enum_bitfield_t{v21, v36});

      auto constexpr fn_b = []()
      {
        enum_bitfield_t x{v16, v21};
        x |= enum_bitfield_t{v31, v5};
        return x;
      };
      static_assert(fn_b() == enum_bitfield_t{v21, v16, v5, v31});
    };

    "operator &"_test = []
    {
      using enum large_enum_t;
      expect((enum_bitfield_t{v36} & enum_bitfield_t{v21}) == enum_bitfield_t<large_enum_t>{});
      expect((enum_bitfield_t{v16, v21, v34, v1} & enum_bitfield_t{v16, v21, v5}) == enum_bitfield_t{v21, v16});
      static_assert((enum_bitfield_t{v36} & enum_bitfield_t{v21}) == enum_bitfield_t<large_enum_t>{});
      static_assert((enum_bitfield_t{v16, v21, v34, v1} & enum_bitfield_t{v16, v21, v5}) == enum_bitfield_t{v21, v16});
    };

    "operator &"_test = []
    {
      using enum large_enum_t;
      enum_bitfield_t a{v36};
      a &= enum_bitfield_t{v21};
      expect(a == enum_bitfield_t<large_enum_t>{});

      enum_bitfield_t b{v16, v21, v34, v1};
      b &= enum_bitfield_t{v16, v21, v5};
      expect(b == enum_bitfield_t{v21, v16});

      auto constexpr fn_a = []()
      {
        enum_bitfield_t x{v36};
        x &= enum_bitfield_t{v21};
        return x;
      };
      static_assert(fn_a() == enum_bitfield_t<large_enum_t>{});

      auto constexpr fn_b = []()
      {
        enum_bitfield_t x{v16, v21, v34, v1};
        x &= enum_bitfield_t{v16, v21, v5};
        return x;
      };
      static_assert(fn_b() == enum_bitfield_t{v21, v16});
    };

    "range"_test = []
    {
      using enum large_enum_t;
        {
        enum_bitfield_t a{v36};
        auto it{a.begin()};
        expect(*it == v36);
        ++it;
        expect(a.end() == it);
        expect(it == a.end());
        }
        {
        enum_bitfield_t<large_enum_t> a{};
        auto it{a.begin()};
        expect(a.end() == it);
        expect(it == a.end());
        }
        {
        enum_bitfield_t a{v12, v23, v38, v39};
        auto it{a.begin()};
        expect(eq(*it, v12));
        ++it;
        expect(eq(*it, v23));
        ++it;
        expect(eq(*it, v38));
        ++it;
        expect(eq(*it, v39));
        ++it;
        expect(a.end() == it);
        expect(it == a.end());
        }
        {
        enum_bitfield_t a{v12, v23, v38, v39};
        std::vector<large_enum_t> res;
        std::ranges::copy(a, std::back_inserter(res));
        expect(std::ranges::equal(res, std::array{v12, v23, v38, v39}));
        }
        {
        // range-for uses rewritten != on sentinel, requires operator== returning bool
        // dedicated enum, any earlier == use would deduce auto return type and hide the error
        using enum range_for_e;
        enum_bitfield_t a{v0, v2};
        std::vector<range_for_e> res;
        for(range_for_e v: a)
          res.push_back(v);
        expect(std::ranges::equal(res, std::array{v0, v2}));
        }
    };
    "lvalue_args"_test = []
    {
      color_t const green{color_t::green};
      color_t yellow{color_t::yellow};
      enum_bitfield_t<color_t> colors{green, yellow};
      expect(colors[color_t::green]);
      expect(colors[color_t::yellow]);
      expect(not colors[color_t::red]);

      enum_bitfield_t<color_t> other;
      color_t red{color_t::red};
      other.set_values(red, green);
      expect(other[color_t::red]);
      expect(other[color_t::green]);
      expect(not other[color_t::yellow]);
    };
  };
  }

