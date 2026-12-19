#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace surface_creation_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t index = 0;
  std::int32_t width = 0;
  std::int32_t height = 0;
  std::uint32_t dc_result = 0;
  std::uint32_t compatible_result = 0;
  std::uint32_t dib_result = 0;
  std::uint32_t select_result = 0;
  std::uint32_t bits_result = 0;
  std::uint32_t seed = 0;
  std::uint32_t old_width = 0;
  std::uint32_t rebuild_result = 0;
  std::uint32_t palette = 0;
  std::uint32_t post_index = 0;
};

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open vectors: " + path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    row >> vector.name >> std::hex >> vector.function >> vector.index >>
        width >> height >> vector.dc_result >> vector.compatible_result >>
        vector.dib_result >> vector.select_result >> vector.bits_result >>
        vector.seed >> vector.old_width >> vector.rebuild_result >>
        vector.palette >> vector.post_index;
    if (!row) throw std::runtime_error("malformed vector: " + line);
    vector.width = std::bit_cast<std::int32_t>(width);
    vector.height = std::bit_cast<std::int32_t>(height);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("vector file is empty");
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t integer_pointer(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

namespace detail {

const Vector* active_vector = nullptr;
std::string events;
std::array<std::uint32_t, 11> bitmap_header{};
bool bitmap_info_captured = false;

inline void* __stdcall get_dc(void* window) noexcept {
  events += "gdc:" + hex8(integer_pointer(window)) + '/';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active_vector->dc_result));
}

inline std::int32_t __stdcall get_caps(void* device_context,
                                        std::int32_t index) noexcept {
  events += "caps:" + hex8(integer_pointer(device_context)) + ':' +
            hex8(static_cast<std::uint32_t>(index)) + '/';
  return 8;
}

inline std::int32_t __stdcall release_dc(void* window,
                                          void* device_context) noexcept {
  events += "rdc:" + hex8(integer_pointer(window)) + ':' +
            hex8(integer_pointer(device_context)) + '/';
  return 1;
}

inline void* __stdcall create_compatible_dc(void* source) noexcept {
  events += "cdc:" + hex8(integer_pointer(source)) + '/';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active_vector->compatible_result));
}

inline std::int32_t __stdcall set_stretch_mode(void* device_context,
                                                std::int32_t mode) noexcept {
  events += "ssbm:" + hex8(integer_pointer(device_context)) + ':' +
            hex8(static_cast<std::uint32_t>(mode)) + '/';
  return 1;
}

inline void* __stdcall create_dib_section(
    void* device_context, const void* bitmap_info, std::uint32_t usage,
    void** bits, void* section, std::uint32_t offset) noexcept {
  events += "dib:" + hex8(integer_pointer(device_context)) + ':' +
            hex8(usage) + ':' + hex8(integer_pointer(section)) + ':' +
            hex8(offset) + '/';
  std::memcpy(bitmap_header.data(), bitmap_info,
              bitmap_header.size() * sizeof(std::uint32_t));
  bitmap_info_captured = true;
  if (bits != nullptr) {
    *bits = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(active_vector->bits_result));
  }
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active_vector->dib_result));
}

inline void* __stdcall select_object(void* device_context,
                                      void* object) noexcept {
  events += "sel:" + hex8(integer_pointer(device_context)) + ':' +
            hex8(integer_pointer(object)) + '/';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active_vector->select_result));
}

inline std::int32_t __stdcall delete_dc(void* device_context) noexcept {
  events += "ddc:" + hex8(integer_pointer(device_context)) + '/';
  return 1;
}

inline std::uint32_t __cdecl rebuild_surfaces() noexcept {
  const auto result = active_vector->rebuild_result;
  events += "rebuild:" + hex8(result) + '/';
  if (result == 0U) {
    set_differential_global_value(0x004bd044U, active_vector->post_index);
  }
  return result;
}

inline std::int32_t __stdcall delete_object_callback(void* object) noexcept {
  events += "del:" + hex8(integer_pointer(object)) + '/';
  return 1;
}

inline std::int32_t __stdcall get_object_callback(
    void* object, std::int32_t size, void* output) noexcept {
  events += "obj:" + hex8(integer_pointer(object)) + '/';
  if (size != 24 || output == nullptr) return 0;
  const auto bits = active_vector->bits_result;
  std::memcpy(static_cast<std::uint8_t*>(output) + 20, &bits, sizeof(bits));
  return 24;
}

inline void install_callbacks() noexcept {
  set_get_device_context_entry(&get_dc);
  set_get_device_caps_entry(&get_caps);
  set_release_device_context_entry(&release_dc);
  set_create_compatible_device_context_entry(&create_compatible_dc);
  set_set_stretch_blt_mode_entry(&set_stretch_mode);
  set_create_dib_section_entry(&create_dib_section);
  set_select_object_entry(&select_object);
  set_delete_device_context_entry(&delete_dc);
  set_rebuild_renderer_surfaces_entry(&rebuild_surfaces);
  set_delete_object_entry(&delete_object_callback);
  set_get_object_entry(&get_object_callback);
}

}  // namespace detail

inline void write_words(std::ostringstream& output, const char* label,
                        const std::array<std::uint32_t, 16>& values) {
  output << ' ' << label << '=';
  for (std::size_t index = 0; index < values.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(values[index]);
  }
}

inline std::string run(const Vector& vector) {
  detail::active_vector = &vector;
  detail::events.clear();
  detail::bitmap_header.fill(0);
  detail::bitmap_info_captured = false;
  detail::install_callbacks();

  for (std::uint32_t index = 0; index < 16; ++index) {
    const auto delta = index * 0x101U;
    set_differential_global_value(0x004b9220U + index * 4U,
                                  vector.seed + delta);
    set_differential_global_value(0x004b9ae0U + index * 4U,
                                  vector.seed + 0x1000U + delta);
    set_differential_global_value(0x004b7750U + index * 4U,
                                  vector.seed + 0x2000U + delta);
    set_differential_global_value(0x004b78f8U + index * 4U,
                                  vector.seed + 0x3000U + delta);
    set_differential_global_value(0x004b8a48U + index * 4U,
                                  vector.seed + 0x4000U + delta);
    set_differential_global_value(0x004ba570U + index * 4U,
                                  vector.seed + 0x5000U + delta);
  }

  set_differential_global_value(0x004bc028U, 16U);

  if (vector.function == 0x0047ee63U) {
    const auto result = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(create_renderer_surface_47ee63(
            vector.index, vector.width, vector.height)));

    const auto state = surface_initialization_snapshot();
    std::ostringstream output;
    output << "name=" << vector.name << " result=" << hex8(result)
           << " header=";
    if (detail::bitmap_info_captured) {
      for (const auto word : detail::bitmap_header) output << hex8(word);
    }
    write_words(output, "widths", state.widths_4b9220);
    write_words(output, "heights", state.heights_4b9ae0);
    write_words(output, "objects", state.objects_4b7750);
    write_words(output, "retained", state.retained_objects_4b78f8);
    write_words(output, "orientations", state.vertical_orientations_4b8a48);
    write_words(output, "deltas", state.height_deltas_4ba570);
    output << " events=" << detail::events;
    return output.str();
  }

  if (vector.function != 0x0047ee0dU) {
    throw std::runtime_error("unsupported function: " + hex8(vector.function));
  }

  set_differential_global_value(0x004bd044U, vector.index);
  set_differential_global_value(
      0x004b9220U + vector.index * 4U, vector.old_width);
  set_differential_global_value(0x004ba21cU, vector.seed + 0x7000U);
  for (std::uint32_t index = 0; index < 16; ++index) {
    set_differential_global_value(0x004b9948U + index * 4U, 0U);
  }
  set_differential_global_value(0x004b8bdcU, vector.palette);

  const auto result = resize_selected_surface_47ee0d(
      vector.width, vector.height);

  const auto state = surface_initialization_snapshot();
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << hex8(result)
         << " index=" << hex8(state.selected_index_4bd044);
  write_words(output, "widths", state.widths_4b9220);
  write_words(output, "heights", state.heights_4b9ae0);
  write_words(output, "surfaces", state.surfaces_4b9948);
  write_words(output, "objects", state.objects_4b7750);
  output << " palette=" << hex8(state.palette_4b8bdc)
         << " draw=" << hex8(state.draw_base_4ba21c);
  output << " events=" << detail::events;
  return output.str();
}

}  // namespace surface_creation_test_support
