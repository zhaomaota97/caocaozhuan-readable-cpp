#include <caocao/native/win32_image_wrappers.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace {

std::array<std::uintptr_t, 9> arguments{};
std::uintptr_t callback_result = 0;

std::uint32_t __stdcall capture_set_dib(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept {
  arguments = {reinterpret_cast<std::uintptr_t>(device_context), first, count,
               reinterpret_cast<std::uintptr_t>(colors), 0, 0, 0, 0, 0};
  return static_cast<std::uint32_t>(callback_result);
}

void* __stdcall capture_create_dib(
    void* device_context, const void* bitmap_info, std::uint32_t usage,
    void** bits, void* section, std::uint32_t offset) noexcept {
  arguments = {reinterpret_cast<std::uintptr_t>(device_context),
               reinterpret_cast<std::uintptr_t>(bitmap_info), usage,
               reinterpret_cast<std::uintptr_t>(bits),
               reinterpret_cast<std::uintptr_t>(section), offset, 0, 0, 0};
  return reinterpret_cast<void*>(callback_result);
}

std::array<std::uint8_t, 24> get_object_output{};
std::uint32_t callback_bits = 0;

std::int32_t __stdcall capture_get_object(
    void* object, std::int32_t size, void* output) noexcept {
  arguments = {
      reinterpret_cast<std::uintptr_t>(object),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(size)),
      reinterpret_cast<std::uintptr_t>(output), 0, 0, 0, 0, 0, 0};
  auto* bytes = static_cast<std::uint8_t*>(output);
  for (std::size_t index = 0; index < get_object_output.size(); ++index) {
    bytes[index] = static_cast<std::uint8_t>(0xA0U + index);
  }
  std::memcpy(bytes + 20, &callback_bits, sizeof(callback_bits));
  return static_cast<std::int32_t>(callback_result);
}

std::int32_t __stdcall capture_bitblt(
    void* destination, std::int32_t destination_x, std::int32_t destination_y,
    std::int32_t width, std::int32_t height, void* source,
    std::int32_t source_x, std::int32_t source_y,
    std::uint32_t operation) noexcept {
  arguments = {
      reinterpret_cast<std::uintptr_t>(destination),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(destination_x)),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(destination_y)),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(width)),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(height)),
      reinterpret_cast<std::uintptr_t>(source),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(source_x)),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(source_y)),
      operation};
  return static_cast<std::int32_t>(callback_result);
}

}  // namespace

int main() {
  using namespace caocao::native;
  const auto previous_set = get_set_dib_color_table_entry();
  const auto previous_create = get_create_dib_section_entry();
  const auto previous_get_object = get_get_object_entry();
  const auto previous_bitblt = get_bitblt_entry();
  if (previous_set == nullptr || previous_create == nullptr ||
      previous_get_object == nullptr || previous_bitblt == nullptr) return 1;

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

  set_get_object_entry(&capture_get_object);
  callback_bits = 0x89ABCDEFU;
  callback_result = 0U;
  const auto bits = get_object_bits_47f3e6(
      reinterpret_cast<void*>(0x66666666U));
  if (reinterpret_cast<std::uintptr_t>(bits) != 0x89ABCDEFU) return 6;
  if (arguments[0] != 0x66666666U || arguments[1] != 24U ||
      arguments[2] == 0U) return 7;
  callback_result = 1U;
  const auto bits_after_success = get_object_bits_47f3e6(
      reinterpret_cast<void*>(0x77777777U));
  if (reinterpret_cast<std::uintptr_t>(bits_after_success) != 0x89ABCDEFU) {
    return 8;
  }

  set_bitblt_entry(&capture_bitblt);
  callback_result = 0x12345679U;
  const auto bitblt_result = bitblt_copy_47f41b(
      reinterpret_cast<void*>(0x10101010U), 0x20202020, 0x30303030,
      0x40404040, 0x50505050, reinterpret_cast<void*>(0x60606060),
      0x70707070, 0x80808080);
  if (static_cast<std::uint32_t>(bitblt_result) != 0x12345679U) return 9;
  const std::array<std::uintptr_t, 9> expected = {
      0x10101010U, 0x20202020U, 0x30303030U, 0x40404040U, 0x50505050U,
      0x60606060U, 0x70707070U, 0x80808080U, 0x00CC0020U};
  if (arguments != expected) return 10;

  set_set_dib_color_table_entry(previous_set);
  set_create_dib_section_entry(previous_create);
  set_get_object_entry(previous_get_object);
  set_bitblt_entry(previous_bitblt);
  return 0;
}
