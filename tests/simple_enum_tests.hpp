// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wctad-maybe-unsupported"
#pragma clang diagnostic ignored "-Wreserved-identifier"
#pragma clang diagnostic ignored "-Wunsafe-buffer-usage"
#pragma clang diagnostic ignored "-Wundef"
// with clang-cl: inline variables of ut.hpp, and suggestions of lifetimebound of clang 23 for its functions
#pragma clang diagnostic ignored "-Wunknown-warning-option"
#pragma clang diagnostic ignored "-Wunique-object-duplication"
#pragma clang diagnostic ignored "-Wlifetime-safety-intra-tu-suggestions"
#endif

#include <boost/ut.hpp>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

namespace ut = boost::ut;
using ut::eq;
using ut::expect;
using ut::fatal;
using ut::literals::operator""_test;
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wheader-hygiene"
#endif
using namespace std::string_view_literals;
#ifdef __clang__
#pragma clang diagnostic pop
#endif
#ifdef SIMPLE_ENUM_CXX_MODULE
import simple_enum;
#else
#include "simple_enum/simple_enum.hpp"
#endif
#include "enum_definitions.h"

std::ostream & operator<<(std::ostream & os [[clang::lifetimebound]], simple_enum::bounded_enum auto const & value)
  {
  os << simple_enum::enum_name(value);
  return os;
  }
