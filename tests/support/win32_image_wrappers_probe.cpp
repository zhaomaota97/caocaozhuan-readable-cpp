#include <caocao/native/win32_image_wrappers.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

namespace {

std::array<std::uintptr_t, 9> captured{};
std::uintptr_t callback_result = 0;
std::uint32_t call_count = 0;
std::uint32_t callback_bits = 0;
std::int32_t callback_width = 0;
std::int32_t callback_height = 0;

std::uint32_t __stdcall capture_set_dib(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept {
  captured = {reinterpret_cast<std::uintptr_t>(device_context), first, count,
              reinterpret_cast<std::uintptr_t>(colors), 0, 0, 0, 0, 0};
  ++call_count;
  return static_cast<std::uint32_t>(callback_result);
}

void* __stdcall capture_create_dib(
    void* device_context, const void* bitmap_info, std::uint32_t usage,
    void** bits, void* section, std::uint32_t offset) noexcept {
  captured = {reinterpret_cast<std::uintptr_t>(device_context),
              reinterpret_cast<std::uintptr_t>(bitmap_info), usage,
              reinterpret_cast<std::uintptr_t>(bits),
              reinterpret_cast<std::uintptr_t>(section), offset, 0, 0, 0};
  ++call_count;
  return reinterpret_cast<void*>(callback_result);
}

std::int32_t __stdcall capture_get_object(
    void* object, std::int32_t size, void* output) noexcept {
  captured = {
      reinterpret_cast<std::uintptr_t>(object),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(size)),
      reinterpret_cast<std::uintptr_t>(output), 0, 0, 0, 0, 0, 0};
  auto* bytes = static_cast<std::uint8_t*>(output);
  for (std::size_t index = 0; index < 24; ++index) {
    bytes[index] = static_cast<std::uint8_t>(0xA0U + index);
  }
  std::memcpy(bytes + 20, &callback_bits, sizeof(callback_bits));
  ++call_count;
  return static_cast<std::int32_t>(callback_result);
}

std::int32_t __stdcall capture_bitblt(
    void* destination, std::int32_t destination_x, std::int32_t destination_y,
    std::int32_t width, std::int32_t height, void* source,
    std::int32_t source_x, std::int32_t source_y,
    std::uint32_t operation) noexcept {
  captured = {
      reinterpret_cast<std::uintptr_t>(destination),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(destination_x)),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(destination_y)),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(width)),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(height)),
      reinterpret_cast<std::uintptr_t>(source),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(source_x)),
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(source_y)),
      operation};
  ++call_count;
  return static_cast<std::int32_t>(callback_result);
}

std::int32_t __stdcall capture_image_list_destroy(void* image_list) noexcept {
  captured = {reinterpret_cast<std::uintptr_t>(image_list), 0, 0, 0, 0, 0,
              0, 0, 0};
  ++call_count;
  return static_cast<std::int32_t>(callback_result);
}

void* __stdcall capture_image_list_get_icon(
    void* image_list, std::int32_t index, std::uint32_t flags) noexcept {
  captured = {reinterpret_cast<std::uintptr_t>(image_list),
              static_cast<std::uintptr_t>(static_cast<std::uint32_t>(index)),
              flags, 0, 0, 0, 0, 0, 0};
  ++call_count;
  return reinterpret_cast<void*>(callback_result);
}

std::int32_t __stdcall capture_image_list_draw(
    void* image_list, std::int32_t index, void* device_context,
    std::int32_t x, std::int32_t y, std::uint32_t flags) noexcept {
  captured = {reinterpret_cast<std::uintptr_t>(image_list),
              static_cast<std::uintptr_t>(static_cast<std::uint32_t>(index)),
              reinterpret_cast<std::uintptr_t>(device_context),
              static_cast<std::uintptr_t>(static_cast<std::uint32_t>(x)),
              static_cast<std::uintptr_t>(static_cast<std::uint32_t>(y)),
              flags, 0, 0, 0};
  ++call_count;
  return static_cast<std::int32_t>(callback_result);
}

std::int32_t __stdcall capture_image_list_get_icon_size(
    void* image_list, std::int32_t* width, std::int32_t* height) noexcept {
  captured = {reinterpret_cast<std::uintptr_t>(image_list), 0, 0, 0, 0, 0,
              0, 0, 0};
  *width = callback_width;
  *height = callback_height;
  ++call_count;
  return static_cast<std::int32_t>(callback_result);
}

std::int32_t __stdcall capture_delete_object(void* object) noexcept {
  captured = {reinterpret_cast<std::uintptr_t>(object), 0, 0, 0, 0, 0,
              0, 0, 0};
  ++call_count;
  return static_cast<std::int32_t>(callback_result);
}

std::int32_t __stdcall capture_pointer_check(
    const void* pointer, std::uintptr_t size) noexcept {
  captured = {reinterpret_cast<std::uintptr_t>(pointer), size, 0, 0, 0, 0,
              0, 0, 0};
  ++call_count;
  return static_cast<std::int32_t>(callback_result);
}

std::int32_t __stdcall capture_code_pointer_check(
    const void* pointer) noexcept {
  captured = {reinterpret_cast<std::uintptr_t>(pointer), 0, 0, 0, 0, 0,
              0, 0, 0};
  ++call_count;
  return static_cast<std::int32_t>(callback_result);
}

std::uint32_t __cdecl capture_cd_audio(void* device) noexcept {
  captured = {reinterpret_cast<std::uintptr_t>(device), 0, 0, 0, 0, 0,
              0, 0, 0};
  ++call_count;
  return static_cast<std::uint32_t>(callback_result);
}

std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

void print_hex(std::uint32_t value) {
  std::cout << std::hex << std::nouppercase << std::setfill('0')
            << std::setw(8) << value << std::dec;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  const auto previous_set = caocao::native::get_set_dib_color_table_entry();
  const auto previous_create = caocao::native::get_create_dib_section_entry();
  const auto previous_get_object = caocao::native::get_get_object_entry();
  const auto previous_bitblt = caocao::native::get_bitblt_entry();
  const auto previous_image_list_destroy =
      caocao::native::get_image_list_destroy_entry();
  const auto previous_image_list_get_icon =
      caocao::native::get_image_list_get_icon_entry();
  const auto previous_image_list_draw =
      caocao::native::get_image_list_draw_entry();
  const auto previous_image_list_get_icon_size =
      caocao::native::get_image_list_get_icon_size_entry();
  const auto previous_delete_object =
      caocao::native::get_delete_object_entry();
  const auto previous_bad_read =
      caocao::native::get_is_bad_read_ptr_entry();
  const auto previous_bad_write =
      caocao::native::get_is_bad_write_ptr_entry();
  const auto previous_bad_code =
      caocao::native::get_is_bad_code_ptr_entry();
  const auto previous_cd_pause = caocao::native::get_cd_audio_pause_entry();
  const auto previous_cd_resume = caocao::native::get_cd_audio_resume_entry();
  const auto previous_cd_is_playing =
      caocao::native::get_cd_audio_is_playing_entry();
  const auto previous_cd_num_tracks =
      caocao::native::get_cd_audio_get_num_tracks_entry();
  caocao::native::set_set_dib_color_table_entry(&capture_set_dib);
  caocao::native::set_create_dib_section_entry(&capture_create_dib);
  caocao::native::set_get_object_entry(&capture_get_object);
  caocao::native::set_bitblt_entry(&capture_bitblt);
  caocao::native::set_image_list_destroy_entry(&capture_image_list_destroy);
  caocao::native::set_image_list_get_icon_entry(&capture_image_list_get_icon);
  caocao::native::set_image_list_draw_entry(&capture_image_list_draw);
  caocao::native::set_image_list_get_icon_size_entry(
      &capture_image_list_get_icon_size);
  caocao::native::set_delete_object_entry(&capture_delete_object);
  caocao::native::set_is_bad_read_ptr_entry(&capture_pointer_check);
  caocao::native::set_is_bad_write_ptr_entry(&capture_pointer_check);
  caocao::native::set_is_bad_code_ptr_entry(&capture_code_pointer_check);
  caocao::native::set_cd_audio_pause_entry(&capture_cd_audio);
  caocao::native::set_cd_audio_resume_entry(&capture_cd_audio);
  caocao::native::set_cd_audio_is_playing_entry(&capture_cd_audio);
  caocao::native::set_cd_audio_get_num_tracks_entry(&capture_cd_audio);

  std::string name;
  std::string function;
  std::array<std::string, 9> fields{};
  std::string header;
  if (!std::getline(stream, header)) return 4;
  while (stream >> name >> function) {
    for (auto& field : fields) if (!(stream >> field)) return 5;
    std::array<std::uintptr_t, 8> arguments{};
    for (std::size_t index = 0; index < arguments.size(); ++index) {
      arguments[index] = parse_hex(fields[index]);
    }
    callback_result = parse_hex(fields[8]);
    callback_bits = static_cast<std::uint32_t>(arguments[1]);
    callback_width = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(arguments[1]));
    callback_height = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(arguments[2]));
    captured = {};
    call_count = 0;
    const auto address = parse_hex(function);
    std::uintptr_t result = 0;
    if (address == 0x0047f402U) {
      result = caocao::native::set_dib_color_table_47f402(
          reinterpret_cast<void*>(arguments[0]),
          static_cast<std::uint32_t>(arguments[1]),
          static_cast<std::uint32_t>(arguments[2]),
          reinterpret_cast<void*>(arguments[3]));
    } else if (address == 0x0047f3ccU) {
      result = reinterpret_cast<std::uintptr_t>(
          caocao::native::create_dib_section_47f3cc(
              reinterpret_cast<void*>(arguments[0]),
              reinterpret_cast<const void*>(arguments[1]),
              reinterpret_cast<void**>(arguments[3])));
    } else if (address == 0x0047f3e6U) {
      std::array<std::uint8_t, 24> bitmap{};
      result = reinterpret_cast<std::uintptr_t>(
          caocao::native::get_object_bits_47f3e6(
              reinterpret_cast<void*>(arguments[0]), bitmap.data()));
    } else if (address == 0x0047f41bU) {
      result = static_cast<std::uintptr_t>(caocao::native::bitblt_copy_47f41b(
          reinterpret_cast<void*>(arguments[0]),
          static_cast<std::int32_t>(arguments[1]),
          static_cast<std::int32_t>(arguments[2]),
          static_cast<std::int32_t>(arguments[3]),
          static_cast<std::int32_t>(arguments[4]),
          reinterpret_cast<void*>(arguments[5]),
          static_cast<std::int32_t>(arguments[6]),
          static_cast<std::int32_t>(arguments[7])));
    } else if (address == 0x0040b17fU ||
               address == 0x0040b80cU) {
      std::array<std::uintptr_t, 2> holder = {
          arguments[0], arguments[1]};
      if (address == 0x0040b17fU) {
        result = caocao::native::destroy_image_list_40b17f(holder.data());
        if (call_count == 0U) result = 0xFFFFFFFFU;
      } else {
        result = reinterpret_cast<std::uintptr_t>(
            caocao::native::image_list_icon_40b80c(holder.data()));
      }
    } else if (address == 0x0040b38bU) {
      std::array<std::uintptr_t, 2> holder = {arguments[0], 0U};
      caocao::native::image_list_get_icon_40b38b(
          holder.data(), nullptr, static_cast<std::int32_t>(arguments[1]),
          static_cast<std::uint32_t>(arguments[2]));
      result = 0U;
    } else if (address == 0x0040b75fU) {
      std::array<std::uintptr_t, 2> holder = {
          arguments[0], arguments[1]};
      caocao::native::image_list_draw_40b75f(
          holder.data(), nullptr, reinterpret_cast<void*>(arguments[2]),
          static_cast<std::int32_t>(arguments[3]),
          static_cast<std::int32_t>(arguments[4]));
      result = 0U;
    } else if (address == 0x0040b78dU || address == 0x0040b7bcU) {
      std::array<std::uintptr_t, 1> holder = {arguments[0]};
      result = address == 0x0040b78dU
                   ? static_cast<std::uintptr_t>(
                         caocao::native::image_list_width_40b78d(holder.data()))
                   : static_cast<std::uintptr_t>(
                         caocao::native::image_list_height_40b7bc(holder.data()));
    } else if (address == 0x0040b7ebU) {
      std::array<std::uintptr_t, 1> holder = {arguments[0]};
      std::int32_t width = static_cast<std::int32_t>(
          static_cast<std::uint32_t>(arguments[1]));
      std::int32_t height = static_cast<std::int32_t>(
          static_cast<std::uint32_t>(arguments[2]));
      caocao::native::image_list_size_40b7eb(
          holder.data(), nullptr, &width, &height);
      captured[1] = static_cast<std::uintptr_t>(
          static_cast<std::uint32_t>(width));
      captured[2] = static_cast<std::uintptr_t>(
          static_cast<std::uint32_t>(height));
      result = 0U;
    } else if (address == 0x0040b518U || address == 0x0040b8e0U) {
      std::array<std::uintptr_t, 1> holder = {arguments[0]};
      if (address == 0x0040b518U) {
        caocao::native::delete_palette_object_40b518(holder.data());
      } else {
        caocao::native::delete_palette_object_40b8e0(holder.data());
      }
      captured[1] = holder[0];
      result = 0U;
    } else if (address == 0x00483e20U) {
      result = static_cast<std::uintptr_t>(caocao::native::is_readable_483e20(
          reinterpret_cast<const void*>(arguments[0]), arguments[1]));
    } else if (address == 0x00483e40U) {
      result = static_cast<std::uintptr_t>(caocao::native::is_writable_483e40(
          reinterpret_cast<const void*>(arguments[0]), arguments[1]));
    } else if (address == 0x00483e60U) {
      result = static_cast<std::uintptr_t>(
          caocao::native::is_executable_483e60(
              reinterpret_cast<const void*>(arguments[0])));
    } else if (address == 0x004744fbU || address == 0x00474516U ||
               address == 0x00474531U || address == 0x00474596U) {
      std::array<std::uintptr_t, 2> holder = {0U, arguments[1]};
      if (address == 0x004744fbU) {
        result = caocao::native::cd_audio_pause_4744fb(holder.data());
      } else if (address == 0x00474516U) {
        result = caocao::native::cd_audio_resume_474516(holder.data());
      } else if (address == 0x00474531U) {
        result = caocao::native::cd_audio_is_playing_474531(holder.data());
      } else {
        result = caocao::native::cd_audio_get_num_tracks_474596(
            holder.data());
      }
    } else {
      return 6;
    }
    std::array<std::uintptr_t, 9> expected{};
    for (std::size_t index = 0; index < arguments.size(); ++index) {
      expected[index] = arguments[index];
    }
    std::size_t compared = 0;
    if (address == 0x0047f402U) {
      compared = 4U;
    } else if (address == 0x0047f3ccU) {
      compared = 6U;
    } else if (address == 0x0047f3e6U) {
      compared = 2U;
      expected[1] = 0x18U;
    } else if (address == 0x0047f41bU) {
      compared = 9U;
      expected[8] = 0x00CC0020U;
    } else if (address == 0x0040b17fU) {
      compared = 1U;
    } else if (address == 0x0040b80cU) {
      compared = 3U;
      expected[2] = 0U;
    } else if (address == 0x0040b38bU) {
      compared = 3U;
    } else if (address == 0x0040b75fU) {
      compared = 6U;
      expected[5] = 0U;
    } else if (address == 0x0040b78dU || address == 0x0040b7bcU) {
      compared = 1U;
    } else if (address == 0x0040b7ebU) {
      compared = 3U;
    } else if (address == 0x0040b518U || address == 0x0040b8e0U) {
      compared = 2U;
      expected[1] = 0U;
    } else if (address == 0x00483e20U || address == 0x00483e40U) {
      compared = 2U;
    } else if (address == 0x00483e60U) {
      compared = 1U;
    } else if (address == 0x004744fbU || address == 0x00474516U ||
               address == 0x00474531U || address == 0x00474596U) {
      compared = 1U;
      expected[0] = arguments[1];
    }
    std::uint32_t matches = 0;
    for (std::size_t index = 0; index < compared; ++index) {
      if (captured[index] == expected[index]) matches |= 1U << index;
    }
    std::cout << "name=" << name << " calls=" << call_count << " args=";
    for (std::size_t index = 0; index < compared; ++index) {
      if (index != 0) std::cout << ',';
      print_hex(static_cast<std::uint32_t>(captured[index]));
    }
    std::cout << " matches=";
    print_hex(matches);
    std::cout << " result=";
    print_hex(static_cast<std::uint32_t>(result));
    std::cout << '\n';
  }
  caocao::native::set_set_dib_color_table_entry(previous_set);
  caocao::native::set_create_dib_section_entry(previous_create);
  caocao::native::set_get_object_entry(previous_get_object);
  caocao::native::set_bitblt_entry(previous_bitblt);
  caocao::native::set_image_list_destroy_entry(previous_image_list_destroy);
  caocao::native::set_image_list_get_icon_entry(previous_image_list_get_icon);
  caocao::native::set_image_list_draw_entry(previous_image_list_draw);
  caocao::native::set_image_list_get_icon_size_entry(
      previous_image_list_get_icon_size);
  caocao::native::set_delete_object_entry(previous_delete_object);
  caocao::native::set_is_bad_read_ptr_entry(previous_bad_read);
  caocao::native::set_is_bad_write_ptr_entry(previous_bad_write);
  caocao::native::set_is_bad_code_ptr_entry(previous_bad_code);
  caocao::native::set_cd_audio_pause_entry(previous_cd_pause);
  caocao::native::set_cd_audio_resume_entry(previous_cd_resume);
  caocao::native::set_cd_audio_is_playing_entry(previous_cd_is_playing);
  caocao::native::set_cd_audio_get_num_tracks_entry(previous_cd_num_tracks);
  return 0;
}
