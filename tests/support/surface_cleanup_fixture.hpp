#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace surface_cleanup_test_support {

using namespace caocao::native;

constexpr std::size_t kSurfaceCapacity = 16;
constexpr std::size_t kNamedSurfaces = 3;

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint32_t surface_count;
  std::uint32_t surface_0;
  std::uint32_t surface_1;
  std::uint32_t surface_2;
  std::uint32_t retained_0;
  std::uint32_t retained_1;
  std::uint32_t retained_2;
  std::uint32_t object_0;
  std::uint32_t object_1;
  std::uint32_t object_2;
  std::uint32_t main_device_context;
  std::uint32_t main_map_mode;
  std::uint32_t main_selected_0;
  std::uint32_t main_selected_1;
  std::uint32_t main_object_0;
  std::uint32_t main_object_1;
  std::uint32_t palette;
  std::uint32_t release_index;
};

inline Vector active{};
inline std::vector<std::string> events;

inline std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  return static_cast<std::uint32_t>(std::stoull(text, &consumed, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open surface cleanup vector file");
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 20> fields;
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
        parse_hex(fields[15]), parse_hex(fields[16]), parse_hex(fields[17]),
        parse_hex(fields[18]), parse_hex(fields[19])});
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

inline void set_word(std::uint32_t address, std::uint32_t value) noexcept {
  set_differential_global_value(address, value);
}

inline std::uint32_t initial_value(std::uint32_t storage,
                                   std::uint32_t index) noexcept {
  return 0x5a5a5a5aU + index * 0x01010101U + storage * 0x00010001U;
}

inline void* __stdcall mock_select_object(
    void* device_context, void* object) noexcept {
  events.push_back("select:" + hex8(raw(device_context)) + ":" +
                   hex8(raw(object)));
  return object;
}

inline std::int32_t __stdcall mock_delete_object(void* object) noexcept {
  events.push_back("object:" + hex8(raw(object)));
  return 1;
}

inline std::int32_t __stdcall mock_set_map_mode(
    void* device_context, std::int32_t mode) noexcept {
  events.push_back("setmap:" + hex8(raw(device_context)) + ":" +
                   hex8(static_cast<std::uint32_t>(mode)));
  return 1;
}

inline std::int32_t __stdcall mock_delete_device_context(
    void* device_context) noexcept {
  events.push_back("dc:" + hex8(raw(device_context)));
  return 1;
}

class ScopedEntries {
 public:
  ScopedEntries()
      : old_select_(get_select_object_entry()),
        old_delete_object_(get_delete_object_entry()),
        old_set_map_mode_(get_set_map_mode_entry()),
        old_delete_dc_(get_delete_device_context_entry()) {
    set_select_object_entry(&mock_select_object);
    set_delete_object_entry(&mock_delete_object);
    set_set_map_mode_entry(&mock_set_map_mode);
    set_delete_device_context_entry(&mock_delete_device_context);
  }

  ~ScopedEntries() {
    set_select_object_entry(old_select_);
    set_delete_object_entry(old_delete_object_);
    set_set_map_mode_entry(old_set_map_mode_);
    set_delete_device_context_entry(old_delete_dc_);
  }

  ScopedEntries(const ScopedEntries&) = delete;
  ScopedEntries& operator=(const ScopedEntries&) = delete;

 private:
  SelectObjectEntry old_select_;
  DeleteObjectEntry old_delete_object_;
  SetMapModeEntry old_set_map_mode_;
  DeleteDeviceContextEntry old_delete_dc_;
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
  set_word(0x004bc028U, active.surface_count);

  for (std::size_t index = 0; index < kSurfaceCapacity; ++index) {
    set_word(0x004b9948U + static_cast<std::uint32_t>(index) * 4U,
             initial_value(1U, static_cast<std::uint32_t>(index)));
    set_word(0x004b78f8U + static_cast<std::uint32_t>(index) * 4U,
             initial_value(2U, static_cast<std::uint32_t>(index)));
    set_word(0x004b7750U + static_cast<std::uint32_t>(index) * 4U,
             initial_value(3U, static_cast<std::uint32_t>(index)));
  }
  const std::array<std::uint32_t, kNamedSurfaces> surfaces = {
      active.surface_0, active.surface_1, active.surface_2};
  const std::array<std::uint32_t, kNamedSurfaces> retained = {
      active.retained_0, active.retained_1, active.retained_2};
  const std::array<std::uint32_t, kNamedSurfaces> objects = {
      active.object_0, active.object_1, active.object_2};
  for (std::uint32_t index = 0; index < kNamedSurfaces; ++index) {
    set_word(0x004b9948U + index * 4U, surfaces[index]);
    set_word(0x004b78f8U + index * 4U, retained[index]);
    set_word(0x004b7750U + index * 4U, objects[index]);
  }
  set_word(0x004b78e0U, active.main_device_context);
  set_word(0x004ba3bcU, active.main_map_mode);
  set_word(0x004ba218U, active.main_selected_0);
  set_word(0x004b7a88U, active.main_selected_1);
  set_word(0x004b9e00U, active.main_object_0);
  set_word(0x004b9e04U, active.main_object_1);
  set_word(0x004b8bdcU, active.palette);

  if (active.function == 0x0047ef1fU) {
    release_surface_47ef1f(active.release_index);
  } else if (active.function == 0x0047d107U) {
    destroy_renderer_surfaces_47d107();
  } else {
    throw std::runtime_error("unknown surface cleanup function");
  }

  const auto state = surface_initialization_snapshot();
  std::ostringstream output;
  output << "name=" << active.name << " count="
         << hex8(state.surface_count_4bc028);
  write_words(output, "surfaces", state.surfaces_4b9948);
  write_words(output, "retained", state.retained_objects_4b78f8);
  write_words(output, "objects", state.objects_4b7750);
  output << " main=" << hex8(state.main_device_context_4b78e0) << ','
         << hex8(state.main_map_mode_4ba3bc) << ','
         << hex8(state.main_selected_0_4ba218) << ','
         << hex8(state.main_selected_1_4b7a88) << ','
         << hex8(state.main_object_0_4b9e00) << ','
         << hex8(state.main_object_1_4b9e04) << " palette="
         << hex8(state.palette_4b8bdc) << " events=";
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

}  // namespace surface_cleanup_test_support
