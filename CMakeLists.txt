cmake_minimum_required(VERSION 3.31)

include(${CMAKE_CURRENT_LIST_DIR}/cmake/extract_version.cmake)

project(
  simple_enum
  VERSION ${SIMPLE_ENUM_VERSION}
  LANGUAGES CXX)

if(PROJECT_SOURCE_DIR
   STREQUAL
   PROJECT_BINARY_DIR)
  message(
    FATAL_ERROR
      "In-source builds not allowed. Please make a new directory (called a build directory) and run CMake from there.")
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

if(NOT
   DEFINED
   CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 23)
endif()
if(CMAKE_CXX_STANDARD
   LESS
   23)
  message(FATAL_ERROR "Minimum required standard is C++23")
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

message(STATUS "simple_enum version v${SIMPLE_ENUM_VERSION}")

include(cmake/get_cpm.cmake)
option(
  SIMPLE_ENUM_ENABLE_TESTS
  "Enable unit tests"
  ON)
option(
  SIMPLE_ENUM_EXPORT_CMAKE_TARGETS
  "Enable cmake targets"
  ON)

option(
  SIMPLE_ENUM_ENABLE_MODULE
  "Build C++23 module instead of INTERFACE library"
  OFF)

# cxx23::expected comes from the library cxx23_expected. A project above gives the target cxx23_expected::cxx23_expected
# and chooses its version; the option fetches it through CPM for a build of simple_enum alone and for its tests.
set(SIMPLE_ENUM_EXPECTED_MIN_VERSION 1.0.0)
option(
  SIMPLE_ENUM_FETCH_EXPECTED
  "fetch cxx23_expected through CPM"
  ${PROJECT_IS_TOP_LEVEL})
if(NOT
   TARGET
   cxx23_expected::cxx23_expected
   AND SIMPLE_ENUM_FETCH_EXPECTED)
  cpmaddpackage(
    NAME
    cxx23_expected
    GITHUB_REPOSITORY
    arturbac/cxx23_expected
    GIT_TAG
    v${SIMPLE_ENUM_EXPECTED_MIN_VERSION}
    VERSION
    ${SIMPLE_ENUM_EXPECTED_MIN_VERSION})
endif()
if(NOT
   TARGET
   cxx23_expected::cxx23_expected)
  message(
    FATAL_ERROR
      "simple_enum requires the target cxx23_expected::cxx23_expected 1.x, from ${SIMPLE_ENUM_EXPECTED_MIN_VERSION}: add cxx23_expected (https://github.com/arturbac/cxx23_expected) before simple_enum or set SIMPLE_ENUM_FETCH_EXPECTED=ON"
  )
endif()
# The version of cxx23_expected: find_package sets cxx23_expected_VERSION; for a package added through CPM (here or in a
# project above) CPM keeps the version given to the first cpmaddpackage, and a later cpmaddpackage with a higher version
# gives only a warning. A target from add_subdirectory has no version, there the static_assert in the headers checks the
# interface.
set(SIMPLE_ENUM_EXPECTED_VERSION "${cxx23_expected_VERSION}")
if("${SIMPLE_ENUM_EXPECTED_VERSION}" STREQUAL ""
   AND "cxx23_expected"
       IN_LIST
       CPM_PACKAGES)
  cpmgetpackageversion(cxx23_expected SIMPLE_ENUM_EXPECTED_VERSION)
endif()
if(NOT
   "${SIMPLE_ENUM_EXPECTED_VERSION}"
   STREQUAL
   ""
   AND SIMPLE_ENUM_EXPECTED_VERSION
       VERSION_LESS
       SIMPLE_ENUM_EXPECTED_MIN_VERSION)
  message(
    FATAL_ERROR
      "simple_enum requires cxx23_expected 1.x, from ${SIMPLE_ENUM_EXPECTED_MIN_VERSION}, found ${SIMPLE_ENUM_EXPECTED_VERSION}"
  )
endif()

if(SIMPLE_ENUM_ENABLE_MODULE)
  set(CMAKE_CXX_SCAN_FOR_MODULES ON)

  add_library(simple_enum STATIC)
  target_compile_features(simple_enum PUBLIC cxx_std_23)
  # gcc warns about every attribute of clang in the headers
  target_compile_options(simple_enum PUBLIC $<$<CXX_COMPILER_ID:GNU>:-Wno-attributes=clang::>)
  target_compile_definitions(simple_enum PUBLIC SIMPLE_ENUM_CXX_MODULE)
  target_link_libraries(simple_enum PUBLIC cxx23_expected::cxx23_expected)
  target_sources(
    simple_enum
    PRIVATE FILE_SET
            HEADERS
            BASE_DIRS
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    PUBLIC FILE_SET
           ext_support
           TYPE
           HEADERS
           BASE_DIRS
           $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext_support>
           $<INSTALL_INTERFACE:include>
    PUBLIC FILE_SET
           CXX_MODULES
           FILES
           $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/module/simple_enum.cxx>
           $<INSTALL_INTERFACE:include>)

else()
  set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
  add_library(simple_enum INTERFACE)
  target_compile_features(simple_enum INTERFACE cxx_std_23)
  target_link_libraries(simple_enum INTERFACE cxx23_expected::cxx23_expected)
  # gcc warns about every attribute of clang in the headers
  target_compile_options(simple_enum INTERFACE $<$<CXX_COMPILER_ID:GNU>:-Wno-attributes=clang::>)
  target_sources(
    simple_enum
    INTERFACE FILE_SET
              HEADERS
              BASE_DIRS
              $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
              $<INSTALL_INTERFACE:include>
    INTERFACE FILE_SET
              ext_support
              TYPE
              HEADERS
              BASE_DIRS
              $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext_support>
              $<INSTALL_INTERFACE:include>)
endif()

set_target_properties(
  simple_enum
  PROPERTIES CXX_STANDARD 23
             CXX_STANDARD_REQUIRED YES
             CXX_EXTENSIONS OFF
             CXX_SCAN_FOR_MODULES ${SIMPLE_ENUM_ENABLE_MODULE})

install(
  TARGETS simple_enum
  EXPORT simple_enum_targets
  INCLUDES
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  FILE_SET
  HEADERS
  FILE_SET
  ext_support
  FILE_SET
  CXX_MODULES
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/modules)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/ext_support/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

configure_package_config_file(cmake/simple_enumConfig.cmake.in ${CMAKE_CURRENT_BINARY_DIR}/simple_enumConfig.cmake
                              INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/simple_enum)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/simple_enumConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion ARCH_INDEPENDENT)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/simple_enumConfig.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/simple_enumConfigVersion.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/simple_enum)

if(SIMPLE_ENUM_EXPORT_CMAKE_TARGETS)
  install(
    EXPORT simple_enum_targets
    FILE simple_enumTargets.cmake
    NAMESPACE simple_enum::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/simple_enum)
endif()

if(PROJECT_IS_TOP_LEVEL AND SIMPLE_ENUM_ENABLE_TESTS)
  include(cmake/unit_test_integration.cmake)
  # Enable testing and add the tests directory
  enable_testing()
  add_subdirectory(tests)
  add_subdirectory(examples)

  if(SIMPLE_ENUM_ENABLE_TIME_TRACE
     AND (CMAKE_CXX_COMPILER_ID
          MATCHES
          "Clang"
          OR CMAKE_CXX_COMPILER_ID
             MATCHES
             "AppleClang"
         ))
    add_subdirectory(time_trace)
  endif()
  execute_process(COMMAND ${CMAKE_COMMAND} --list-presets WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
  execute_process(COMMAND ${CMAKE_COMMAND} --workflow --list-presets WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
endif()
