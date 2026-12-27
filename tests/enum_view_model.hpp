// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

// A model of the iterator of enum_view: the state is a position from 0 to the number of values, the events move it.
// The expected values come from a list written by the test, never from the library. The header compiles alone, so another
// project can drive the model with the version of simple_enum it tests.
#ifndef SIMPLE_ENUM_CXX_MODULE
#include <simple_enum/core.hpp>
#endif
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <optional>
#include <ranges>
#include <span>

namespace enum_view_model
  {
struct state_t
  {
  std::size_t position;
  };

enum struct event_kind_e : std::uint8_t
  {
  next,
  next_postfix,
  previous,
  previous_postfix,
  forward,
  backward
  };

consteval auto adl_enum_bounds(event_kind_e)
  { return simple_enum::adl_info{event_kind_e::next, event_kind_e::backward}; }

struct event_t
  {
  std::size_t by;
  event_kind_e kind;
  };

/// The first transition after which the iterator differs from the model.
struct failure_t
  {
  state_t from;
  event_t event;
  };

[[nodiscard]]
constexpr auto is_forward(event_kind_e kind) noexcept -> bool
  { return kind == event_kind_e::next or kind == event_kind_e::next_postfix or kind == event_kind_e::forward; }

/// Is the event allowed in this state: the iterator stays between the begin and the end.
[[nodiscard]]
constexpr auto is_allowed(state_t state, event_t event, std::size_t size) noexcept -> bool
  { return is_forward(event.kind) ? event.by <= size - state.position : event.by <= state.position; }

[[nodiscard]]
constexpr auto transition(state_t state, event_t event) noexcept -> state_t
  { return {is_forward(event.kind) ? state.position + event.by : state.position - event.by}; }

/// Does the event on the iterator. The result is empty when the value returned by the operator is wrong.
template<std::random_access_iterator iterator>
[[nodiscard]]
constexpr auto drive(iterator it, event_t event) -> std::optional<iterator>
  {
  iterator const before{it};
  auto const by{std::iter_difference_t<iterator>(event.by)};
  bool correct{};
  switch(event.kind)
    {
    case event_kind_e::next:
        {
        iterator const & result{++it};
        correct = &result == &it;
        break;
        }
    case event_kind_e::next_postfix: correct = it++ == before; break;
    case event_kind_e::previous:
        {
        iterator const & result{--it};
        correct = &result == &it;
        break;
        }
    case event_kind_e::previous_postfix: correct = it-- == before; break;
    case event_kind_e::forward:
      correct = before + by == by + before;
      it += by;
      correct = correct and it == before + by;
      break;
    case event_kind_e::backward:
      it -= by;
      correct = it == before - by;
      break;
    }
  return correct ? std::optional{it} : std::nullopt;
  }

/// Is the iterator in the given state, seen from the iterator of another state.
template<std::random_access_iterator iterator>
[[nodiscard]]
constexpr auto is_at(iterator it, state_t state, iterator other, state_t other_state) -> bool
  {
  auto const difference{std::ptrdiff_t(state.position) - std::ptrdiff_t(other_state.position)};
  return it - other == difference and other - it == -difference and (it == other) == (difference == 0)
         and (it != other) == (difference != 0) and (it < other) == (difference < 0)
         and (it > other) == (difference > 0) and (it <= other) == (difference <= 0)
         and (it >= other) == (difference >= 0);
  }

template<std::ranges::random_access_range view_type>
[[nodiscard]]
constexpr auto conforms(
  view_type const & view,
  std::span<std::ranges::range_value_t<view_type> const> values,
  std::ranges::iterator_t<view_type const> it,
  state_t state
) -> bool
  {
  auto const value_is_correct{[&]
                              {
                                return *it == values[state.position] and *it.operator->() == values[state.position]
                                       and view.begin()[std::ptrdiff_t(state.position)] == values[state.position];
                              }};
  return is_at(it, state, view.begin(), state_t{0}) and is_at(it, state, view.end(), state_t{values.size()})
         and (state.position == values.size() or value_is_correct());
  }

/// Does every allowed event in every state; forward and backward by every number from distances.
template<std::ranges::random_access_range view_type>
[[nodiscard]]
constexpr auto find_failure(
  view_type const & view,
  std::span<std::ranges::range_value_t<view_type> const> values,
  std::ranges::input_range auto const & distances
) -> std::optional<failure_t>
  {
  auto it{view.begin()};
  std::optional<failure_t> failure{};
  auto const check{[&](state_t from, event_t event)
                   {
                     if(failure or not is_allowed(from, event, values.size()))
                       return;
                     state_t const to{transition(from, event)};
                     auto const moved{drive(it, event)};
                     if(not moved or not conforms(view, values, *moved, to) or not is_at(*moved, to, it, from))
                       failure = failure_t{.from = from, .event = event};
                   }};
  for(std::size_t const position: std::views::iota(std::size_t{}, values.size() + 1))
    {
    state_t const from{position};
    using enum event_kind_e;
    for(event_kind_e const kind: {next, next_postfix, previous, previous_postfix})
      check(from, event_t{.by = 1, .kind = kind});
    for(std::size_t const by: distances)
      {
      check(from, event_t{.by = by, .kind = forward});
      check(from, event_t{.by = by, .kind = backward});
      }
    if(position != values.size())
      ++it;
    }
  return failure;
  }
  }  // namespace enum_view_model
