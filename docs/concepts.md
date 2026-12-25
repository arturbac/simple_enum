# Concepts

The header `simple_enum/concepts.hpp` holds only the concepts for enumerations and their bounds, in the namespace
`simple_enum::concepts`. `simple_enum/core.hpp` includes it.

| concept | satisfied by |
|---|---|
| `enum_concept` | every enumeration |
| `strong_enum` | an enumeration without an implicit conversion to its underlying type |
| `bounded_enum` | a type with bounds declared in one of the [three ways](enum_bounds.md) |
| `has_valid_adl_enum_bounds` | a type whose `adl_enum_bounds` returns `adl_info` of the same type |
| `has_info_specialization` | a type with a specialization of `simple_enum::info` where `first <= last` |
| `internaly_bounded_enum` | an enumeration with the enumerators `first` and `last` where `first <= last` |
| `fixed_underlying_type` | an enumeration with a given underlying type, also every `enum class` |
| `last_without_successor` | an enumeration with bounds whose last value may have no next value: it is the largest value of the underlying type, or the type is not given |

`last_without_successor` reads the bounds, so it needs `simple_enum/simple_enum.hpp`.

`bounded_enum` and `enum_concept` are also available directly in the namespace `simple_enum`. The header does not define
`simple_enum::adl_info` and `simple_enum::info`; to declare bounds include `simple_enum/core.hpp`.
