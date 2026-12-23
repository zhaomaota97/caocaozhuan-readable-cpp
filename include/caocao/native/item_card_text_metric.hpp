#pragma once

#include <cstdint>

namespace caocao::native {

struct ItemCardTextMetricDependencies {
  using TextLengthEntry = std::int32_t (__stdcall*)(
      void* window, std::uint32_t message, std::uintptr_t wparam,
      const void* text) noexcept;

  TextLengthEntry text_length;
};

ItemCardTextMetricDependencies& item_card_text_metric_dependencies() noexcept;
void reset_item_card_text_metric_dependencies() noexcept;

// Measure one card caption by querying the native control text length and
// applying the type-specific horizontal padding. Types above twelve do not
// query the control and return zero.
std::int32_t __fastcall measure_item_card_text_width(
    const void* object, void*, std::uint32_t index) noexcept;

}  // namespace caocao::native
