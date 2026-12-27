# `tied_to` lifetime of a value tied to its owner

## Overview

`simple_enum::tied_to(owner, value)` returns `value` unchanged and tells the lifetime analysis of clang that `value`
lives no longer than `owner`. Both parameters are `[[clang::lifetimebound]]`. The result of a function that returns it is
tied to the argument of that function only when the parameter from which `owner` comes, or `this`, is
`[[clang::lifetimebound]]` too, as in `view()` below; without it the callers of the function get no warning.

```cpp
#include <simple_enum/lifetime.hpp>
```

```cpp
struct tied_to_fn
  {
  template<typename value_type, typename owner_type>
  [[nodiscard]]
  constexpr auto operator()(owner_type const & owner [[clang::lifetimebound]],
                            value_type value [[clang::lifetimebound]]) const
    noexcept(std::is_nothrow_move_constructible_v<value_type>) -> value_type;
  };

inline constexpr tied_to_fn tied_to{};
```

`tied_to` is an object of the type `tied_to_fn`, not a function. With the module, `import simple_enum;` exports it.

## When to use it

Use it in a function that returns a value which refers to its argument or to `*this` in a way the analysis can not
follow:

- a view built from a pointer and a size, as `std::basic_string_view<CharT>{data(), size()}`;
- a pointer obtained through `std::launder` or `reinterpret_cast` of the storage of the owner;
- a value returned by a function without `[[clang::lifetimebound]]` on its parameters.

```cpp
constexpr auto view() const noexcept [[clang::lifetimebound]] -> std::basic_string_view<CharT>
  {
  return simple_enum::tied_to(*this, std::basic_string_view<CharT>{data(), size()});
  }
```

This is `basic_fixed_string::view()` of this library.

## The caller guarantees the tie

`tied_to` checks nothing: the analysis is told, not asked. A wrong owner hides a dangling value instead of reporting
it. Tie the value only to the object whose storage it really refers to.

When the owner is a temporary object, clang reports the returned value:

```cpp
auto tied_to_temporary(char const * text) -> std::string_view
  {
  return simple_enum::tied_to(std::string{text}, std::string_view{text});
  // warning: returning address of local temporary object [-Wreturn-stack-address]
  }
```

The test `tied_to_dangling` checks this warning with clang.

## Call it qualified

Write `simple_enum::tied_to(…)`. Because `tied_to` is an object, argument dependent lookup never finds it: an unqualified
`tied_to(…)` outside the namespace `simple_enum` does not see it, and an unqualified `tied_to` of another library, called
with arguments of `simple_enum` types (as `basic_fixed_string` in a container of that library), stays unambiguous and
calls the function of that library. The test `lifetime_ut` checks this.
