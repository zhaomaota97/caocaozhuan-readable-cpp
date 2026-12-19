#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>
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

namespace surface_initialization_test_support {

using namespace caocao::native;

constexpr std::size_t kSurfaceCapacity = 16;
constexpr std::size_t kActiveSurfaces = 3;
constexpr std::size_t kBufferSize = 0x4000;
constexpr std::size_t kStorageCount = 25;

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint32_t selected_index;
  std::uint32_t surface_count;
  std::uint32_t width_0;
  std::uint32_t height_0;
  std::uint32_t mode_0;
  std::uint32_t width_1;
  std::uint32_t height_1;
  std::uint32_t mode_1;
  std::uint32_t width_2;
  std::uint32_t height_2;
  std::uint32_t mode_2;
  std::uint32_t initial_draw_base;
  std::uint32_t seed;
};

inline Vector active{};
inline std::array<std::uint8_t*, kActiveSurfaces> active_buffers{};
inline std::vector<std::string> events;

inline std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  return static_cast<std::uint32_t>(std::stoull(text, &consumed, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open surface vector file");
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 15> fields;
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
        parse_hex(fields[12]), parse_hex(fields[13]), parse_hex(fields[14])});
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

inline std::uint32_t initial_value(std::uint32_t storage,
                                   std::uint32_t index,
                                   std::uint32_t seed) noexcept {
  return seed + index * 0x01010101U + storage * 0x00010001U + 0x5a5a5a5aU;
}

inline void set_word(std::uint32_t address, std::uint32_t value) noexcept {
  set_differential_global_value(address, value);
}

inline void fill_buffer(std::uint8_t* bytes, std::uint32_t seed,
                        std::uint32_t surface) noexcept {
  for (std::size_t offset = 0; offset < kBufferSize; ++offset) {
    bytes[offset] = static_cast<std::uint8_t>(
        seed + surface * 0x65U + static_cast<std::uint32_t>(offset) * 37U +
        11U);
  }
}

inline std::int32_t __stdcall mock_get_object(
    void* object, std::int32_t size, void* output) noexcept {
  const auto object_value = raw(object);
  std::size_t index = kActiveSurfaces;
  for (std::size_t candidate = 0; candidate < kActiveSurfaces; ++candidate) {
    if (object_value == 0x00600000U + static_cast<std::uint32_t>(candidate) *
                                     0x100U) {
      index = candidate;
      break;
    }
  }
  if (index == kActiveSurfaces || size != 24) return 0;
  auto* bytes = static_cast<std::uint8_t*>(output);
  std::memset(bytes, 0x5a, 24);
  const auto bits = raw(active_buffers[index]);
  std::memcpy(bytes + 20, &bits, sizeof(bits));
  events.push_back("o:" + hex8(object_value) + ":b" +
                   std::to_string(index));
  return 24;
}

inline std::int32_t __stdcall mock_show_window(
    void* window, std::int32_t command) noexcept {
  events.push_back("show:" + hex8(raw(window)) + ":" + hex8(command));
  return 1;
}

class ScopedEntries {
 public:
  ScopedEntries()
      : old_get_object_(get_get_object_entry()),
        old_show_window_(get_show_window_entry()) {
    set_get_object_entry(&mock_get_object);
    set_show_window_entry(&mock_show_window);
  }

  ~ScopedEntries() {
    set_get_object_entry(old_get_object_);
    set_show_window_entry(old_show_window_);
  }

  ScopedEntries(const ScopedEntries&) = delete;
  ScopedEntries& operator=(const ScopedEntries&) = delete;

 private:
  GetObjectEntry old_get_object_;
  ShowWindowEntry old_show_window_;
};

template <typename Values>
inline void write_words(std::ostringstream& output, const char* label,
                        const Values& values) {
  output << ' ' << label << '=';
  for (std::size_t index = 0; index < values.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(static_cast<std::uint32_t>(values[index]));
  }
}

inline std::string run(const Vector& vector_value) {
  active = vector_value;
  events.clear();
  std::array<std::array<std::uint8_t, kBufferSize>, kActiveSurfaces> buffers{};
  for (std::size_t index = 0; index < buffers.size(); ++index) {
    active_buffers[index] = buffers[index].data();
    fill_buffer(active_buffers[index], active.seed,
                static_cast<std::uint32_t>(index));
  }

  set_word(0x004bd044U, active.selected_index);
  set_word(0x004bc018U, 1U);
  set_word(0x004bc028U, active.surface_count);
  set_word(0x004bc02cU, 0x33333333U);
  set_word(0x004ba21cU,
           active.initial_draw_base < kActiveSurfaces
               ? raw(active_buffers[active.initial_draw_base])
               : active.initial_draw_base);
  set_word(0x004ba3b8U, 0x11111111U);
  set_word(0x004ba210U, 0x22222222U);

  const std::array<std::uint32_t, kStorageCount> base_addresses = {
      0x004b8278U, 0x004b8408U, 0x004b80e8U, 0x004b93b8U,
      0x004b9c70U, 0x004b75c0U, 0x004ba3e0U, 0x004ba228U,
      0x004b88b8U, 0x004b7a90U, 0x004b7c20U, 0x004b7dc8U,
      0x004b7f58U, 0x004b7750U, 0x004b9948U, 0x004b9220U,
      0x004b9ae0U, 0x004b8be0U, 0x004b8be4U, 0x004b8be8U,
      0x004b8becU, 0x004bd120U, 0x004bd124U, 0x004bd128U,
      0x004bd12cU,
  };
  for (std::size_t storage = 0; storage < base_addresses.size(); ++storage) {
    const bool wide = storage >= 17U;
    for (std::size_t index = 0; index < kSurfaceCapacity; ++index) {
      set_word(base_addresses[storage] + static_cast<std::uint32_t>(index) *
                                          (wide ? 16U : 4U),
               initial_value(static_cast<std::uint32_t>(storage + 1U),
                             static_cast<std::uint32_t>(index), active.seed));
    }
  }
  for (std::size_t index = 0; index < kSurfaceCapacity; ++index) {
    set_word(0x004b7750U + static_cast<std::uint32_t>(index) * 4U,
             0x00600000U + static_cast<std::uint32_t>(index) * 0x100U);
  }
  for (std::size_t index = 0; index < kSurfaceCapacity; ++index) {
    set_word(0x004b8598U + static_cast<std::uint32_t>(index) * 8U,
             initial_value(0x30U, static_cast<std::uint32_t>(index),
                           active.seed));
    set_word(0x004b859cU + static_cast<std::uint32_t>(index) * 8U,
             initial_value(0x31U, static_cast<std::uint32_t>(index),
                           active.seed));
    set_word(0x004bbe80U + static_cast<std::uint32_t>(index) * 4U,
             0x00400000U + static_cast<std::uint32_t>(index) * 0x100U);
    set_differential_input_queue_value(
        0x004ba3c0U + static_cast<std::uint32_t>(index) * 2U,
        static_cast<std::uint16_t>(initial_value(
            0x40U, static_cast<std::uint32_t>(index), active.seed)));
  }
  set_differential_input_queue_value(0x004bc01cU, 10U);
  set_differential_input_queue_value(0x004bc020U, 7U);
  set_differential_input_queue_value(0x004bc024U, 3U);

  const std::array<std::uint32_t, kActiveSurfaces> widths = {
      active.width_0, active.width_1, active.width_2};
  const std::array<std::uint32_t, kActiveSurfaces> heights = {
      active.height_0, active.height_1, active.height_2};
  const std::array<std::uint32_t, kActiveSurfaces> modes = {
      active.mode_0, active.mode_1, active.mode_2};
  if (active.function == 0x0047cf49U) {
    for (std::uint32_t index = 0;
         index < active.surface_count && index < kActiveSurfaces; ++index) {
      set_word(0x004b9220U + index * 4U, widths[index]);
      set_word(0x004b9ae0U + index * 4U, heights[index]);
      set_word(0x004b88b8U + index * 4U, modes[index]);
    }
    initialize_renderer_surfaces_47cf49();
  } else if (active.function == 0x0047d340U &&
             active.selected_index < kActiveSurfaces) {
    const auto index = active.selected_index;
    set_word(0x004b9220U + index * 4U, widths[index]);
    set_word(0x004b9ae0U + index * 4U, heights[index]);
    set_word(0x004b88b8U + index * 4U, modes[index]);
    refresh_surface_rectangle_47d340();
  } else {
    throw std::runtime_error("unknown surface initialization function");
  }

  const auto state = surface_initialization_snapshot();
  std::string draw_base = hex8(state.draw_base_4ba21c);
  for (std::size_t index = 0; index < active_buffers.size(); ++index) {
    if (state.draw_base_4ba21c == raw(active_buffers[index])) {
      draw_base = "b" + std::to_string(index);
      break;
    }
  }

  std::ostringstream output;
  output << "name=" << active.name << " index="
         << hex8(state.selected_index_4bd044) << " count="
         << hex8(state.surface_count_4bc028) << " draw=" << draw_base
         << " state=" << hex8(state.state_4ba3b8) << ','
         << hex8(state.state_4ba210);
  write_words(output, "widths", state.widths_4b9220);
  write_words(output, "heights", state.heights_4b9ae0);
  write_words(output, "modes", state.modes_4b88b8);
  write_words(output, "masks", state.masks_4b8278);
  write_words(output, "primary", state.primary_states_4ba3e0);
  write_words(output, "secondary", state.secondary_states_4b75c0);
  write_words(output, "primary_colors", state.primary_colors_4b9c70);
  write_words(output, "primary_tails", state.primary_tails_4b93b8);
  write_words(output, "secondary_colors", state.secondary_colors_4b80e8);
  write_words(output, "secondary_tails", state.secondary_tails_4b8408);
  write_words(output, "dirty_x", state.dirty_x_4b7dc8);
  write_words(output, "dirty_y", state.dirty_y_4b7f58);
  write_words(output, "dirty_w", state.dirty_width_4b7a90);
  write_words(output, "dirty_h", state.dirty_height_4b7c20);
  write_words(output, "objects", state.objects_4b7750);
  write_words(output, "surfaces", state.surfaces_4b9948);
  write_words(output, "windows", state.windows_4bbe80);
  write_words(output, "offset_x", state.offsets_x_4b8598);
  write_words(output, "offset_y", state.offsets_y_4b859c);
  write_words(output, "clip_l", state.clip_left_4bd120);
  write_words(output, "clip_t", state.clip_top_4bd124);
  write_words(output, "clip_r", state.clip_right_4bd128);
  write_words(output, "clip_b", state.clip_bottom_4bd12c);
  write_words(output, "rect_x", state.rect_x_4b8be0);
  write_words(output, "rect_y", state.rect_y_4b8be4);
  write_words(output, "rect_w", state.rect_width_4b8be8);
  write_words(output, "rect_h", state.rect_height_4b8bec);
  write_words(output, "values", state.values_4ba228);
  output << " queue=" << hex8(state.input_queue_count_4bc01c) << ','
         << hex8(state.input_queue_write_4bc020) << ','
         << hex8(state.input_queue_read_4bc024);
  write_words(output, "queue_values", state.input_queue_values_4ba3c0);
  output << " buffers=";
  for (std::size_t index = 0; index < active_buffers.size(); ++index) {
    if (index != 0) output << ',';
    output << 'b' << index << ':' << hex8(crc32(active_buffers[index], kBufferSize));
  }
  output << " events=";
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

}  // namespace surface_initialization_test_support
