#include <caocao/native/win32_image_wrappers.hpp>

#include <array>
#include <cstdint>

namespace {

std::array<std::uintptr_t, 6> arguments{};
std::uintptr_t callback_result = 0;

std::uint32_t __stdcall capture_set_dib(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept {
  arguments = {
      reinterpret_cast<std::uintptr_t>(device_context), first, count,
      reinterpret_cast<std::uintptr_t>(colors), 0, 0};
  return static_cast<std::uint32_t>(callback_result);
}

void* __stdcall capture_create_dib(
    void* device_context, const void* bitmap_info, std::uint32_t usage,
    void** bits, void* section, std::uint32_t offset) noexcept {
  arguments = {
      reinterpret_cast<std::uintptr_t>(device_context),
      reinterpret_cast<std::uintptr_t>(bitmap_info), usage,
      reinterpret_cast<std::uintptr_t>(bits),
      reinterpret_cast<std::uintptr_t>(section), offset};
  return reinterpret_cast<void*>(callback_result);
}

}  // namespace

int main() {
  using namespace caocao::native;
  const auto previous_set = get_set_dib_color_table_entry();
  const auto previous_create = get_create_dib_section_entry();
  if (previous_set == nullptr || previous_create == nullptr) return 1;

  set_set_dib_color_table_entry(&capture_set_dib);
  callback_result = 0x12345678U;
  const auto set_result = set_dib_color_table_47f402(
      reinterpret_cast<void*>(0x11111111U), 3U, 7U,
      reinterpret_cast<void*>(0x22222222U));
  if (set_result != 0x12345678U) return 2;
  if (arguments[0] != 0x11111111U || arguments[1] != 3U ||
      arguments[2] != 7U || arguments[3] != 0x22222222U) return 3;

  set_create_dib_section_entry(&capture_create_dib);
  callback_result = 0x87654321U;
  const auto create_result = create_dib_section_47f3cc(
      reinterpret_cast<void*>(0x33333333U),
      reinterpret_cast<const void*>(0x44444444U),
      reinterpret_cast<void**>(0x55555555U));
  if (reinterpret_cast<std::uintptr_t>(create_result) != 0x87654321U) return 4;
  if (arguments[0] != 0x33333333U || arguments[1] != 0x44444444U ||
      arguments[2] != 0U || arguments[3] != 0x55555555U ||
      arguments[4] != 0U || arguments[5] != 0U) return 5;

  set_set_dib_color_table_entry(previous_set);
  set_create_dib_section_entry(previous_create);
  return 0;
}
