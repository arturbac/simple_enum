
# `generic_error_category` Template

This documentation explains how to use the `generic_error_category` template from the `simple_enum` library for handling errors with std::error_code and cxx23::expected, utilizing an example from the `custom_error_example` namespace.

## Including Headers

The first step involves including the necessary headers from the `simple_enum` library:

```cpp
#include <simple_enum/generic_error_category.hpp>
// For c++20 excpected is provided as builtin
#include <simple_enum/expected.h>
```

## Declaring Custom Error Enum


Define a custom error enumeration within your namespace for use by functions. This example uses `function_error` as the custom enumeration:

```cpp
namespace custom_error_example 
  {
enum class function_error 
  {
  failed_other_reason,
  unhandled_exaption
  };
```

## Simplified modern adl way using only adl_enum_bounds

Following the declaration, define the bounds for your custom enum using the `adl_enum_bounds` function, ensuring the enum is compatible with the `simple_enum` library's functionalities and pass `true` as the third argument declaring it as error enum:

```cpp
consteval auto adl_enum_bounds(function_error) 
  {
  using enum function_error;
  return simple_enum::adl_info{failed_other_reason, unhandled_exaption, true };
  }
}  // namespace custom_error_example
```

### Name of the category

The function `adl_error_category_name` gives the name of the error category:

```cpp
namespace custom_error_example
{
consteval auto adl_error_category_name(function_error) -> std::string_view { return "my.category"; }
}  // namespace custom_error_example
```

- Declare it in the namespace of the enumeration, next to `adl_enum_bounds`, in the same header, so that every use of the
  category sees it. Argument-dependent lookup does not find a function in another namespace.
- It returns `std::string_view` and is known at compile time (`consteval` or `constexpr`). Another type of the result, for
  example `char const *` of `consteval auto … { return "my.category"; }`, or a function not known at compile time stops the
  compilation with an error, also when a specialization of `std::is_error_code_enum` gives the name.
- It takes the enumeration by value or by `const &`. A parameter `my_error &` does not accept the value with which the
  name is read, and a parameter `my_error &&` does not accept a variable; both stop the compilation with an error that
  names the parameter.
- The function only names the category; the enumeration is declared as one of error codes as before, with
  `adl_info{…, true}` or `adl_decl_error_code`.

The name comes from the first of these sources:

1. `category_name` in a specialization of `std::is_error_code_enum` (see below),
2. `adl_error_category_name`, when the name is not empty,
3. the name of the enumeration in Camel Space Case; for `function_error` without the function it is `Function Error`.

The library copies the text at compile time, so the `std::string_view` does not need a terminating zero.

## Alternative old way with separate adl_decl_error_code or by specializing std::is_error_code_enum

Following the declaration, define the bounds for your custom enum using the `adl_enum_bounds` function, ensuring the enum is compatible with the `simple_enum` library's functionalities:

```cpp
consteval auto adl_enum_bounds(function_error) 
  {
  using enum function_error;
  return simple_enum::adl_info{failed_other_reason, unhandled_exaption };
  }
}  // namespace custom_error_example
```

### Making the Enum Compatible with `std::is_error_code_enum`

To integrate seamlessly with the C++ error handling mechanisms You have to either declare adl function
```cpp
consteval auto adl_decl_error_code(function_error) -> bool { return true; }
```

or specialize the `std::is_error_code_enum` for your custom error enum:

```cpp
template<>
struct std::is_error_code_enum<custom_error_example::function_error> : true_type {
  // optional if not defined Camel space Cased enumeration type name is used
  static constexpr std::string_view category_name = "My Custom Error Category Name";
};
```

## Defining Error Category

Within your namespace, define a unique error category by specifying a category name and using the `generic_error_category` template:

```cpp
namespace custom_error_example 
  {
using function_error_category = simple_enum::generic_error_category<function_error>;
  }  // namespace custom_error_example
```

Declare the template class to inform compiler that explicit instantiation is provided explicitly:
Note this specialization is defined in namespace simple_enum;

```cpp
using custom_error_example::function_error;
extern template class simple_enum::generic_error_category<function_error>;
```

## Implementation in Translation Unit

To ensure there's only a single instantiation of the error category, include the implementation file in single translation unit and declare explicit instantiation:

```cpp
#include <simple_enum/generic_error_category_impl.hpp>

template class simple_enum::generic_error_category<function_error>;
```

## Exceptions

`make_error_code`, `make_unexpected_ec` and `generic_error_category::instance()` are `noexcept`.

## Using the Custom Error Category

Finally, demonstrate the usage of your custom error category within functions, handling errors gracefully:

```cpp
namespace custom_error_example 
  {
using cxx23::expected;
using cxx23::unexpected;

static auto my_function(int arg) -> expected<void, std::error_code> 
try
  {
  if(arg != 0)
    // simple_enum::make_error_code or function_error_category::make_error_code can be used
    return unexpected{simple_enum::make_error_code(function_error::failed_other_reason)};
  return {};
  }
catch(...) 
  {
  return unexpected{function_error_category::make_error_code(function_error::unhandled_exaption)};
  }
  }  // namespace custom_error_example
```

In your application's code, handle the error cases by inspecting the `expected` object returned by functions using your custom error category:

```cpp
int main(int argc, char const * const *) 
  {
  auto res{my_function(argc)};
  if(!res) 
    {
    std::error_code ec{std::move(res.error())};
    fmt::print(
      "Error Category:"{}" message:"{}" enumeration value:"{}"",
      ec.category().name(),
      ec.message(),
      function_error_category::enumeration(ec.value())
      );
    }
  return EXIT_SUCCESS;
  }
```

Full example is available here : [generic_error_category](https://github.com/arturbac/simple_enum/blob/master/examples/generic_error_category.cc)
