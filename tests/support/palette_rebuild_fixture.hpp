#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace palette_rebuild_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint32_t first;
  std::uint32_t count;
  std::uint32_t device_caps;
  std::uint32_t realize_result;
  std::uint32_t selected_index;
  std::uint32_t surface_count;
  std::uint32_t legacy_mode;
  std::uint32_t palette;
  std::uint32_t created_palette;
  std::uint32_t surface_0;
  std::uint32_t surface_1;
  std::uint32_t window_0;
  std::uint32_t window_1;
  std::uint32_t seed;
};

inline Vector active{};
inline std::vector<std::string> events;

inline std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  return static_cast<std::uint32_t>(std::stoull(text, &consumed, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open palette vector file");
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 16> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8]),
        parse_hex(fields[9]), parse_hex(fields[10]), parse_hex(fields[11]),
        parse_hex(fields[12]), parse_hex(fields[13]), parse_hex(fields[14]),
        parse_hex(fields[15])});
  }
  return vectors;
}

inline std::uint32_t raw(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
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

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t size) {
  static constexpr char kHex[] = "0123456789abcdef";
  std::string result;
  result.reserve(size * 2U);
  for (std::size_t index = 0; index < size; ++index) {
    result.push_back(kHex[bytes[index] >> 4U]);
    result.push_back(kHex[bytes[index] & 0x0fU]);
  }
  return result;
}

inline void set_word(std::uint32_t address, std::uint32_t value) noexcept {
  set_differential_global_value(address, value);
}

inline void fill_pattern(std::uint32_t address, std::uint32_t seed,
                         std::size_t size) noexcept {
  for (std::size_t offset = 0; offset < size; offset += 4) {
    std::array<std::uint8_t, 4> bytes{};
    for (std::size_t index = 0; index < bytes.size(); ++index) {
      bytes[index] = static_cast<std::uint8_t>(
          seed + static_cast<std::uint32_t>(offset + index) * 37U + 11U);
    }
    std::uint32_t word = 0;
    std::memcpy(&word, bytes.data(), sizeof(word));
    set_word(address + static_cast<std::uint32_t>(offset), word);
  }
}

inline void fill_local_pattern(std::uint8_t* bytes, std::uint32_t seed,
                               std::size_t size) noexcept {
  for (std::size_t offset = 0; offset < size; ++offset) {
    bytes[offset] = static_cast<std::uint8_t>(
        seed + static_cast<std::uint32_t>(offset) * 37U + 11U);
  }
}

inline std::uint32_t __stdcall mock_get_palette_entries(
    void* palette, std::uint32_t first, std::uint32_t count,
    void* output) noexcept {
  events.push_back("p:" + hex8(raw(palette)) + ":" + hex8(first) + ":" +
                   hex8(count));
  auto* bytes = static_cast<std::uint8_t*>(output);
  for (std::uint32_t index = 0; index < count; ++index) {
    bytes[index * 4] = static_cast<std::uint8_t>(index + 1U);
    bytes[index * 4 + 1] = static_cast<std::uint8_t>(index + 2U);
    bytes[index * 4 + 2] = static_cast<std::uint8_t>(index + 3U);
    bytes[index * 4 + 3] = static_cast<std::uint8_t>(index + 4U);
  }
  return count;
}

inline std::uint32_t __stdcall mock_get_system_palette_entries(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* output) noexcept {
  events.push_back("y:" + hex8(raw(device_context)) + ":" + hex8(first) + ":" +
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

inline void* __stdcall mock_get_device_context(void* window) noexcept {
  const auto result = raw(window) ^ 0x01000000U;
  events.push_back("g:" + hex8(raw(window)) + ":" + hex8(result));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

inline std::int32_t __stdcall mock_release_device_context(
    void* window, void* device_context) noexcept {
  events.push_back("x:" + hex8(raw(window)) + ":" + hex8(raw(device_context)));
  return 1;
}

inline void* __stdcall mock_select_palette(
    void* device_context, void* palette, std::int32_t background) noexcept {
  const auto result = raw(device_context) ^ 0x02000000U;
  events.push_back("s:" + hex8(raw(device_context)) + ":" + hex8(raw(palette)) +
                   ":" + hex8(static_cast<std::uint32_t>(background)));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

inline std::uint32_t __stdcall mock_realize_palette(
    void* device_context) noexcept {
  events.push_back("r:" + hex8(raw(device_context)));
  return active.realize_result;
}

inline void* __stdcall mock_create_palette(const void* palette) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(palette);
  events.push_back("c:" + hex_bytes(bytes, 0x404));
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active.created_palette));
}

inline std::int32_t __stdcall mock_get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  events.push_back("v:" + hex8(raw(device_context)) + ":" +
                   hex8(static_cast<std::uint32_t>(index)));
  return static_cast<std::int32_t>(active.device_caps);
}

inline std::int32_t __stdcall mock_delete_object(void* object) noexcept {
  events.push_back("z:" + hex8(raw(object)));
  return 1;
}

inline std::uint32_t __stdcall mock_set_dib_color_table(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(colors);
  events.push_back("d:" + hex8(raw(device_context)) + ":" + hex8(first) + ":" +
                   hex8(count) + ":" + hex8(crc32(bytes, count * 4U)));
  return count;
}

inline std::int32_t __stdcall mock_invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  events.push_back("i:" + hex8(raw(window)) + ":" + hex8(raw(rectangle)) +
                   ":" + hex8(static_cast<std::uint32_t>(erase)));
  return 1;
}

inline std::int32_t __stdcall mock_update_window(void* window) noexcept {
  events.push_back("u:" + hex8(raw(window)));
  return 1;
}

struct ScopedEntries {
  GetPaletteEntriesEntry get_palette_entries_entry;
  GetSystemPaletteEntriesEntry get_system_palette_entries_entry;
  GetDeviceContextEntry get_device_context_entry;
  ReleaseDeviceContextEntry release_device_context_entry;
  SelectPaletteEntry select_palette_entry;
  RealizePaletteEntry realize_palette_entry;
  CreatePaletteEntry create_palette_entry;
  GetDeviceCapsEntry get_device_caps_entry;
  DeleteObjectEntry delete_object_entry;
  SetDibColorTableEntry set_dib_color_table_entry;
  InvalidateRectEntry invalidate_rect_entry;
  UpdateWindowEntry update_window_entry;

  ScopedEntries()
      : get_palette_entries_entry(get_get_palette_entries_entry()),
        get_system_palette_entries_entry(
            get_get_system_palette_entries_entry()),
        get_device_context_entry(get_get_device_context_entry()),
        release_device_context_entry(get_release_device_context_entry()),
        select_palette_entry(get_select_palette_entry()),
        realize_palette_entry(get_realize_palette_entry()),
        create_palette_entry(get_create_palette_entry()),
        get_device_caps_entry(get_get_device_caps_entry()),
        delete_object_entry(get_delete_object_entry()),
        set_dib_color_table_entry(get_set_dib_color_table_entry()),
        invalidate_rect_entry(get_invalidate_rect_entry()),
        update_window_entry(get_update_window_entry()) {
    set_get_palette_entries_entry(&mock_get_palette_entries);
    set_get_system_palette_entries_entry(&mock_get_system_palette_entries);
    set_get_device_context_entry(&mock_get_device_context);
    set_release_device_context_entry(&mock_release_device_context);
    set_select_palette_entry(&mock_select_palette);
    set_realize_palette_entry(&mock_realize_palette);
    set_create_palette_entry(&mock_create_palette);
    set_get_device_caps_entry(&mock_get_device_caps);
    set_delete_object_entry(&mock_delete_object);
    set_set_dib_color_table_entry(&mock_set_dib_color_table);
    set_invalidate_rect_entry(&mock_invalidate_rect);
    set_update_window_entry(&mock_update_window);
  }

  ~ScopedEntries() {
    set_get_palette_entries_entry(get_palette_entries_entry);
    set_get_system_palette_entries_entry(get_system_palette_entries_entry);
    set_get_device_context_entry(get_device_context_entry);
    set_release_device_context_entry(release_device_context_entry);
    set_select_palette_entry(select_palette_entry);
    set_realize_palette_entry(realize_palette_entry);
    set_create_palette_entry(create_palette_entry);
    set_get_device_caps_entry(get_device_caps_entry);
    set_delete_object_entry(delete_object_entry);
    set_set_dib_color_table_entry(set_dib_color_table_entry);
    set_invalidate_rect_entry(invalidate_rect_entry);
    set_update_window_entry(update_window_entry);
  }
};

inline std::string bytes_hex(const std::array<std::uint8_t, 0x400>& bytes) {
  return hex_bytes(bytes.data(), bytes.size());
}

inline void prepare(const Vector& vector) noexcept {
  active = vector;
  events.clear();
  set_word(0x004bd044U, active.selected_index);
  set_word(0x004bc028U, active.surface_count);
  set_word(0x004b7db0U, active.legacy_mode);
  set_word(0x004b8bdcU, active.palette);
  set_word(0x004b9948U, active.surface_0);
  set_word(0x004b9948U + 4U, active.surface_1);
  set_word(0x004bbe80U, active.window_0);
  set_word(0x004bbe80U + 4U, active.window_1);
  fill_pattern(0x004b9548U, active.seed, 0x400);
  fill_pattern(0x004b9e10U, active.seed ^ 0x5a5a5a5aU, 0x400);
}

inline std::string run(const Vector& vector) {
  prepare(vector);
  std::uint32_t returned = 0;
  if (active.function == 0x0047f445U) {
    std::array<std::uint8_t, 0x400> palette_entries{};
    fill_local_pattern(palette_entries.data(), active.seed,
                       palette_entries.size());
    returned = raw(allocate_system_palette_47f445(
        static_cast<std::int32_t>(active.first),
        static_cast<std::int32_t>(active.count),
        palette_entries.data()));
  } else if (active.function == 0x0047f56cU) {
    rebuild_black_reserved_palette_47f56c();
  } else if (active.function == 0x0047c754U) {
    rebuild_surface_palette_47c754(
        static_cast<std::int32_t>(active.first),
        static_cast<std::int32_t>(active.count));
  } else if (active.function == 0x0047cd4fU) {
    initialize_surface_palette_47cd4f();
  } else {
    throw std::runtime_error("unknown palette rebuild function");
  }

  const auto state = palette_snapshot();
  std::ostringstream output;
  output << "name=" << active.name << " function=" << hex8(active.function)
         << " return=" << hex8(returned) << " palette="
         << hex8(state.palette_4b8bdc) << " range="
         << hex8(state.range_first_4b8bd8) << ','
         << hex8(state.range_count_4b9ad8) << " legacy="
         << hex8(state.legacy_palette_mode_4b7db0) << " surfaces="
         << hex8(state.surface_count_4bc028) << " block="
         << bytes_hex(state.palette_block_4b9548) << " entries="
         << bytes_hex(state.native_entries_4b9e10) << " events=";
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

}  // namespace palette_rebuild_test_support
