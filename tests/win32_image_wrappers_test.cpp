#include <caocao/native/win32_image_wrappers.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace {

std::array<std::uintptr_t, 9> arguments{};
std::uintptr_t callback_result = 0;
std::uint32_t callback_calls = 0;
std::int32_t callback_width = 0;
std::int32_t callback_height = 0;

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

std::int32_t __stdcall capture_image_list_destroy(void* image_list) noexcept {
  arguments = {reinterpret_cast<std::uintptr_t>(image_list), 0, 0, 0, 0, 0,
               0, 0, 0};
  ++callback_calls;
  return static_cast<std::int32_t>(callback_result);
}

void* __stdcall capture_image_list_get_icon(
    void* image_list, std::int32_t index, std::uint32_t flags) noexcept {
  arguments = {reinterpret_cast<std::uintptr_t>(image_list),
               static_cast<std::uintptr_t>(static_cast<std::uint32_t>(index)),
               flags, 0, 0, 0, 0, 0, 0};
  ++callback_calls;
  return reinterpret_cast<void*>(callback_result);
}

std::int32_t __stdcall capture_image_list_draw(
    void* image_list, std::int32_t index, void* device_context,
    std::int32_t x, std::int32_t y, std::uint32_t flags) noexcept {
  arguments = {reinterpret_cast<std::uintptr_t>(image_list),
               static_cast<std::uintptr_t>(static_cast<std::uint32_t>(index)),
               reinterpret_cast<std::uintptr_t>(device_context),
               static_cast<std::uintptr_t>(static_cast<std::uint32_t>(x)),
               static_cast<std::uintptr_t>(static_cast<std::uint32_t>(y)),
               flags, 0, 0, 0};
  ++callback_calls;
  return static_cast<std::int32_t>(callback_result);
}

std::int32_t __stdcall capture_image_list_get_icon_size(
    void* image_list, std::int32_t* width, std::int32_t* height) noexcept {
  arguments = {reinterpret_cast<std::uintptr_t>(image_list),
               reinterpret_cast<std::uintptr_t>(width),
               reinterpret_cast<std::uintptr_t>(height), 0, 0, 0, 0, 0, 0};
  *width = callback_width;
  *height = callback_height;
  ++callback_calls;
  return static_cast<std::int32_t>(callback_result);
}

std::int32_t __stdcall capture_delete_object(void* object) noexcept {
  arguments = {reinterpret_cast<std::uintptr_t>(object), 0, 0, 0, 0, 0,
               0, 0, 0};
  ++callback_calls;
  return static_cast<std::int32_t>(callback_result);
}

std::int32_t __stdcall capture_pointer_check(
    const void* pointer, std::uintptr_t size) noexcept {
  arguments = {reinterpret_cast<std::uintptr_t>(pointer), size, 0, 0, 0, 0,
               0, 0, 0};
  ++callback_calls;
  return static_cast<std::int32_t>(callback_result);
}

std::int32_t __stdcall capture_code_pointer_check(
    const void* pointer) noexcept {
  arguments = {reinterpret_cast<std::uintptr_t>(pointer), 0, 0, 0, 0, 0,
               0, 0, 0};
  ++callback_calls;
  return static_cast<std::int32_t>(callback_result);
}

std::uint32_t __cdecl capture_cd_audio(void* device) noexcept {
  arguments = {reinterpret_cast<std::uintptr_t>(device), 0, 0, 0, 0, 0,
               0, 0, 0};
  ++callback_calls;
  return static_cast<std::uint32_t>(callback_result);
}

}  // namespace

int main() {
  using namespace caocao::native;
  const auto previous_set = get_set_dib_color_table_entry();
  const auto previous_create = get_create_dib_section_entry();
  const auto previous_get_object = get_get_object_entry();
  const auto previous_bitblt = get_bitblt_entry();
  const auto previous_image_list_destroy = get_image_list_destroy_entry();
  const auto previous_image_list_get_icon = get_image_list_get_icon_entry();
  const auto previous_image_list_draw = get_image_list_draw_entry();
  const auto previous_image_list_get_icon_size =
      get_image_list_get_icon_size_entry();
  const auto previous_delete_object = get_delete_object_entry();
  const auto previous_bad_read = get_is_bad_read_ptr_entry();
  const auto previous_bad_write = get_is_bad_write_ptr_entry();
  const auto previous_bad_code = get_is_bad_code_ptr_entry();
  const auto previous_cd_pause = get_cd_audio_pause_entry();
  const auto previous_cd_resume = get_cd_audio_resume_entry();
  const auto previous_cd_is_playing = get_cd_audio_is_playing_entry();
  const auto previous_cd_num_tracks = get_cd_audio_get_num_tracks_entry();
  if (previous_set == nullptr || previous_create == nullptr ||
      previous_get_object == nullptr || previous_bitblt == nullptr ||
      previous_image_list_destroy == nullptr ||
      previous_image_list_get_icon == nullptr ||
      previous_image_list_draw == nullptr ||
      previous_image_list_get_icon_size == nullptr ||
      previous_delete_object == nullptr || previous_bad_read == nullptr ||
      previous_bad_write == nullptr || previous_bad_code == nullptr ||
      previous_cd_pause == nullptr || previous_cd_resume == nullptr ||
      previous_cd_is_playing == nullptr ||
      previous_cd_num_tracks == nullptr) return 1;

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
  std::array<std::uint8_t, 24> bitmap{};
  const auto bits = get_object_bits_47f3e6(
      reinterpret_cast<void*>(0x66666666U), bitmap.data());
  if (reinterpret_cast<std::uintptr_t>(bits) != 0x89ABCDEFU) return 6;
  if (arguments[0] != 0x66666666U || arguments[1] != 24U ||
      arguments[2] == 0U) return 7;
  callback_result = 1U;
  std::array<std::uint8_t, 24> bitmap_after_success{};
  const auto bits_after_success = get_object_bits_47f3e6(
      reinterpret_cast<void*>(0x77777777U), bitmap_after_success.data());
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

  set_image_list_destroy_entry(&capture_image_list_destroy);
  set_image_list_get_icon_entry(&capture_image_list_get_icon);
  set_image_list_draw_entry(&capture_image_list_draw);
  set_image_list_get_icon_size_entry(&capture_image_list_get_icon_size);
  set_delete_object_entry(&capture_delete_object);
  set_is_bad_read_ptr_entry(&capture_pointer_check);
  set_is_bad_write_ptr_entry(&capture_pointer_check);
  set_is_bad_code_ptr_entry(&capture_code_pointer_check);

  std::array<std::uintptr_t, 2> image_list_holder = {0U, 0x12345678U};
  callback_calls = 0;
  const auto empty_result = destroy_image_list_40b17f(image_list_holder.data());
  if (empty_result != reinterpret_cast<std::uintptr_t>(image_list_holder.data()) ||
      callback_calls != 0U) return 11;

  image_list_holder[0] = 0x99999999U;
  callback_result = 1U;
  const auto destroy_result = destroy_image_list_40b17f(
      image_list_holder.data());
  if (destroy_result != 1U || callback_calls != 1U ||
      arguments[0] != 0x99999999U) return 12;

  callback_result = 0xBBBBBBBBU;
  const auto icon = image_list_icon_40b80c(image_list_holder.data());
  if (reinterpret_cast<std::uintptr_t>(icon) != 0xBBBBBBBBU ||
      callback_calls != 2U || arguments[0] != 0x99999999U ||
      arguments[1] != 0x12345678U || arguments[2] != 0U) return 13;

  callback_result = 0xCCCCCCCCU;
  image_list_get_icon_40b38b(image_list_holder.data(), nullptr, 0x10203040,
                             0x55667788U);
  if (callback_calls != 3U || arguments[0] != 0x99999999U ||
      arguments[1] != 0x10203040U || arguments[2] != 0x55667788U) return 14;

  callback_result = 0x12345679U;
  image_list_draw_40b75f(image_list_holder.data(), nullptr,
                         reinterpret_cast<void*>(0x11112222U), -7, 13);
  if (callback_calls != 4U || arguments[0] != 0x99999999U ||
      arguments[1] != 0x12345678U || arguments[2] != 0x11112222U ||
      static_cast<std::int32_t>(arguments[3]) != -7 ||
      arguments[4] != 13U || arguments[5] != 0U) return 15;

  callback_result = 1U;
  callback_width = 0x33334444;
  callback_height = 0x55556666;
  if (image_list_width_40b78d(image_list_holder.data()) != 0x33334444) {
    return 16;
  }
  if (image_list_height_40b7bc(image_list_holder.data()) != 0x55556666) {
    return 17;
  }
  callback_result = 0U;
  if (image_list_width_40b78d(image_list_holder.data()) != 0 ||
      image_list_height_40b7bc(image_list_holder.data()) != 0) return 18;

  callback_result = 1U;
  std::int32_t width = 0;
  std::int32_t height = 0;
  image_list_size_40b7eb(
      image_list_holder.data(), nullptr, &width, &height);
  if (width != 0x33334444 || height != 0x55556666) return 19;

  std::array<std::uintptr_t, 1> palette_holder = {0x77778888U};
  callback_result = 0x24681357U;
  delete_palette_object_40b518(palette_holder.data());
  if (palette_holder[0] != 0U || arguments[0] != 0x77778888U) return 20;
  palette_holder[0] = 0x9999AAAAU;
  delete_palette_object_40b8e0(palette_holder.data());
  if (palette_holder[0] != 0U || arguments[0] != 0x9999AAAAU) return 21;
  const auto calls_before_empty = callback_calls;
  delete_palette_object_40b518(palette_holder.data());
  if (callback_calls != calls_before_empty) return 22;

  const auto calls_before_pointer_checks = callback_calls;
  callback_result = 0U;
  if (is_readable_483e20(reinterpret_cast<void*>(0x11111111U), 0x22222222U) != 1 ||
      callback_calls != calls_before_pointer_checks + 1U ||
      arguments[0] != 0x11111111U ||
      arguments[1] != 0x22222222U) return 23;
  callback_result = 1U;
  if (is_writable_483e40(reinterpret_cast<void*>(0x33333333U), 0x44444444U) != 0 ||
      callback_calls != calls_before_pointer_checks + 2U ||
      arguments[0] != 0x33333333U ||
      arguments[1] != 0x44444444U) return 24;
  callback_result = 0U;
  if (is_executable_483e60(reinterpret_cast<void*>(0x55555555U)) != 1 ||
      arguments[0] != 0x55555555U) return 25;

  set_cd_audio_pause_entry(&capture_cd_audio);
  set_cd_audio_resume_entry(&capture_cd_audio);
  set_cd_audio_is_playing_entry(&capture_cd_audio);
  set_cd_audio_get_num_tracks_entry(&capture_cd_audio);
  image_list_holder[1] = 0xABCDEF01U;
  callback_result = 0x10203040U;
  if (cd_audio_pause_4744fb(image_list_holder.data()) != 0x10203040U ||
      arguments[0] != 0xABCDEF01U) return 26;
  callback_result = 0x50607080U;
  if (cd_audio_resume_474516(image_list_holder.data()) != 0x50607080U ||
      arguments[0] != 0xABCDEF01U) return 27;
  callback_result = 0x90A0B0C0U;
  if (cd_audio_is_playing_474531(image_list_holder.data()) != 0x90A0B0C0U ||
      arguments[0] != 0xABCDEF01U) return 28;
  callback_result = 0xD0E0F001U;
  if (cd_audio_get_num_tracks_474596(image_list_holder.data()) != 0xD0E0F001U ||
      arguments[0] != 0xABCDEF01U) return 29;

  set_set_dib_color_table_entry(previous_set);
  set_create_dib_section_entry(previous_create);
  set_get_object_entry(previous_get_object);
  set_bitblt_entry(previous_bitblt);
  set_image_list_destroy_entry(previous_image_list_destroy);
  set_image_list_get_icon_entry(previous_image_list_get_icon);
  set_image_list_draw_entry(previous_image_list_draw);
  set_image_list_get_icon_size_entry(previous_image_list_get_icon_size);
  set_delete_object_entry(previous_delete_object);
  set_is_bad_read_ptr_entry(previous_bad_read);
  set_is_bad_write_ptr_entry(previous_bad_write);
  set_is_bad_code_ptr_entry(previous_bad_code);
  set_cd_audio_pause_entry(previous_cd_pause);
  set_cd_audio_resume_entry(previous_cd_resume);
  set_cd_audio_is_playing_entry(previous_cd_is_playing);
  set_cd_audio_get_num_tracks_entry(previous_cd_num_tracks);
  return 0;
}
