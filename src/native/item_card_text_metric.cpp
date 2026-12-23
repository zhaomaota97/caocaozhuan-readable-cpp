#include <caocao/native/item_card_text_metric.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstring>
#include <iterator>

namespace caocao::native {
namespace {

constexpr std::uint32_t kWindowOffset = 0x10U;
constexpr std::uint32_t kTypeTableOffset = 0x18U;
constexpr std::uint32_t kTextLengthMessage = 0x1011U;

const char* const kCardText[] = {
    reinterpret_cast<const char*>(0x00486C08U),
    reinterpret_cast<const char*>(0x00486AC4U),
    reinterpret_cast<const char*>(0x00486AD4U),
    reinterpret_cast<const char*>(0x00486B38U),
    reinterpret_cast<const char*>(0x00486C18U),
    reinterpret_cast<const char*>(0x00486B48U),
    reinterpret_cast<const char*>(0x00486B50U),
    reinterpret_cast<const char*>(0x00486B68U),
    reinterpret_cast<const char*>(0x00486B88U),
    reinterpret_cast<const char*>(0x00486B50U),
    reinterpret_cast<const char*>(0x00486B70U),
    reinterpret_cast<const char*>(0x00486B60U),
    reinterpret_cast<const char*>(0x00486B80U),
};

constexpr std::uint32_t kCardPadding[] = {
    0x17U, 0x0CU, 0x0AU, 0x0CU, 0x0CU, 0x0CU, 0x0CU,
    0x0CU, 0x0CU, 0x0CU, 0x0CU, 0x0CU, 0x0CU,
};

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t __stdcall default_text_length(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    const void* text) noexcept {
  return static_cast<std::int32_t>(::SendMessageA(
      static_cast<HWND>(window), message, static_cast<WPARAM>(wparam),
      reinterpret_cast<LPARAM>(text)));
}

constexpr ItemCardTextMetricDependencies kDefaultDependencies = {
    &default_text_length,
};

ItemCardTextMetricDependencies dependencies = kDefaultDependencies;

}  // namespace

ItemCardTextMetricDependencies&
item_card_text_metric_dependencies() noexcept {
  return dependencies;
}

void reset_item_card_text_metric_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __fastcall measure_item_card_text_width(
    const void* object, void*, std::uint32_t index) noexcept {
  const auto type_table = static_cast<std::uintptr_t>(
      load_u32(object, kTypeTableOffset));
  const auto type = static_cast<std::uint32_t>(load_u32(
      reinterpret_cast<const void*>(type_table),
      static_cast<std::size_t>(index) * sizeof(std::uint32_t)));
  if (type >= static_cast<std::uint32_t>(std::size(kCardText))) return 0;

  const auto length = dependencies.text_length(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_u32(object, kWindowOffset))),
      kTextLengthMessage, 0U, kCardText[type]);
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(length) + kCardPadding[type]);
}

}  // namespace caocao::native
