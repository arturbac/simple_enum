set( clang_default_warnings
  -Weverything -Wunsafe-buffer-usage -Wno-pre-c++17-compat
  -Wno-c++98-compat -Wno-pre-c++14-compat -Wno-pre-c++17-compat -Wno-c++98-compat-pedantic
  -Wno-pre-c++20-compat-pedantic -Wno-padded -Wno-exit-time-destructors -Wno-global-constructors
  -Wno-c++20-compat # 'consteval' specifier is incompatible with C++ standards before C++20
  -Wno-undefined-func-template
  -Wno-ctad-maybe-unsupported
  )
# clang-cl takes options of the clang driver only through -clang:
if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
  list(APPEND clang_default_warnings -clang:-fsafe-buffer-usage-suggestions)
else()
  list(APPEND clang_default_warnings -fsafe-buffer-usage-suggestions)
endif()
