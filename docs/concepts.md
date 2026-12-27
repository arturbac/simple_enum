# Concepts

The concepts for enumerations and their bounds are in the namespace `simple_enum::concepts`, one concept in each header
of the directory `simple_enum/concepts/`. A header includes only what its concept needs, so include the headers of the
concepts you use. `simple_enum/core.hpp` includes every header below except `enumerator_after_last.hpp`,
`declared_error_code.hpp` and `error_enum.hpp`; `simple_enum/generic_error_category.hpp` includes `declared_error_code.hpp`
and `error_enum.hpp`.

| concept | header in `simple_enum/concepts/` | satisfied by |
|---|---|---|
| `enum_concept` | `enum_concept.hpp` | every enumeration |
| `strong_enum` | `strong_enum.hpp` | an enumeration without an implicit conversion to its underlying type |
| `bounded_enum` | `bounded_enum.hpp` | an enumeration, also `const`, with bounds declared in one of the [three ways](enum_bounds.md) |
| `has_valid_adl_enum_bounds` | `has_valid_adl_enum_bounds.hpp` | an enumeration whose `adl_enum_bounds` returns `adl_info` of the same enumeration where `first <= last` |
| `has_info_specialization` | `has_info_specialization.hpp` | an enumeration with a specialization of `simple_enum::info` that holds values of the same enumeration where `first <= last` |
| `internaly_bounded_enum` | `internaly_bounded_enum.hpp` | an enumeration with the enumerators `first` and `last` where `first <= last` |
| `adl_error_category_named` | `adl_error_category_named.hpp` | an enumeration with the function `adl_error_category_name` that returns `std::string_view` with a name that is not empty, the name of the [error category](generic_error_category.md) |
| `declared_error_code` | `declared_error_code.hpp` | an enumeration with bounds marked as an enumeration of error codes, in `adl_enum_bounds` or by `adl_decl_error_code` |
| `error_enum` | `error_enum.hpp` | a strong enumeration with bounds for which `std::is_error_code_enum` is true |
| `enumerator_after_last` | `enumerator_after_last.hpp` | an enumeration with bounds that has an enumerator right after the last bound; the header includes `simple_enum/simple_enum.hpp` |
| `fixed_underlying_type` | `fixed_underlying_type.hpp` | an enumeration with a given underlying type, also every `enum class` |
| `value_of_enumeration` | `value_of_enumeration.hpp` | an enumeration and a number that is one of its values, also without an enumerator; every number of the underlying type when the type is given, and with gcc also when it is not |
| `last_without_successor` | `last_without_successor.hpp` | an enumeration with bounds whose last value may have no next value: it is the largest value of the underlying type, or the type is not given |

`bounded_enum` and `enum_concept` are also available directly in the namespace `simple_enum`. The headers of the concepts
do not define `simple_enum::adl_info` and `simple_enum::info`; to declare bounds include `simple_enum/core.hpp`.
