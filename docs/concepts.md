# Concepts

The header `simple_enum/concepts.hpp` holds the concepts for enumerations and their bounds, in the namespace
`simple_enum::concepts`, and what they need to read the bounds. `simple_enum/core.hpp` includes it.

| concept | satisfied by |
|---|---|
| `enum_concept` | every enumeration |
| `strong_enum` | an enumeration without an implicit conversion to its underlying type |
| `bounded_enum` | an enumeration, also `const`, with bounds declared in one of the [three ways](enum_bounds.md) |
| `has_valid_adl_enum_bounds` | an enumeration whose `adl_enum_bounds` returns `adl_info` of the same enumeration where `first <= last` |
| `has_info_specialization` | an enumeration with a specialization of `simple_enum::info` that holds values of the same enumeration where `first <= last` |
| `internaly_bounded_enum` | an enumeration with the enumerators `first` and `last` where `first <= last` |
| `adl_error_category_named` | an enumeration with the function `adl_error_category_name` that returns `std::string_view` with a name that is not empty, the name of the [error category](generic_error_category.md) |
| `enumerator_after_last` | an enumeration with bounds that has an enumerator right after the last bound; it needs `simple_enum/simple_enum.hpp` |
| `fixed_underlying_type` | an enumeration with a given underlying type, also every `enum class` |
| `value_of_enumeration` | an enumeration and a number that is one of its values, also without an enumerator; every number of the underlying type when the type is given, and with gcc also when it is not |
| `last_without_successor` | an enumeration with bounds whose last value may have no next value: it is the largest value of the underlying type, or the type is not given |

`bounded_enum` and `enum_concept` are also available directly in the namespace `simple_enum`. The header does not define
`simple_enum::adl_info` and `simple_enum::info`; to declare bounds include `simple_enum/core.hpp`.
