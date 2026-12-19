#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace animated_palette_test_support {

using namespace caocao::native;

constexpr std::array<const char*, 13> kFields = {
    "selected_index", "render_mode", "palette_shift", "first", "count",
    "source_seed", "legacy_mode", "surface_count", "depth", "block_copy",
    "palette_seed", "surface_width", "surface_height"};

struct Vector {
  std::string name;
  std::array<std::uint32_t, kFields.size()> values{};

  std::uint32_t operator[](const char* field) const {
    for (std::size_t index = 0; index < kFields.size(); ++index) {
      if (std::string(kFields[index]) == field) return values[index];
    }
    throw std::runtime_error("unknown animated palette vector field");
  }
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open animated palette vectors");
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    row >> vector.name;
    for (auto& value : vector.values) {
      std::string text;
      row >> text;
      value = parse_hex(text);
    }
    if (!row) throw std::runtime_error("malformed animated palette vector");
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::uint32_t crc32(const std::uint8_t* bytes,
                           std::size_t size) noexcept {
  std::uint32_t crc = 0xffffffffU;
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= bytes[index];
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

namespace detail {

inline std::string events;
inline std::uint32_t depth = 8;

inline std::uint32_t word(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* __stdcall select_palette(void* dc, void* palette,
                                      std::int32_t background) noexcept {
  events += "select:" + hex8(word(dc)) + ':' + hex8(word(palette)) + ':' +
            hex8(static_cast<std::uint32_t>(background)) + '/';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x60000000U));
}

inline std::uint32_t __stdcall realize_palette(void* dc) noexcept {
  events += "realize:" + hex8(word(dc)) + '/';
  return 1;
}

inline std::uint32_t __stdcall animate_palette(
    void* palette, std::uint32_t first, std::uint32_t count,
    void* entries) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(entries);
  events += "animate:" + hex8(word(palette)) + ':' + hex8(first) + ':' +
            hex8(count) + ':' + hex_bytes(bytes, count * 4U) + '/';
  return 1;
}

inline std::uint32_t __stdcall set_dib_color_table(
    void* dc, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(colors);
  events += "dib:" + hex8(word(dc)) + ':' + hex8(first) + ':' +
            hex8(count) + ':' + hex8(crc32(bytes, count * 4U)) + ':' +
            hex_bytes(bytes, 16) + '/';
  return count;
}

inline void* __stdcall get_device_context(void* window) noexcept {
  events += "getdc:" + hex8(word(window)) + '/';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x50000000U));
}

inline std::int32_t __stdcall release_device_context(
    void* window, void* dc) noexcept {
  events += "releasedc:" + hex8(word(window)) + ':' + hex8(word(dc)) + '/';
  return 1;
}

inline std::int32_t __stdcall get_device_caps(
    void* dc, std::int32_t index) noexcept {
  events += "caps:" + hex8(word(dc)) + ':' + hex8(index) + '/';
  return index == 0x0c ? static_cast<std::int32_t>(depth) : 0;
}

struct CallbackState {
  SelectPaletteEntry select = get_select_palette_entry();
  RealizePaletteEntry realize = get_realize_palette_entry();
  AnimatePaletteEntry animate = get_animate_palette_entry();
  SetDibColorTableEntry dib = get_set_dib_color_table_entry();
  GetDeviceContextEntry get_dc = get_get_device_context_entry();
  ReleaseDeviceContextEntry release = get_release_device_context_entry();
  GetDeviceCapsEntry caps = get_get_device_caps_entry();

  CallbackState() noexcept {
    set_select_palette_entry(&select_palette);
    set_realize_palette_entry(&realize_palette);
    set_animate_palette_entry(&animate_palette);
    set_set_dib_color_table_entry(&set_dib_color_table);
    set_get_device_context_entry(&get_device_context);
    set_release_device_context_entry(&release_device_context);
    set_get_device_caps_entry(&get_device_caps);
  }

  ~CallbackState() noexcept {
    set_select_palette_entry(select);
    set_realize_palette_entry(realize);
    set_animate_palette_entry(animate);
    set_set_dib_color_table_entry(dib);
    set_get_device_context_entry(get_dc);
    set_release_device_context_entry(release);
    set_get_device_caps_entry(caps);
  }
};

}  // namespace detail

inline void set_word(std::uint32_t address, std::uint32_t value) noexcept {
  set_differential_global_value(address, value);
}

inline void fill_palette(std::uint32_t seed) noexcept {
  for (std::uint32_t offset = 0; offset < 0x400U; offset += 4U) {
    set_word(0x004b9548U + offset,
             seed + offset * 0x01010101U + 0x07060504U);
    set_word(0x004b9e10U + offset,
             seed ^ (offset * 0x001b1b1bU) ^ 0xa5a5a5a5U);
  }
}

inline std::string run(const Vector& vector) {
  detail::events.clear();
  detail::depth = vector["depth"];
  detail::CallbackState callbacks;

  const auto selected = vector["selected_index"];
  const auto word_offset = selected * 4U;
  fill_palette(vector["palette_seed"]);
  set_word(0x004bd044U, selected);
  set_word(0x004b88b8U + word_offset, vector["render_mode"]);
  set_word(0x004ba228U + word_offset, vector["palette_shift"]);
  set_word(0x004b9220U + word_offset, vector["surface_width"]);
  set_word(0x004b9ae0U + word_offset, vector["surface_height"]);
  set_word(0x004b8bdcU, 0x21000000U);
  set_word(0x004b7db0U, vector["legacy_mode"]);
  set_word(0x004bc028U, vector["surface_count"]);
  set_word(0x004bc02cU, vector["block_copy"]);
  for (std::uint32_t surface = 0; surface < 16U; ++surface) {
    set_word(0x004b9948U + surface * 4U,
             0x30000000U + surface * 0x01000000U);
  }

  const auto count = vector["count"];
  std::vector<std::uint8_t> source(static_cast<std::size_t>(count) * 3U);
  for (std::size_t index = 0; index < source.size(); ++index) {
    source[index] = static_cast<std::uint8_t>(
        vector["source_seed"] + static_cast<std::uint32_t>(index) * 29U + 3U);
  }
  update_animated_palette_47e867(
      std::bit_cast<std::int32_t>(vector["first"]), count, source.data());

  const auto palette = palette_snapshot();
  std::ostringstream output;
  output << "name=" << vector.name << " events=" << detail::events
         << " block_crc=" << hex8(crc32(palette.palette_block_4b9548.data(),
                                        palette.palette_block_4b9548.size()))
         << " block_sample="
         << hex_bytes(palette.palette_block_4b9548.data(), 64)
         << " native_crc=" << hex8(crc32(palette.native_entries_4b9e10.data(),
                                         palette.native_entries_4b9e10.size()))
         << " native_sample="
         << hex_bytes(palette.native_entries_4b9e10.data(), 64);
  return output.str();
}

}  // namespace animated_palette_test_support
