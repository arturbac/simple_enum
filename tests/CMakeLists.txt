add_library(
  simple_enum::simple_enum
  ALIAS
  simple_enum)

# ----------------------------------------------------------------
# boost-ext/ut
# ----------------------------------------------------------------
cpmaddpackage(
  ut
  GITHUB_REPOSITORY
  arturbac/ut-ext
  GIT_TAG
  v2.0.1_8)
find_package(ut-ext REQUIRED)

# ----------------------------------------------------------------
# glaze
# ----------------------------------------------------------------

# set(GLAZE_GIT_TAG "v4.2.2")
if(NOT
   DEFINED
   GLAZE_GIT_TAG)
  set(GLAZE_GIT_TAG "main")
endif()

if(NOT
   TARGET
   glaze::glaze)

  cpmaddpackage(
    glaze
    GITHUB_REPOSITORY
    stephenberry/glaze
    GIT_TAG
    ${GLAZE_GIT_TAG}
    GIT_SHALLOW
    TRUE)
endif()

add_ut_test(test_simple_enum.cc)
target_compile_definitions(test_simple_enum PRIVATE BOOST_UT_DISABLE_MODULE)

add_ut_test(bounds_ut.cc)

add_ut_test(concepts_ut.cc)

# Every header of a concept compiles alone, as the first and only header of a translation unit, and its concept gives the
# expected result for an enumeration declared there. The build of the object library is the test.
if(NOT SIMPLE_ENUM_ENABLE_MODULE)
  set(concept_headers_alone
      "enum_concept|enum_concept<alone_e> and not enum_concept<int>"
      "strong_enum|strong_enum<alone_e>"
      "has_valid_adl_enum_bounds|not has_valid_adl_enum_bounds<alone_e>"
      "internaly_bounded_enum|internaly_bounded_enum<alone_e>"
      "has_info_specialization|not has_info_specialization<alone_e>"
      "bounded_enum|bounded_enum<alone_e> and not bounded_enum<int>"
      "fixed_underlying_type|fixed_underlying_type<alone_e>"
      "value_of_enumeration|value_of_enumeration<alone_e, 2>"
      "last_without_successor|not last_without_successor<alone_e>"
      "adl_error_category_named|not adl_error_category_named<alone_e>"
      "enumerator_after_last|not enumerator_after_last<alone_e>"
      "declared_error_code|not declared_error_code<alone_e>"
      "error_enum|not error_enum<alone_e>")
  set(concept_headers_alone_sources)
  foreach(entry IN LISTS concept_headers_alone)
    string(
      REPLACE "|"
              ";"
              parts
              "${entry}")
    list(
      GET
      parts
      0
      concept_name)
    list(
      GET
      parts
      1
      concept_check)
    set(source "${CMAKE_CURRENT_BINARY_DIR}/concept_alone/${concept_name}.cc")
    file(
      CONFIGURE
      OUTPUT
      "${source}"
      CONTENT
      "#include <simple_enum/concepts/${concept_name}.hpp>\n\nnamespace concept_alone_${concept_name}\n  {\nenum struct alone_e : unsigned char\n  {\n  a,\n  b,\n  first = a,\n  last = b\n  };\n\nusing namespace simple_enum::concepts;\nstatic_assert(${concept_check});\n  }  // namespace concept_alone_${concept_name}\n"
    )
    list(APPEND concept_headers_alone_sources "${source}")
  endforeach()
  add_library(concept_headers_alone OBJECT ${concept_headers_alone_sources})
  target_link_libraries(concept_headers_alone PRIVATE simple_enum::simple_enum)
  add_test_warnings(concept_headers_alone)
endif()

add_ut_test(lifetime_ut.cc)

# adl_info{first, last} deduces its template argument through explicit guides, so clang does not report
# -Wctad-maybe-unsupported, which the default warnings of the tests switch off. The build of the object library is the test.
if(NOT SIMPLE_ENUM_ENABLE_MODULE
   AND NOT MSVC
   AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_library(adl_info_ctad OBJECT adl_info_ctad.cc)
  target_link_libraries(adl_info_ctad PRIVATE simple_enum::simple_enum)
  add_test_warnings(adl_info_ctad)
  target_compile_options(adl_info_ctad PRIVATE -Werror=ctad-maybe-unsupported)
endif()

add_ut_test(anonymous_namespace_ut.cc)

add_ut_test(template_argument_ut.cc)

add_ut_test(ranges_views_ut.cc)
target_compile_definitions(ranges_views_ut PRIVATE BOOST_UT_DISABLE_MODULE)

add_ut_test(enum_view_ut.cc)

# The model of the iterator compiles as the first and only header of a translation unit, so another project can include it.
# The build of the object library is the test.
if(NOT SIMPLE_ENUM_ENABLE_MODULE)
  set(enum_view_model_alone_source "${CMAKE_CURRENT_BINARY_DIR}/enum_view_model_alone.cc")
  file(
    CONFIGURE
    OUTPUT
    "${enum_view_model_alone_source}"
    CONTENT
    "#include \"${CMAKE_CURRENT_SOURCE_DIR}/enum_view_model.hpp\"\n\nstatic_assert(enum_view_model::transition({1}, {2, enum_view_model::event_kind_e::forward}).position == 3);\n"
  )
  add_library(enum_view_model_alone OBJECT ${enum_view_model_alone_source})
  target_link_libraries(enum_view_model_alone PRIVATE simple_enum::simple_enum)
  add_test_warnings(enum_view_model_alone)
endif()

add_ut_test(enum_cast_ut.cc)
target_compile_definitions(enum_cast_ut PRIVATE BOOST_UT_DISABLE_MODULE)

add_ut_test(enum_index_ut.cc)
target_compile_definitions(enum_index_ut PRIVATE BOOST_UT_DISABLE_MODULE)

add_ut_test(enum_bitfield_ut.cc)
target_compile_definitions(enum_bitfield_ut PRIVATE BOOST_UT_DISABLE_MODULE)

add_ut_test(generic_error_category_ut.cc)
target_compile_definitions(generic_error_category_ut PRIVATE BOOST_UT_DISABLE_MODULE)

# These tests include the header: the module does not export all names of cxx23.
if(NOT SIMPLE_ENUM_ENABLE_MODULE)
  add_ut_test(expected_conformance_ut.cc)
  target_compile_definitions(expected_conformance_ut PRIVATE BOOST_UT_DISABLE_MODULE)
endif()

# An enumeration without bounds has to stop the compilation with a message that says what is missing.
if(NOT SIMPLE_ENUM_ENABLE_MODULE AND NOT MSVC)
  separate_arguments(bounds_compiler_flags NATIVE_COMMAND "${CMAKE_CXX_FLAGS}")
  foreach(case bounds_missing bounds_misspelled bounds_only_last bounds_wrong_result)
    add_test(
      NAME ${case}
      COMMAND
        ${CMAKE_CXX_COMPILER} ${bounds_compiler_flags} -std=c++${CMAKE_CXX_STANDARD} -fsyntax-only
        -I${PROJECT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/compile_fail/${case}.cc)
    set_tests_properties(${case} PROPERTIES PASS_REGULAR_EXPRESSION
                                            "${case}\\.cc:[0-9]+:[0-9]+: error.*bounded_enum.*has_valid_adl_enum_bounds")
  endforeach()

  # An enumerator right after the last bound stops it too.
  add_test(
    NAME enumerator_after_last
    COMMAND
      ${CMAKE_CXX_COMPILER} ${bounds_compiler_flags} -std=c++${CMAKE_CXX_STANDARD} -fsyntax-only
      -I${PROJECT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/compile_fail/enumerator_after_last.cc)
  set_tests_properties(enumerator_after_last PROPERTIES PASS_REGULAR_EXPRESSION
                                                        "error: static assertion failed[^\n]*right after the last bound")

  # A name of the error category of another type than std::string_view, or not known at compile time, or from a function
  # that takes the enumeration by a reference that is not const or by a reference to an rvalue, stops it too.
  foreach(case category_name_wrong_type category_name_not_constant category_name_not_constant_specialized
               category_name_nonconst_ref category_name_rvalue_ref)
    add_test(
      NAME ${case}
      COMMAND
        ${CMAKE_CXX_COMPILER} ${bounds_compiler_flags} -std=c++${CMAKE_CXX_STANDARD} -fsyntax-only
        -I${PROJECT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/compile_fail/${case}.cc)
  endforeach()
  set_tests_properties(category_name_wrong_type PROPERTIES PASS_REGULAR_EXPRESSION
                                                           "static assert[^\n]*adl_error_category_name has to return")
  set_tests_properties(category_name_not_constant category_name_not_constant_specialized
                       PROPERTIES PASS_REGULAR_EXPRESSION "static assert[^\n]*adl_error_category_name has to be known at compile time")
  set_tests_properties(
    category_name_nonconst_ref category_name_rvalue_ref
    PROPERTIES PASS_REGULAR_EXPRESSION "static assert[^\n]*adl_error_category_name has to take the enumeration by value"
               FAIL_REGULAR_EXPRESSION "has to be known at compile time")
endif()

# The same cases on cl and clang-cl. Every case is an object library outside ALL and the test builds it, so the environment
# of the compiler comes from the generator (MSBuild, Ninja), not from the shell of ctest. The tests share one build tree,
# so they run one after another.
if(NOT SIMPLE_ENUM_ENABLE_MODULE AND MSVC)
  set(msvc_compile_fail_cases
      bounds_missing
      bounds_misspelled
      bounds_only_last
      bounds_wrong_result
      enumerator_after_last
      category_name_wrong_type
      category_name_not_constant
      category_name_not_constant_specialized
      category_name_nonconst_ref
      category_name_rvalue_ref
      expected_ignored)
  foreach(case IN LISTS msvc_compile_fail_cases)
    add_library(compile_fail_${case} OBJECT EXCLUDE_FROM_ALL compile_fail/${case}.cc)
    target_include_directories(compile_fail_${case} PRIVATE ${PROJECT_SOURCE_DIR}/include)
    target_compile_features(compile_fail_${case} PRIVATE cxx_std_23)
    add_test(
      NAME ${case}
      COMMAND
        ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target compile_fail_${case} --config $<CONFIG>)
    set_tests_properties(${case} PROPERTIES RESOURCE_LOCK simple_enum_compile_fail_build)
  endforeach()
  # The warnings of an ignored result are errors here, so the object never exists and every run compiles the case again.
  target_compile_options(compile_fail_expected_ignored PRIVATE /WX)
  foreach(case bounds_missing bounds_misspelled bounds_only_last bounds_wrong_result)
    set_tests_properties(${case} PROPERTIES PASS_REGULAR_EXPRESSION
                                            "${case}\\.cc\\([0-9]+(,[0-9]+)?\\): error.*bounded_enum.*has_valid_adl_enum_bounds")
  endforeach()
  set_tests_properties(enumerator_after_last PROPERTIES PASS_REGULAR_EXPRESSION
                                                        "error[^\n]*static assertion failed[^\n]*right after the last bound")
  set_tests_properties(category_name_wrong_type PROPERTIES PASS_REGULAR_EXPRESSION
                                                           "static assert[^\n]*adl_error_category_name has to return")
  set_tests_properties(category_name_not_constant category_name_not_constant_specialized
                       PROPERTIES PASS_REGULAR_EXPRESSION "static assert[^\n]*adl_error_category_name has to be known at compile time")
  set_tests_properties(
    category_name_nonconst_ref category_name_rvalue_ref
    PROPERTIES PASS_REGULAR_EXPRESSION "static assert[^\n]*adl_error_category_name has to take the enumeration by value"
               FAIL_REGULAR_EXPRESSION "has to be known at compile time")
  set_tests_properties(expected_ignored PROPERTIES PASS_REGULAR_EXPRESSION
                                                    "expected_ignored\\.cc\\(9[,)][^\n]*nodiscard.*expected_ignored\\.cc\\(10[,)][^\n]*nodiscard")
endif()

# An ignored result has to give a warning of the compiler with every C++ library.
if(NOT SIMPLE_ENUM_ENABLE_MODULE AND NOT MSVC)
  separate_arguments(expected_compiler_flags NATIVE_COMMAND "${CMAKE_CXX_FLAGS}")
  add_test(
    NAME expected_ignored
    COMMAND
      ${CMAKE_CXX_COMPILER} ${expected_compiler_flags} -std=c++${CMAKE_CXX_STANDARD} -fsyntax-only
      -I${PROJECT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/compile_fail/expected_ignored.cc)
  set_tests_properties(expected_ignored PROPERTIES PASS_REGULAR_EXPRESSION
                                                    "expected_ignored\\.cc:9:[^\n]*nodiscard.*expected_ignored\\.cc:10:[^\n]*nodiscard")
  if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    add_test(
      NAME expected_dangling
      COMMAND
        ${CMAKE_CXX_COMPILER} ${expected_compiler_flags} -std=c++${CMAKE_CXX_STANDARD} -fsyntax-only
        -I${PROJECT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/compile_fail/expected_dangling.cc)
    set_tests_properties(expected_dangling PROPERTIES PASS_REGULAR_EXPRESSION
                                                      "expected_dangling\\.cc:8:[^\n]*temporary.*expected_dangling\\.cc:9:[^\n]*temporary")

    # A value tied by simple_enum::tied_to to a temporary owner and returned from a function.
    add_test(
      NAME tied_to_dangling
      COMMAND
        ${CMAKE_CXX_COMPILER} ${expected_compiler_flags} -std=c++${CMAKE_CXX_STANDARD} -fsyntax-only
        -I${PROJECT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/compile_fail/tied_to_dangling.cc)
    set_tests_properties(tied_to_dangling PROPERTIES PASS_REGULAR_EXPRESSION
                                                     "tied_to_dangling\\.cc:7:[^\n]*(Wreturn-stack-address|Wlifetime-safety-)")
  endif()
endif()

if((CMAKE_CXX_COMPILER_ID
    STREQUAL
    "GNU"
    AND CMAKE_CXX_COMPILER_VERSION
        VERSION_GREATER_EQUAL
        "13"
   )
   OR (CMAKE_CXX_COMPILER_ID
       STREQUAL
       "Clang"
       AND CMAKE_CXX_COMPILER_VERSION
           VERSION_GREATER_EQUAL
           "16"
      )
   OR (CMAKE_CXX_COMPILER_ID
       STREQUAL
       "MSVC"))
  add_ut_test(std_format_ut.cc)
endif()

cpmaddpackage(
  NAME
  fmt
  GITHUB_REPOSITORY
  fmtlib/fmt
  GIT_TAG
  12.2.0
  OPTIONS
  "FMT_MODULE OFF")

# find_package(fmt REQUIRED)
add_ut_test(fmtlib_format_ut.cc)
target_link_libraries(fmtlib_format_ut PRIVATE fmt::fmt)

if(NOT MSVC)
  add_ut_test(glaze_enum_name_ut.cc)
  target_link_libraries(glaze_enum_name_ut PRIVATE glaze::glaze)
  # glaze causes objects to grow over 4GB on msvc
  # https://developercommunity.visualstudio.com/t/Memory-Explosion:-compiler-limit:-objec/10795558
  # target_compile_options(glaze_enum_name_ut PRIVATE "/bigobj" "/Zm500"  # Increased memory allocation "/Os"     #
  # Favor small code size ) target_link_options(glaze_enum_name_ut PRIVATE "/LARGEADDRESSAWARE")
endif()

add_executable(diagnostics EXCLUDE_FROM_ALL)
target_sources(diagnostics PRIVATE diagnostics.cc)
target_compile_definitions(diagnostics PRIVATE BOOST_UT_DISABLE_MODULE)
