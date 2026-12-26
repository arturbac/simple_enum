include( ${CMAKE_CURRENT_LIST_DIR}/default_clang_warnings.cmake)
include(CheckCXXCompilerFlag)

# The warnings of the tests, for every target that compiles test code.
function(add_test_warnings target_name)
  if(CMAKE_CXX_COMPILER_ID MATCHES "Clang" OR CMAKE_CXX_COMPILER_ID MATCHES "AppleClang")
    target_compile_options( ${target_name} PRIVATE ${clang_default_warnings} )
    check_cxx_compiler_flag("-Wswitch-default" COMPILER_SUPPORTS_WSWITCH_DEFAULT)
    if(COMPILER_SUPPORTS_WSWITCH_DEFAULT)
      target_compile_options(${target_name} PRIVATE "-Wno-switch-default")
    endif()
  target_compile_options(${target_name} PRIVATE -Wno-global-constructors -Werror=sign-conversion )
  elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    target_compile_options( ${target_name} PRIVATE -Wall -Wextra )
  endif()
endfunction()

function(add_ut_test source_file_name)

  get_filename_component(test_executable_name ${source_file_name} NAME_WE)
  add_executable(${test_executable_name} ${source_file_name})
  target_link_libraries(${test_executable_name} PRIVATE simple_enum::simple_enum Boost::ut )
  
  target_compile_definitions(${test_executable_name} PRIVATE BOOST_UT_DISABLE_MODULE)
  add_test(NAME "${test_executable_name}"
           COMMAND ${test_executable_name})

  add_test_warnings(${test_executable_name})

endfunction()
