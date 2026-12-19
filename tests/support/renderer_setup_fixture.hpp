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

namespace renderer_setup_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t surface_count = 0;
  std::uint32_t fail_index = 0;
  std::uint32_t platform = 0;
  bool early_exit = false;
  std::uint32_t seed = 0;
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
    std::uint32_t early_exit = 0;
    row >> vector.name >> std::hex >> vector.surface_count >>
        vector.fail_index >> vector.platform >> early_exit >> vector.seed;
    if (!row) throw std::runtime_error("malformed vector: " + line);
    vector.early_exit = early_exit != 0;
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

inline std::string hex_bytes(const void* source, std::size_t size) {
  static constexpr char kDigits[] = "0123456789abcdef";
  const auto* bytes = static_cast<const std::uint8_t*>(source);
  std::string output(size * 2, '0');
  for (std::size_t index = 0; index < size; ++index) {
    output[index * 2] = kDigits[bytes[index] >> 4U];
    output[index * 2 + 1] = kDigits[bytes[index] & 0xfU];
  }
  return output;
}

inline std::uint32_t integer_pointer(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* pointer_value(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

namespace detail {

const Vector* active_vector = nullptr;
std::string events;
std::uint32_t select_count = 0;

inline std::uint32_t surface_result(std::uint32_t index) noexcept {
  if (index == active_vector->fail_index) return 0;
  return active_vector->seed + 0x1000U + index * 0x100U;
}

inline void* __cdecl create_surface(std::uint32_t index, std::int32_t width,
                                    std::int32_t height) noexcept {
  const auto result = surface_result(index);
  events += "create:" + hex8(index) + ':' +
            hex8(std::bit_cast<std::uint32_t>(width)) + ':' +
            hex8(std::bit_cast<std::uint32_t>(height)) + ':' +
            hex8(result) + '/';
  return pointer_value(result);
}

inline void __cdecl initialize_palette() noexcept {
  const auto value = active_vector->seed + 0x9000U;
  events += "palette:" + hex8(value) + '/';
  set_differential_global_value(0x004b8bdcU, value);
}

inline void* __stdcall create_font(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept {
  events += "font:" + hex8(std::bit_cast<std::uint32_t>(height)) + ':' +
            hex8(std::bit_cast<std::uint32_t>(width)) + ':' +
            hex8(std::bit_cast<std::uint32_t>(escapement)) + ':' +
            hex8(std::bit_cast<std::uint32_t>(orientation)) + ':' +
            hex8(std::bit_cast<std::uint32_t>(weight)) + ':' + hex8(italic) +
            ':' + hex8(underline) + ':' + hex8(strike_out) + ':' +
            hex8(character_set) + ':' + hex8(output_precision) + ':' +
            hex8(clip_precision) + ':' + hex8(quality) + ':' +
            hex8(pitch_and_family) + ':';
  if (face_name == nullptr) {
    events += "null/";
  } else {
    events += hex_bytes(face_name, 4) + '/';
  }
  return pointer_value(active_vector->seed + 0xa000U);
}

inline void* __stdcall create_dib_bitmap(
    void* device_context, const void* bitmap_info_header, std::uint32_t init,
    const void* bits, const void* bitmap_info, std::uint32_t usage) noexcept {
  events += "cdib:" + hex8(integer_pointer(device_context)) + ':' +
            hex8(init) + ':' + hex8(usage) + ':' +
            hex8(bitmap_info_header == bitmap_info ? 1U : 0U) + ':' +
            hex_bytes(bitmap_info_header, 40) + ':' +
            hex_bytes(bits, 0x40) + '/';
  return pointer_value(active_vector->seed + 0xb000U);
}

inline void* __stdcall select_object(void* device_context,
                                      void* object) noexcept {
  const auto result = active_vector->seed + 0xc000U + select_count * 0x100U;
  events += "sel:" + hex8(integer_pointer(device_context)) + ':' +
            hex8(integer_pointer(object)) + ':' + hex8(result) + '/';
  ++select_count;
  return pointer_value(result);
}

inline std::int32_t __stdcall set_map_mode(void* device_context,
                                           std::int32_t mode) noexcept {
  const auto result = active_vector->seed + 0xd000U;
  events += "map:" + hex8(integer_pointer(device_context)) + ':' +
            hex8(std::bit_cast<std::uint32_t>(mode)) + ':' + hex8(result) +
            '/';
  return static_cast<std::int32_t>(result);
}

inline void* __stdcall get_dc(void* window) noexcept {
  const auto result = active_vector->seed + 0xe000U;
  events += "gdc:" + hex8(integer_pointer(window)) + ':' + hex8(result) + '/';
  return pointer_value(result);
}

inline void* __stdcall create_compatible_dc(void* source) noexcept {
  const auto result = active_vector->seed + 0xf000U;
  events += "cdc:" + hex8(integer_pointer(source)) + ':' + hex8(result) + '/';
  return pointer_value(result);
}

inline std::int32_t __stdcall release_dc(void* window,
                                         void* device_context) noexcept {
  events += "rdc:" + hex8(integer_pointer(window)) + ':' +
            hex8(integer_pointer(device_context)) + '/';
  return 1;
}

inline std::int32_t __stdcall get_text_metrics(void* device_context,
                                               void* metrics) noexcept {
  events += "metrics:" + hex8(integer_pointer(device_context)) + ':' +
            "buffer/";
  auto* bytes = static_cast<std::uint8_t*>(metrics);
  for (std::size_t index = 0; index < 0x38; ++index) {
    bytes[index] = static_cast<std::uint8_t>(
        active_vector->seed + index * 0x11U + (index >> 2U));
  }
  return 1;
}

inline std::int32_t __stdcall get_version_ex(void* version_info) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(version_info);
  std::uint32_t size = 0;
  std::memcpy(&size, bytes, sizeof(size));
  std::memset(bytes, 0, 0x94);
  std::memcpy(bytes, &size, sizeof(size));
  std::memcpy(bytes + 16U, &active_vector->platform, sizeof(std::uint32_t));
  events += "version:" + hex8(size) + ':' + hex8(active_vector->platform) +
            '/';
  return 1;
}

inline std::uint32_t __stdcall set_dib_color_table(
    void* device_context, std::uint32_t first, std::uint32_t count,
    void* colors) noexcept {
  events += "setdib:" + hex8(integer_pointer(device_context)) + ':' +
            hex8(first) + ':' + hex8(count) + ':' +
            hex8(colors == nullptr ? 0U : 1U) + '/';
  return 1;
}

inline std::int32_t __stdcall get_object(void* object, std::int32_t size,
                                         void* output) noexcept {
  events += "obj:" + hex8(integer_pointer(object)) + ':' +
            hex8(static_cast<std::uint32_t>(size)) + '/';
  std::uint32_t bits = active_vector->seed + 0x7000U;
  std::memcpy(static_cast<std::uint8_t*>(output) + 20U, &bits, sizeof(bits));
  return 24;
}

inline void install_callbacks() noexcept {
  set_create_renderer_surface_entry(&create_surface);
  set_initialize_surface_palette_entry(&initialize_palette);
  set_create_font_entry(&create_font);
  set_create_dib_bitmap_entry(&create_dib_bitmap);
  set_select_object_entry(&select_object);
  set_set_map_mode_entry(&set_map_mode);
  set_get_device_context_entry(&get_dc);
  set_create_compatible_device_context_entry(&create_compatible_dc);
  set_release_device_context_entry(&release_dc);
  set_get_text_metrics_entry(&get_text_metrics);
  set_get_version_ex_entry(&get_version_ex);
  set_set_dib_color_table_entry(&set_dib_color_table);
  set_get_object_entry(&get_object);
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::active_vector = &vector;
  detail::events.clear();
  detail::select_count = 0;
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
    set_differential_global_value(0x004b9948U + index * 4U,
                                  vector.early_exit && index == 0
                                      ? vector.seed + 0x4000U
                                      : 0U);
  }
  set_differential_global_value(0x004bc028U, vector.surface_count);
  set_differential_global_value(0x004bbe80U, vector.seed + 0x5000U);
  set_differential_global_value(0x004b8bdcU, vector.seed + 0x6000U);
  set_differential_global_value(0x004ba21cU, vector.seed + 0x8000U);
  set_differential_global_value(0x004b78e0U, vector.seed + 0x8100U);
  set_differential_global_value(0x004ba3bcU, vector.seed + 0x8200U);
  set_differential_global_value(0x004ba218U, vector.seed + 0x8300U);
  set_differential_global_value(0x004b7a88U, vector.seed + 0x8400U);
  set_differential_global_value(0x004b9e00U, vector.seed + 0x8500U);
  set_differential_global_value(0x004b9e04U, vector.seed + 0x8600U);
  set_differential_global_value(0x004b7db0U, vector.seed + 0x8700U);
  set_differential_global_value(0x004bd044U, vector.seed + 0x8800U);
  for (std::uint32_t offset = 0; offset < 0x38; offset += 4) {
    set_differential_global_value(0x004b7580U + offset, 0U);
  }
  for (std::uint32_t offset = 0; offset < 0x38; offset += 4) {
    set_differential_global_value(0x004bd0e0U + offset, 0U);
  }

  const auto result = rebuild_renderer_surfaces_47cb16();
  const auto state = renderer_setup_snapshot();
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << hex8(result)
         << " selected=" << hex8(state.selected_index_4bd044)
         << " count=" << hex8(state.surface_count_4bc028)
         << " draw=" << hex8(state.draw_base_4ba21c)
         << " main_dc=" << hex8(state.main_device_context_4b78e0)
         << " map=" << hex8(state.main_map_mode_4ba3bc)
         << " sel0=" << hex8(state.main_selected_0_4ba218)
         << " sel1=" << hex8(state.main_selected_1_4b7a88)
         << " obj0=" << hex8(state.main_object_0_4b9e00)
         << " obj1=" << hex8(state.main_object_1_4b9e04)
         << " palette=" << hex8(state.palette_4b8bdc)
         << " legacy=" << hex8(state.legacy_palette_mode_4b7db0);
  output << " objects=";
  for (std::size_t index = 0; index < state.objects_4b7750.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(state.objects_4b7750[index]);
  }
  output << " retained=";
  for (std::size_t index = 0; index < state.retained_4b78f8.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(state.retained_4b78f8[index]);
  }
  output << " surfaces=";
  for (std::size_t index = 0; index < state.surfaces_4b9948.size(); ++index) {
    if (index != 0) output << ',';
    output << hex8(state.surfaces_4b9948[index]);
  }
  output << " pre=" << hex_bytes(state.pre_renderer_state_4b7580.data(),
                                 state.pre_renderer_state_4b7580.size())
         << " metrics=" << hex_bytes(state.text_metrics_4bd0e0.data(),
                                     state.text_metrics_4bd0e0.size())
         << " events=" << detail::events;
  return output.str();
}

}  // namespace renderer_setup_test_support
