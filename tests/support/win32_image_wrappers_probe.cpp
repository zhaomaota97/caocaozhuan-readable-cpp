#include <caocao/native/win32_image_wrappers.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

namespace {

std::array<std::uintptr_t, 6> captured{};
std::uintptr_t callback_result = 0;
std::uint32_t call_count = 0;

std::uint32_t __stdcall capture_set_dib(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept {
  captured = {reinterpret_cast<std::uintptr_t>(device_context), first, count,
              reinterpret_cast<std::uintptr_t>(colors), 0, 0};
  ++call_count;
  return static_cast<std::uint32_t>(callback_result);
}

void* __stdcall capture_create_dib(
    void* device_context, const void* bitmap_info, std::uint32_t usage,
    void** bits, void* section, std::uint32_t offset) noexcept {
  captured = {reinterpret_cast<std::uintptr_t>(device_context),
              reinterpret_cast<std::uintptr_t>(bitmap_info), usage,
              reinterpret_cast<std::uintptr_t>(bits),
              reinterpret_cast<std::uintptr_t>(section), offset};
  ++call_count;
  return reinterpret_cast<void*>(callback_result);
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
  caocao::native::set_set_dib_color_table_entry(&capture_set_dib);
  caocao::native::set_create_dib_section_entry(&capture_create_dib);

  std::string name;
  std::string function;
  std::array<std::string, 7> fields{};
  std::string header;
  if (!std::getline(stream, header)) return 4;
  while (stream >> name >> function) {
    for (auto& field : fields) if (!(stream >> field)) return 5;
    std::array<std::uintptr_t, 6> arguments{};
    for (std::size_t index = 0; index < arguments.size(); ++index) {
      arguments[index] = parse_hex(fields[index]);
    }
    callback_result = parse_hex(fields[6]);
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
    } else {
      return 6;
    }
    const std::size_t compared = address == 0x0047f402U ? 4U : 6U;
    std::uint32_t matches = 0;
    for (std::size_t index = 0; index < compared; ++index) {
      if (captured[index] == arguments[index]) matches |= 1U << index;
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
  return 0;
}
