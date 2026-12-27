# extract_version.cmake

cmake_path(SET simple_enum_core_hpp NORMALIZE "${CMAKE_CURRENT_LIST_DIR}/../include/simple_enum/core.hpp")
# a change of the version in core.hpp configures the project again in an existing build directory
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${simple_enum_core_hpp}")
file(READ "${simple_enum_core_hpp}" simple_enum_hpp_content)
string(REGEX MATCH "SIMPLE_ENUM_NAME_VERSION \"([^\"]*)\"" _ ${simple_enum_hpp_content})
set(SIMPLE_ENUM_VERSION ${CMAKE_MATCH_1})
