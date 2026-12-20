#include <caocao/native/game_globals.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint32_t update_mode;
  std::uint32_t copy_disabled;
  std::uint32_t legacy_mode;
  std::uint32_t x;
  std::uint32_t y;
  std::uint32_t width;
  std::uint32_t height;
  std::uint32_t current_index;
  std::uint32_t surface_count;
  std::uint32_t rectangle_x;
  std::uint32_t rectangle_y;
  std::uint32_t rectangle_width;
  std::uint32_t rectangle_height;
  std::uint32_t surface_width;
  std::uint32_t surface_height;
  std::uint32_t source;
  std::uint32_t window;
  std::uint32_t palette;
  std::uint32_t object_bits;
  std::uint32_t realize_result;
};

Vector active;
std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  return static_cast<std::uint32_t>(std::stoull(text, &consumed, 16));
}

std::vector<std::string> events;
alignas(4) std::array<std::uint8_t, 0x10000> scratch_bits{};

std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

std::uint32_t crc32(const std::uint8_t* bytes, std::size_t size) noexcept {
  std::uint32_t crc = 0xffffffffU;
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= bytes[index];
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

std::uint32_t raw(void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

void set_word(std::uint32_t address, std::uint32_t value) noexcept {
  set_differential_global_value(address, value);
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 22> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find(static_cast<char>(9), start);
      const auto length = separator == std::string::npos
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8]),
        parse_hex(fields[9]), parse_hex(fields[10]), parse_hex(fields[11]),
        parse_hex(fields[12]), parse_hex(fields[13]), parse_hex(fields[14]),
        parse_hex(fields[15]), parse_hex(fields[16]), parse_hex(fields[17]),
        parse_hex(fields[18]), parse_hex(fields[19]), parse_hex(fields[20]),
        parse_hex(fields[21])});
  }
  return vectors;
}

std::uint32_t __stdcall mock_get_palette_entries(
    void* palette, std::uint32_t first, std::uint32_t count,
    void* output) noexcept {
  events.push_back("p:" + hex8(raw(palette)) + ":" + hex8(first) + ":" +
                   hex8(count));
  auto* bytes = static_cast<std::uint8_t*>(output);
  for (std::uint32_t index = 0; index < count; ++index) {
    bytes[index * 4] = static_cast<std::uint8_t>(index);
    bytes[index * 4 + 1] = static_cast<std::uint8_t>(index + 0x11U);
    bytes[index * 4 + 2] = static_cast<std::uint8_t>(index + 0x22U);
    bytes[index * 4 + 3] = static_cast<std::uint8_t>(index + 0x33U);
  }
  return count;
}

std::uint32_t __stdcall set_dib_color_table(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(colors);
  events.push_back("d:" + hex8(raw(device_context)) + ":" + hex8(first) + ":" +
                   hex8(count) + ":" + hex8(crc32(bytes, count * 4U)));
  return count;
}

void* __stdcall mock_get_device_context(void* window) noexcept {
  const auto result = active.window ^ 0x01000000U;
  events.push_back("g:" + hex8(raw(window)) + ":" + hex8(result));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

std::int32_t __stdcall mock_release_device_context(
    void* window, void* device_context) noexcept {
  events.push_back("x:" + hex8(raw(window)) + ":" + hex8(raw(device_context)));
  return 1;
}

void* __stdcall mock_select_palette(
    void* device_context, void* palette, std::int32_t background) noexcept {
  events.push_back("s:" + hex8(raw(device_context)) + ":" + hex8(raw(palette)) +
                   ":" + hex8(static_cast<std::uint32_t>(background)));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      active.window ^ 0x02000000U));
}

std::uint32_t __stdcall mock_realize_palette(void* device_context) noexcept {
  events.push_back("r:" + hex8(raw(device_context)));
  return active.realize_result;
}

std::int32_t __stdcall bitblt(
    void* destination, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, void* source, std::int32_t source_x,
    std::int32_t source_y, std::uint32_t operation) noexcept {
  const std::string source_text =
      active.function == 0x0041e68fU ? "bits" : hex8(raw(source));
  events.push_back("b:" + hex8(raw(destination)) + ":" +
                   hex8(static_cast<std::uint32_t>(x)) + ":" +
                   hex8(static_cast<std::uint32_t>(y)) + ":" +
                   hex8(static_cast<std::uint32_t>(width)) + ":" +
                   hex8(static_cast<std::uint32_t>(height)) + ":" +
                   source_text + ":" +
                   hex8(static_cast<std::uint32_t>(source_x)) + ":" +
                   hex8(static_cast<std::uint32_t>(source_y)) + ":" +
                   hex8(operation));
  return 1;
}

std::int32_t __stdcall get_object(
    void*, std::int32_t size, void* output) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(output);
  std::memset(bytes, 0x5a, 24);
  const std::uint32_t bits = active.function == 0x0041e68fU
      ? raw(scratch_bits.data()) : active.object_bits;
  std::memcpy(bytes + 20, &bits, sizeof(bits));
  return size == 24 ? 24 : 0;
}

std::string run_vector(const Vector& vector_value) {
  active = vector_value;
  events.clear();
  set_word(0x004bd044U, active.current_index);
  set_word(0x004bc018U, active.update_mode);
  set_word(0x004bc028U, active.surface_count);
  set_word(0x004bc02cU, active.copy_disabled);
  const std::uint32_t offset = active.current_index * 4U;
  set_word(0x004b7db0U, active.legacy_mode);
  set_word(0x004b7dc8U + offset, active.rectangle_x);
  set_word(0x004b7f58U + offset, active.rectangle_y);
  set_word(0x004b7a90U + offset, active.rectangle_width);
  set_word(0x004b7c20U + offset, active.rectangle_height);
  set_word(0x004b9220U + offset, active.surface_width);
  set_word(0x004b9ae0U + offset, active.surface_height);
  set_word(0x004b9948U + offset, active.source);
  set_word(0x004bbe80U + offset, active.window);
  set_word(0x004b7750U + offset, active.source ^ 0x66000000U);
  set_word(0x004b8bdcU, active.palette);
  set_word(0x004ba21cU, 0);

  if (active.function == 0x0047c883U) {
    add_surface_dirty_rectangle_47c883(
        static_cast<std::int32_t>(active.x), static_cast<std::int32_t>(active.y),
        static_cast<std::int32_t>(active.width),
        static_cast<std::int32_t>(active.height));
  } else if (active.function == 0x0047c966U) {
    blend_surface_rectangle_47c966(
        static_cast<std::int32_t>(active.current_index),
        static_cast<std::int32_t>(active.x), static_cast<std::int32_t>(active.y),
        static_cast<std::int32_t>(active.width),
        static_cast<std::int32_t>(active.height));
  } else if (active.function == 0x0047cae3U) {
    select_surface_draw_base_47cae3(
        static_cast<std::int32_t>(active.current_index));
  } else if (active.function == 0x0041e68fU) {
    refresh_selected_surface_41e68f();
  }

  const auto state = surface_update_snapshot();
  const std::string draw_text = active.function == 0x0041e68fU
      ? "bits" : hex8(state.draw_base_4ba21c);
  std::ostringstream output;
  output << "name=" << active.name
         << " index=" << hex8(state.current_surface_index)
         << " update=" << hex8(state.update_mode_4bc018)
         << " disable=" << hex8(state.copy_disabled_4bc02c)
         << " legacy=" << hex8(state.legacy_palette_mode_4b7db0)
         << " rect="
         << hex8(std::bit_cast<std::uint32_t>(state.rectangle_x_4b7dc8))
         << "," << hex8(std::bit_cast<std::uint32_t>(state.rectangle_y_4b7f58))
         << "," << hex8(std::bit_cast<std::uint32_t>(state.rectangle_width_4b7a90))
         << "," << hex8(std::bit_cast<std::uint32_t>(state.rectangle_height_4b7c20))
         << " draw=" << draw_text << " events=";
  if (events.empty()) {
    output << "none";
  } else {
    for (std::size_t index = 0; index < events.size(); ++index) {
      if (index != 0) output << '|';
      output << events[index];
    }
  }
  return output.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  const auto old_palette_entries = get_get_palette_entries_entry();
  const auto old_set_dib = get_set_dib_color_table_entry();
  const auto old_get_dc = get_get_device_context_entry();
  const auto old_release_dc = get_release_device_context_entry();
  const auto old_select_palette = get_select_palette_entry();
  const auto old_realize_palette = get_realize_palette_entry();
  const auto old_bitblt = get_bitblt_entry();
  const auto old_get_object = get_get_object_entry();
  set_get_palette_entries_entry(&mock_get_palette_entries);
  set_set_dib_color_table_entry(&set_dib_color_table);
  set_get_device_context_entry(&mock_get_device_context);
  set_release_device_context_entry(&mock_release_device_context);
  set_select_palette_entry(&mock_select_palette);
  set_realize_palette_entry(&mock_realize_palette);
  set_bitblt_entry(&bitblt);
  set_get_object_entry(&get_object);
  try {
    for (const auto& vector_value : load_vectors(argv[1])) {
      if (argc == 3 && vector_value.name != argv[2]) continue;
      std::cout << run_vector(vector_value) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  set_get_palette_entries_entry(old_palette_entries);
  set_set_dib_color_table_entry(old_set_dib);
  set_get_device_context_entry(old_get_dc);
  set_release_device_context_entry(old_release_dc);
  set_select_palette_entry(old_select_palette);
  set_realize_palette_entry(old_realize_palette);
  set_bitblt_entry(old_bitblt);
  set_get_object_entry(old_get_object);
  return 0;
}
