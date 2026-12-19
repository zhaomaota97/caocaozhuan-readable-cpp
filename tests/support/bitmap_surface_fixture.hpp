#pragma once

#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/palette_blend.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace bitmap_surface_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t input_dc = 0;
  std::uint32_t header_present = 0;
  std::uint32_t bits_present = 0;
  std::uint32_t old_bitmap = 0;
  std::uint32_t display_dc = 0;
  std::uint32_t depth = 0;
  std::uint32_t header_depth = 0;
  std::uint32_t create_result = 0;
  std::uint32_t rebuild_result = 0;
  std::uint8_t object_seed = 0;
  std::uint32_t height = 0;
  std::uint32_t width = 0;
  std::uint32_t planes = 0;
  std::uint32_t bits_per_pixel = 0;
  std::uint32_t allocation_size = 0;
  std::uint32_t allocation_succeeds = 0;
  std::uint32_t retry_previous = 0;
  std::uint32_t selector = 0;
  std::uint32_t positive = 0;
  std::uint32_t old_scratch = 0;
  std::uint32_t source_seed = 0;
  std::uint32_t output_seed = 0;
  std::int32_t destination_x = 0;
  std::int32_t destination_y = 0;
  std::int32_t destination_width = 0;
  std::int32_t destination_height = 0;
  std::uint32_t foreground_color = 0;
  std::uint32_t background_color = 0;
  std::uint32_t draw_flags = 0;
  std::uint32_t mask_flag = 0;
  std::uint32_t source_pattern = 0;
};

struct Context {
  const Vector* vector = nullptr;
  void* surface = nullptr;
  void* header = nullptr;
  void* bits = nullptr;
  void* source = nullptr;
  void* output = nullptr;
  void* scratch = nullptr;
  std::uint32_t retry_flag = 0;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t raw(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::uint32_t raw_crc32(
    const std::uint8_t* data, std::size_t size);

inline std::uint8_t* bytes(void* object, std::size_t offset = 0) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

inline void store_pointer(void* object, std::size_t offset, void* value) noexcept {
  std::memcpy(bytes(object, offset), &value, sizeof(value));
}

inline void* load_pointer(const void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, bytes(const_cast<void*>(object), offset), sizeof(value));
  return value;
}

inline void* __cdecl record_create_display_dc() noexcept {
  context().trace += "createdc;";
  return pointer(context().vector->display_dc);
}

inline std::int32_t __stdcall record_delete_display_dc(void* dc) noexcept {
  context().trace += "deletedc=" + hex32(raw(dc)) + ';';
  return 1;
}

inline std::int32_t __stdcall record_get_device_caps(
    void* dc, std::int32_t index) noexcept {
  const char* const prefix =
      context().vector->operation == 0x40a51cU ? "depth4096a0=" : "caps=";
  context().trace += prefix + hex32(raw(dc));
  if (context().vector->operation != 0x40a51cU) {
    context().trace += ':' + std::to_string(index);
  }
  context().trace += ';';
  return static_cast<std::int32_t>(context().vector->depth);
}

inline std::int32_t __stdcall record_delete_object(void* object) noexcept {
  context().trace += "delete=" + hex32(raw(object)) + ';';
  return 1;
}

inline void* __stdcall record_create_dib_bitmap(
    void* dc, const void* header, std::uint32_t init, const void* bits,
    const void* info, std::uint32_t usage) noexcept {
  context().trace += "createdib=" + hex32(raw(dc)) + ':' +
                     std::to_string(init) + ':' +
                     std::to_string(header == context().header ? 1 : 0) + ':' +
                     std::to_string(context().vector->bits_present) + ':' +
                     std::to_string(info == context().header ? 1 : 0) + ':' +
                     std::to_string(usage) + ';';
  return pointer(context().vector->create_result);
}

inline void* __cdecl record_rebuild_surface(void* surface) noexcept {
  context().trace += "rebuild=" + hex32(raw(load_pointer(surface, 0x10U))) +
                     ';';
  store_pointer(surface, 0x10U, pointer(context().vector->rebuild_result));
  return pointer(context().vector->rebuild_result);
}

inline void* __cdecl record_initialize_surface(
    void* surface, void*) noexcept {
  context().trace += "init=" + hex32(raw(load_pointer(surface, 0x10U))) + ';';
  store_pointer(surface, 0x10U, pointer(context().vector->create_result));
  return pointer(context().vector->create_result);
}

inline void* __stdcall record_create_bitmap(
    std::int32_t width, std::int32_t height, std::uint32_t planes,
    std::uint32_t bits_per_pixel, const void* bits) noexcept {
  context().trace += "createbitmap=" + std::to_string(width) + ':' +
                     std::to_string(height) + ':' + std::to_string(planes) +
                     ':' + std::to_string(bits_per_pixel) + ':' +
                     std::to_string(bits != nullptr ? 1 : 0);
  if (context().vector->operation == 0x40a58aU) {
    const auto width_signed = std::bit_cast<std::int32_t>(
        context().vector->width);
    const auto adjusted = std::bit_cast<std::int32_t>(
        std::bit_cast<std::uint32_t>(width_signed) + 0x0fU);
    const auto stride = std::bit_cast<std::int32_t>(
        std::bit_cast<std::uint32_t>(adjusted / 16) << 1U);
    const auto size = std::bit_cast<std::uint32_t>(stride) *
                      context().vector->height;
    context().trace += ':' + hex32(raw_crc32(
        static_cast<const std::uint8_t*>(context().output), size));
  }
  context().trace += ';';
  return pointer(context().vector->create_result);
}

inline void* __cdecl record_prepare_surface_bits(
    void*, std::uint32_t selector) noexcept {
  context().trace += "prepare=" + std::to_string(selector) + ';';
  if (context().vector->operation == 0x40a58aU &&
      context().vector->rebuild_result != 0U) {
    return context().source;
  }
  return pointer(context().vector->rebuild_result);
}

inline void __cdecl record_release_surface_scratch_method(
    void* surface) noexcept {
  context().trace += "release=" +
                     hex32(raw(load_pointer(surface, 8U))) + ';';
  store_pointer(surface, 8U, nullptr);
}

inline void* __cdecl record_materialize_surface_bits(void*) noexcept {
  context().trace += "materialize;";
  return pointer(context().vector->rebuild_result);
}

inline std::uint32_t __cdecl record_nested_word_positive(
    const void*) noexcept {
  context().trace += "positive;";
  return context().vector->positive;
}

inline void __cdecl record_read_palette_triplet(
    std::int32_t first, std::int32_t count,
    std::uint8_t* output) noexcept {
  context().trace += std::string{'p', 'a', 'l', 'e', 't', 't', 'e', '='} +
                     hex32(static_cast<std::uint32_t>(first)) + ':' +
                     std::to_string(count) + ';';
  if (context().vector->operation == 0x40a79dU) {
    const auto index = static_cast<std::uint32_t>(first) - 0xAEU;
    output[0] = static_cast<std::uint8_t>(
        context().vector->source_seed + index * 11U + 1U);
    output[1] = static_cast<std::uint8_t>(
        context().vector->source_seed + index * 13U + 2U);
    auto blue = static_cast<std::uint8_t>(
        context().vector->source_seed + index * 17U + 3U);
    if (index == context().vector->selector) blue ^= 0x80U;
    output[2] = blue;
    return;
  }
  const auto* palette = caocao::native::palette_blend_state().palette_497770.data();
  const auto offset = static_cast<std::size_t>(first) * 3U;
  output[0] = palette[offset];
  output[1] = palette[offset + 1U];
  output[2] = palette[offset + 2U];
}

inline std::uint32_t __cdecl record_surface_height(const void*) noexcept {
  context().trace += "height;";
  return context().vector->height;
}

inline std::uint32_t __cdecl record_surface_width(const void*) noexcept {
  context().trace += "width;";
  return context().vector->width;
}

inline std::uint32_t __cdecl record_surface_allocation_size(
    const void*) noexcept {
  context().trace += "allocsize;";
  return context().vector->allocation_size;
}

inline std::uint32_t __cdecl record_swap_heap_retry(
    std::uint32_t value) noexcept {
  context().trace += "swap=" + std::to_string(value) + ';';
  const auto previous = context().retry_flag;
  context().retry_flag = value;
  return previous;
}

inline std::uint32_t __cdecl record_allocate_heap(
    std::uint32_t size) noexcept {
  context().trace += "allocate=" + std::to_string(size) + ';';
  const auto succeeds = context().vector->allocation_succeeds;
  if (context().vector->operation == 0x40979dU) {
    if (succeeds == 0U || (succeeds == 2U && size != 0x428U)) return 0U;
    return size == 0x428U ? raw(context().output)
                          : raw(context().scratch);
  }
  if (context().vector->operation == 0x40995fU) {
    return succeeds != 0U ? raw(context().scratch) : 0U;
  }
  return succeeds != 0U ? raw(context().output) : 0U;
}

inline void __cdecl record_free_heap(std::uint32_t block) noexcept {
  if ((context().vector->operation == 0x409d6eU ||
       context().vector->operation == 0x409f80U ||
       context().vector->operation == 0x409fe8U ||
       context().vector->operation == 0x40a154U) &&
      context().output != nullptr && block == raw(context().output)) {
    context().trace += "free=palette;";
    return;
  }
  if (context().vector->operation == 0x40979dU ||
      context().vector->operation == 0x40995fU) {
    if (context().bits != nullptr && block == raw(context().bits)) {
      context().trace += "free=bits;";
      return;
    }
    if (context().output != nullptr && block == raw(context().output)) {
      context().trace += "free=header;";
      return;
    }
    if (context().scratch != nullptr && block == raw(context().scratch)) {
      context().trace += "free=scratch;";
      return;
    }
  }
  if (context().vector->operation == 0x409caaU) {
    if (context().bits != nullptr && block == raw(context().bits)) {
      context().trace += "free=bits;";
      return;
    }
    if (context().header != nullptr && block == raw(context().header)) {
      context().trace += "free=header;";
      return;
    }
  }
  if (context().vector->operation == 0x40a58aU &&
      context().output != nullptr && block == raw(context().output)) {
    context().trace += "free=output;";
    return;
  }
  context().trace += "free=" + hex32(block) + ';';
}

inline void __cdecl record_allocation_error(const char*) noexcept {
  context().trace += "allocerror;";
}

inline std::int32_t __cdecl record_initialize_surface_mask(
    void* surface, std::uint32_t flag) noexcept {
  context().trace += "mask=" + hex32(raw(load_pointer(surface, 0x14U))) +
                     ':' + std::to_string(flag) + ';';
  const auto result = context().vector->operation == 0x40a28bU
                          ? context().vector->selector
                          : context().vector->create_result;
  store_pointer(surface, 0x14U, pointer(result));
  return static_cast<std::int32_t>(result);
}

inline void* __stdcall record_create_image_list(
    std::int32_t width, std::int32_t height, std::uint32_t flags,
    std::int32_t initial, std::int32_t grow) noexcept {
  context().trace += "imagelistcreate=" + std::to_string(width) + ':' +
                     std::to_string(height) + ':' + std::to_string(flags) +
                     ':' + std::to_string(initial) + ':' +
                     std::to_string(grow) + ';';
  return pointer(context().vector->display_dc);
}

inline std::int32_t __stdcall record_add_image_list(
    void* list, void* bitmap, void* mask) noexcept {
  context().trace += "imagelistadd=" + hex32(raw(list)) + ':' +
                     (bitmap == load_pointer(context().surface, 0x10U)
                          ? "bitmap" : "other") + ':' +
                     (mask == load_pointer(context().surface, 0x14U)
                          ? "mask" : "other") + ';';
  return 1;
}

inline std::int32_t __stdcall record_draw_image_list(
    void* list, std::int32_t index, void* device_context, std::int32_t x,
    std::int32_t y, std::uint32_t flags) noexcept {
  context().trace += "imagelistdraw=" + hex32(raw(list)) + ':' +
                     std::to_string(index) + ':' + hex32(raw(device_context)) +
                     ':' + std::to_string(x) + ':' + std::to_string(y) + ':' +
                     std::to_string(flags) + ';';
  return 1;
}

inline std::int32_t __stdcall record_draw_image_list_ex(
    void* list, std::int32_t index, void* device_context, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height,
    std::uint32_t background_color, std::uint32_t foreground_color,
    std::uint32_t flags) noexcept {
  context().trace += "imagelistdrawex=" + hex32(raw(list)) + ':' +
                     std::to_string(index) + ':' + hex32(raw(device_context)) +
                     ':' + std::to_string(x) + ':' + std::to_string(y) + ':' +
                     std::to_string(width) + ':' + std::to_string(height) + ':' +
                     hex32(background_color) + ':' +
                     hex32(foreground_color) + ':' + std::to_string(flags) + ';';
  return 1;
}

inline std::int32_t __stdcall record_destroy_image_list(void* list) noexcept {
  context().trace += "imagelistdestroy=" + hex32(raw(list)) + ';';
  return 1;
}

inline void* __stdcall record_find_resource(
    void* module, const char* name, const char* type) noexcept {
  context().trace += "find=" + hex32(raw(module)) + ':' +
                     hex32(raw(name)) + ':' + hex32(raw(type)) + ';';
  return pointer(context().vector->display_dc);
}

inline void* __stdcall record_load_resource(
    void* module, void* resource_info) noexcept {
  context().trace += "load=" + hex32(raw(module)) + ':' +
                     hex32(raw(resource_info)) + ';';
  return pointer(context().vector->create_result);
}

inline void* __stdcall record_lock_resource(void* resource_data) noexcept {
  context().trace += "lock=" + hex32(raw(resource_data)) + ';';
  return context().header;
}

inline void* __stdcall record_create_halftone_palette(
    void* device_context) noexcept {
  context().trace += "halftone=" + hex32(raw(device_context)) + ';';
  return pointer(context().vector->display_dc);
}

inline void* __stdcall record_create_palette(const void* palette) noexcept {
  std::uint16_t version = 0;
  std::uint16_t entries = 0;
  std::memcpy(&version, palette, sizeof(version));
  std::memcpy(&entries, bytes(const_cast<void*>(palette), 2U),
              sizeof(entries));
  context().trace += "palette=" + std::to_string(version) + ':' +
                     std::to_string(entries) + ';';
  return pointer(context().vector->create_result);
}

inline void* __stdcall record_select_palette(
    void* device_context, void* palette, std::int32_t background) noexcept {
  context().trace += "select=" + hex32(raw(device_context)) + ':' +
                     hex32(raw(palette)) + ':' +
                     std::to_string(background) + ';';
  return pointer(context().vector->display_dc);
}

inline std::uint32_t __stdcall record_realize_palette(
    void* device_context) noexcept {
  context().trace += "realize=" + hex32(raw(device_context)) + ';';
  return context().vector->selector;
}

inline std::int32_t __stdcall record_set_stretch_blt_mode(
    void* device_context, std::int32_t mode) noexcept {
  context().trace += "stretchmode=" + hex32(raw(device_context)) + ':' +
                     std::to_string(mode) + ';';
  return 1;
}

inline std::int32_t __stdcall record_stretch_dib_bits(
    void* device_context, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t destination_width,
    std::int32_t destination_height, std::int32_t source_x,
    std::int32_t source_y, std::int32_t source_width,
    std::int32_t source_height, const void* bits, const void* bitmap_info,
    std::uint32_t usage, std::uint32_t raster_operation) noexcept {
  context().trace += "stretch=" + hex32(raw(device_context)) + ':' +
                     std::to_string(destination_x) + ':' +
                     std::to_string(destination_y) + ':' +
                     std::to_string(destination_width) + ':' +
                     std::to_string(destination_height) + ':' +
                     std::to_string(source_x) + ':' +
                     std::to_string(source_y) + ':' +
                     std::to_string(source_width) + ':' +
                     std::to_string(source_height) + ':' +
                     (bits == context().bits ? "bits" : "other") + ':' +
                     (bitmap_info == context().header ? "header" : "other") +
                     ':' + std::to_string(usage) + ':' +
                     hex32(raster_operation) + ';';
  return 1;
}

inline void* __stdcall record_create_compatible_dc(
    void* device_context) noexcept {
  context().trace += "compatdc=" + hex32(raw(device_context)) + ';';
  return pointer(context().vector->display_dc);
}

inline void* __stdcall record_select_object(
    void* device_context, void* object) noexcept {
  context().trace += "selectobject=" + hex32(raw(device_context)) + ':' +
                     hex32(raw(object)) + ';';
  return pointer(context().vector->old_scratch);
}

inline std::int32_t __stdcall record_stretch_blt(
    void* destination_dc, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t destination_width,
    std::int32_t destination_height, void* source_dc,
    std::int32_t source_x, std::int32_t source_y, std::int32_t source_width,
    std::int32_t source_height, std::uint32_t raster_operation) noexcept {
  context().trace += "stretchblt=" + hex32(raw(destination_dc)) + ':' +
                     std::to_string(destination_x) + ':' +
                     std::to_string(destination_y) + ':' +
                     std::to_string(destination_width) + ':' +
                     std::to_string(destination_height) + ':' +
                     hex32(raw(source_dc)) + ':' +
                     std::to_string(source_x) + ':' +
                     std::to_string(source_y) + ':' +
                     std::to_string(source_width) + ':' +
                     std::to_string(source_height) + ':' +
                     hex32(raster_operation) + ';';
  return 1;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open bitmap surface vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("bitmap surface vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 24U && fields.size() != 28U &&
        fields.size() != 32U && fields.size() != 33U) {
      throw std::runtime_error("malformed bitmap surface vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(1);
    vector.input_dc = number(2);
    vector.header_present = number(3);
    vector.bits_present = number(4);
    vector.old_bitmap = number(5);
    vector.display_dc = number(6);
    vector.depth = number(7);
    vector.header_depth = number(8);
    vector.create_result = number(9);
    vector.rebuild_result = number(10);
    vector.object_seed = static_cast<std::uint8_t>(number(11));
    vector.height = number(12);
    vector.width = number(13);
    vector.planes = number(14);
    vector.bits_per_pixel = number(15);
    vector.allocation_size = number(16);
    vector.allocation_succeeds = number(17);
    vector.retry_previous = number(18);
    vector.selector = number(19);
    vector.positive = number(20);
    vector.old_scratch = number(21);
    vector.source_seed = number(22);
    vector.output_seed = number(23);
    if (fields.size() == 28U) {
      vector.destination_x = static_cast<std::int32_t>(number(24));
      vector.destination_y = static_cast<std::int32_t>(number(25));
      vector.destination_width = static_cast<std::int32_t>(number(26));
      vector.destination_height = static_cast<std::int32_t>(number(27));
    }
    if (fields.size() == 32U) {
      vector.destination_x = static_cast<std::int32_t>(number(24));
      vector.destination_y = static_cast<std::int32_t>(number(25));
      vector.destination_width = static_cast<std::int32_t>(number(26));
      vector.destination_height = static_cast<std::int32_t>(number(27));
      vector.foreground_color = number(28);
      vector.background_color = number(29);
      vector.draw_flags = number(30);
      vector.mask_flag = number(31);
    }
    if (fields.size() == 33U) vector.source_pattern = number(32);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t crc32(const std::uint8_t* data, std::size_t size) {
  std::uint32_t crc = 0xffffffffU;
  const bool header_present = load_pointer(data, 0) != nullptr;
  const bool bits_present = load_pointer(data, 4) != nullptr;
  const bool normalize_scratch =
      context().vector != nullptr &&
      (context().vector->operation == 0x409b6dU ||
       context().vector->operation == 0x40a4a2U ||
       context().vector->operation == 0x40a4f0U ||
       context().vector->operation == 0x409caaU ||
       context().vector->operation == 0x40a363U);
  const bool scratch_present = normalize_scratch &&
                               load_pointer(data, 8) != nullptr;
  for (std::size_t index = 0; index < size; ++index) {
    std::uint8_t byte = data[index];
    if (index < 4U) {
      byte = index == 0U && header_present ? 1U : 0U;
    } else if (index < 8U) {
      byte = index == 4U && bits_present ? 1U : 0U;
    } else if (index < 12U && normalize_scratch) {
      byte = index == 8U && scratch_present ? 1U : 0U;
    }
    crc ^= byte;
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

inline std::uint32_t raw_crc32(
    const std::uint8_t* data, std::size_t size) {
  std::uint32_t crc = 0xffffffffU;
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= data[index];
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  const bool raw_initialization = vector.operation == 0x40979dU;
  const bool raw_surface = raw_initialization ||
                           vector.operation == 0x40995fU;
  const bool palette_shading = vector.operation == 0x4306aaU ||
                               vector.operation == 0x43087aU ||
                               vector.operation == 0x4303c0U ||
                               vector.operation == 0x43053eU ||
                               vector.operation == 0x430a76U;
  const bool surface_shading = vector.operation == 0x40aa39U;
  std::vector<std::uint8_t> header(
      vector.operation == 0x409d6eU || vector.operation == 0x409f80U ||
              vector.operation == 0x409fe8U ||
              vector.operation == 0x40a154U || surface_shading
          ? 0x428U
          : 0x40U);
  std::vector<std::uint8_t> surface(
      vector.operation == 0x40a79dU ? 0x110U : 0x20U);
  std::vector<std::uint8_t> source(
      (palette_shading || surface_shading) ? 0x900U
                                           : (raw_surface ? 0x200U : 0x40U));
  std::vector<std::uint8_t> output(
      raw_initialization || vector.operation == 0x409d6eU ||
              vector.operation == 0x409f80U ||
              vector.operation == 0x409fe8U ||
              vector.operation == 0x40a154U || surface_shading
          ? 0x428U
          : (vector.operation == 0x430a76U ? 0x4000U : 0x40U));
  std::vector<std::uint8_t> scratch(raw_surface ? 0x800U : 1U);
  for (std::size_t index = 0; index < header.size(); ++index) {
    header[index] = static_cast<std::uint8_t>(
        vector.object_seed + index * 7U + 3U);
  }
  const auto native_depth = static_cast<std::uint16_t>(vector.header_depth);
  const auto native_planes = static_cast<std::uint16_t>(vector.planes);
  const auto native_bits_per_pixel =
      static_cast<std::uint16_t>(vector.bits_per_pixel);
  std::memcpy(header.data() + 0x0cU, &native_planes,
              sizeof(native_planes));
  std::memcpy(header.data() + 0x04U, &vector.width, sizeof(vector.width));
  std::memcpy(header.data() + 0x08U, &vector.height, sizeof(vector.height));
  const auto header_bits = vector.operation == 0x40a363U
                               ? native_bits_per_pixel
                               : native_depth;
  std::memcpy(header.data() + 0x0eU, &header_bits, sizeof(header_bits));
  std::memcpy(header.data() + 0x20U, &vector.positive,
              sizeof(vector.positive));
  for (std::size_t index = 0; index < surface.size(); ++index) {
    surface[index] = static_cast<std::uint8_t>(
        vector.object_seed + index * 13U + 7U);
  }
  if (vector.operation == 0x40a79dU) {
    for (std::uint32_t index = 0; index <= 0x47U; ++index) {
      const auto offset = 0x34U + index * 3U;
      surface[offset] = static_cast<std::uint8_t>(
          vector.source_seed + index * 11U + 1U);
      surface[offset + 1U] = static_cast<std::uint8_t>(
          vector.source_seed + index * 13U + 2U);
      surface[offset + 2U] = static_cast<std::uint8_t>(
          vector.source_seed + index * 17U + 3U);
    }
  }
  for (std::size_t index = 0; index < source.size(); ++index) {
    source[index] = static_cast<std::uint8_t>(
        vector.source_seed + index * 17U + 9U);
  }
  if (vector.operation == 0x430a76U) {
    for (std::uint32_t y = 0; y < vector.height; ++y) {
      for (std::uint32_t x = 0; x < vector.width; ++x) {
        const std::size_t index =
            static_cast<std::size_t>(y) * vector.width + x;
        std::uint8_t value = source[index];
        if (vector.source_pattern == 1U) {
          value = 0;
        } else if (vector.source_pattern == 2U) {
          value = (x + y) % 3U == 0U
                      ? 0U
                      : static_cast<std::uint8_t>(
                            1U + ((x * 5U + y * 7U + vector.source_seed) &
                                  0x7fU));
        } else if (vector.source_pattern == 3U) {
          value = x == 0U || y == 0U || x + 1U == vector.width ||
                          y + 1U == vector.height
                      ? static_cast<std::uint8_t>(
                            1U + ((x * 11U + y * 17U + vector.source_seed) &
                                  0x7fU))
                      : 0U;
        } else if (vector.source_pattern == 4U) {
          value = (x * 3U + y * 5U + vector.source_seed) % 7U < 3U
                      ? static_cast<std::uint8_t>(
                            1U + ((x * 13U + y * 19U + vector.source_seed) &
                                  0x7fU))
                      : 0U;
        } else if (vector.source_pattern == 5U) {
          value = (x + y * 2U) % 5U == 0U
                      ? static_cast<std::uint8_t>(
                            1U + ((x * 23U + y * 29U + vector.source_seed) &
                                  0x7fU))
                      : 0U;
        }
        source[index] = value;
      }
    }
  }
  for (std::size_t index = 0; index < output.size(); ++index) {
    output[index] = static_cast<std::uint8_t>(
        vector.output_seed + index * 19U + 5U);
  }
  for (std::size_t index = 0; index < scratch.size(); ++index) {
    scratch[index] = static_cast<std::uint8_t>(
        vector.output_seed + index * 23U + 11U);
  }

  auto& current = context();
  current.vector = &vector;
  current.surface = surface.data();
  current.header = vector.header_present != 0 ? header.data() : nullptr;
  current.source = source.data();
  current.output = output.data();
  current.scratch = raw_surface ? scratch.data() : nullptr;
  current.retry_flag = vector.retry_previous;
  if (raw_initialization || palette_shading || surface_shading) {
    caocao::native::reset_palette_blend_state();
    auto& palette = caocao::native::palette_blend_state().palette_497770;
    for (std::size_t index = 0; index < palette.size(); ++index) {
      palette[index] = static_cast<std::uint8_t>(
          (raw_initialization ? vector.source_seed : vector.output_seed) +
          index * 29U + 13U);
    }
    if ((vector.operation == 0x43087aU || vector.operation == 0x4303c0U ||
         vector.operation == 0x43053eU || vector.operation == 0x430a76U) &&
        vector.selector == 3U) {
      for (std::size_t index = 0; index < palette.size(); ++index) {
        palette[index] = static_cast<std::uint8_t>(index * 5U + 3U) & 0x0fU;
      }
    }
    caocao::native::rebuild_reverse_palette_42fcc6(palette.data());
  }
  if (surface_shading) {
    for (std::size_t index = 0; index < 0x100U; ++index) {
      const auto offset = 0x28U + index * 4U;
      header[offset] = static_cast<std::uint8_t>(
          vector.source_seed + index * 11U + 1U);
      header[offset + 1U] = static_cast<std::uint8_t>(
          vector.source_seed + index * 13U + 2U);
      header[offset + 2U] = static_cast<std::uint8_t>(
          vector.source_seed + index * 17U + 3U);
    }
    if (vector.selector == 1U) {
      header[0x28U] = 0;
      header[0x29U] = 0;
      header[0x2aU] = 0;
    }
  }
  current.bits = vector.bits_present != 0 ? source.data() : nullptr;
  current.trace.clear();
  store_pointer(surface.data(), 0, current.header);
  store_pointer(surface.data(), 4, current.bits);
  store_pointer(surface.data(), 8, pointer(vector.old_scratch));
  store_pointer(surface.data(), 0x10U, pointer(vector.old_bitmap));
  if (surface_shading) {
    store_pointer(surface.data(), 0x18U, pointer(vector.positive));
  }
  if (vector.operation == 0x409caaU) {
    store_pointer(surface.data(), 0x0cU, pointer(vector.input_dc));
    store_pointer(surface.data(), 0x14U, pointer(vector.create_result));
    store_pointer(surface.data(), 0x18U, pointer(vector.positive));
  } else if (vector.operation == 0x40a28bU) {
    store_pointer(surface.data(), 0x14U, pointer(vector.positive));
  } else if (vector.operation == 0x40a1c2U ||
             vector.operation == 0x40a58aU) {
    store_pointer(surface.data(), 0x14U, pointer(vector.create_result));
  } else if (vector.operation == 0x40979dU) {
    store_pointer(surface.data(), 0x0cU, nullptr);
    store_pointer(surface.data(), 0x14U, nullptr);
    store_pointer(surface.data(), 0x18U, nullptr);
  } else if (vector.operation == 0x40995fU) {
    store_pointer(surface.data(), 0x18U, pointer(vector.positive));
  } else if (vector.operation == 0x40971dU) {
    store_pointer(surface.data(), 0x18U, nullptr);
  } else if (vector.operation == 0x409d6eU) {
    store_pointer(surface.data(), 0x0cU, pointer(vector.old_bitmap));
  } else if (vector.operation == 0x409f80U ||
             vector.operation == 0x409fe8U ||
             vector.operation == 0x40a095U ||
             vector.operation == 0x40a154U) {
    store_pointer(surface.data(), 0x0cU, pointer(vector.old_bitmap));
  }

  reset_bitmap_surface_dependencies();
  bitmap_surface_dependencies() = {
      &record_delete_object,
      &record_create_dib_bitmap,
      &record_create_display_dc,
      &record_delete_display_dc,
      &record_get_device_caps,
      &record_create_bitmap,
      &record_rebuild_surface,
      &record_initialize_surface,
      &record_prepare_surface_bits,
      &record_release_surface_scratch_method,
      &record_materialize_surface_bits,
      &record_nested_word_positive,
      &record_surface_height,
      &record_surface_width,
      &record_surface_allocation_size,
      &record_swap_heap_retry,
      &record_allocate_heap,
      &record_free_heap,
      &record_allocation_error,
      &record_rebuild_surface,
      &record_initialize_surface_mask,
      &record_create_image_list,
      &record_add_image_list,
      &record_draw_image_list,
      &record_draw_image_list_ex,
      &record_destroy_image_list,
      &record_find_resource,
      &record_load_resource,
      &record_lock_resource,
      &record_create_halftone_palette,
      &record_create_palette,
      &record_select_palette,
      &record_realize_palette,
      &record_set_stretch_blt_mode,
      &record_stretch_dib_bits,
      &record_create_compatible_dc,
      &record_select_object,
      &record_stretch_blt,
      &record_read_palette_triplet,
  };

  std::uint32_t result = 0;
  if (vector.operation == 0x4096a0U) {
    result = static_cast<std::uint32_t>(display_bit_depth_4096a0(
        vector.input_dc == 0U ? nullptr : pointer(vector.input_dc)));
  } else if (vector.operation == 0x409b08U) {
    result = raw(initialize_surface_bitmap_409b08(
        surface.data(),
        vector.input_dc == 0U ? nullptr : pointer(vector.input_dc)));
  } else if (vector.operation == 0x40a51cU) {
    result = raw(refresh_surface_bitmap_40a51c(surface.data()));
  } else if (vector.operation == 0x409b6dU) {
    result = raw(rebuild_surface_bitmap_409b6d(surface.data()));
  } else if (vector.operation == 0x40a4a2U) {
    result = raw(prepare_surface_bits_40a4a2(
        surface.data(), vector.selector));
    if (current.bits != nullptr && result == raw(current.bits)) result = 1U;
  } else if (vector.operation == 0x40a4f0U) {
    release_surface_scratch_40a4f0(surface.data());
  } else if (vector.operation == 0x409caaU) {
    destroy_surface_409caa(surface.data());
  } else if (vector.operation == 0x4306aaU) {
    shade_palette_bitmap_4306aa(
        source.data(), static_cast<std::int32_t>(vector.width),
        static_cast<std::int32_t>(vector.height),
        static_cast<std::uint8_t>(vector.foreground_color),
        static_cast<std::uint8_t>(vector.foreground_color >> 8U),
        static_cast<std::uint8_t>(vector.foreground_color >> 16U),
        static_cast<std::uint8_t>(vector.mask_flag),
        static_cast<std::int32_t>(vector.draw_flags));
  } else if (vector.operation == 0x43087aU) {
    grayscale_palette_bitmap_43087a(
        source.data(), static_cast<std::int32_t>(vector.width),
        static_cast<std::int32_t>(vector.height));
  } else if (vector.operation == 0x430948U) {
    checkerboard_fill_bitmap_430948(
        source.data(), vector.width, vector.height,
        static_cast<std::int32_t>(vector.draw_flags),
        static_cast<std::uint8_t>(vector.mask_flag));
  } else if (vector.operation == 0x430a76U) {
    magnify_blend_palette_bitmap_430a76(
        source.data(), output.data(), vector.width, vector.height);
  } else if (vector.operation == 0x4303c0U) {
    add_tint_palette_bitmap_4303c0(
        source.data(), static_cast<std::int32_t>(vector.width),
        static_cast<std::int32_t>(vector.height),
        static_cast<std::uint8_t>(vector.mask_flag));
  } else if (vector.operation == 0x43053eU) {
    adjust_palette_bitmap_43053e(
        source.data(), static_cast<std::int32_t>(vector.width),
        static_cast<std::int32_t>(vector.height),
        static_cast<std::uint8_t>(vector.foreground_color),
        static_cast<std::uint8_t>(vector.foreground_color >> 8U),
        static_cast<std::uint8_t>(vector.foreground_color >> 16U));
  } else if (vector.operation == 0x40aa39U) {
    result = static_cast<std::uint32_t>(shade_surface_palette_40aa39(
        surface.data(), vector.foreground_color,
        static_cast<std::int32_t>(vector.mask_flag)));
  } else if (vector.operation == 0x40a79dU) {
    result = static_cast<std::uint32_t>(
        surface_resource_triplets_differ_40a79d(surface.data()));
  } else if (vector.operation == 0x40a1c2U) {
    result = static_cast<std::uint32_t>(render_surface_image_list_40a1c2(
        surface.data(), pointer(vector.input_dc),
        static_cast<std::int32_t>(vector.depth),
        static_cast<std::int32_t>(vector.header_depth),
        vector.selector, vector.positive));
  } else if (vector.operation == 0x40a58aU) {
    result = static_cast<std::uint32_t>(initialize_surface_mask_40a58a(
        surface.data(), vector.selector));
  } else if (vector.operation == 0x40a363U) {
    result = materialize_surface_bits_40a363(surface.data()) != nullptr
                 ? 1U
                 : 0U;
  } else if (vector.operation == 0x40979dU) {
    result = static_cast<std::uint32_t>(initialize_raw_surface_40979d(
        surface.data(), source.data(), vector.width, vector.height));
  } else if (vector.operation == 0x40995fU) {
    result = static_cast<std::uint32_t>(resize_raw_surface_40995f(
        surface.data(), source.data(), vector.width, vector.height));
  } else if (vector.operation == 0x409eecU) {
    const auto full_result =
        surface_palette_entry_count_409eec(surface.data());
    const bool supported_format = vector.header_present != 0U &&
                                  vector.bits_present != 0U &&
                                  vector.positive == 0U &&
                                  (vector.header_depth == 1U ||
                                   vector.header_depth == 2U ||
                                   vector.header_depth == 4U ||
                                   vector.header_depth == 8U);
    const auto expected_high = raw(surface.data()) & 0xffff0000U;
    if (!supported_format &&
        (full_result & 0xffff0000U) != expected_high) {
      throw std::runtime_error(
          "bitmap format fallback did not preserve pointer high word");
    }
    result = full_result & 0xffffU;
  } else if (vector.operation == 0x40971dU) {
    result = load_bitmap_resource_40971d(
                 surface.data(), pointer(vector.input_dc), vector.selector)
                 ? 1U
                 : 0U;
  } else if (vector.operation == 0x409d6eU) {
    result = static_cast<std::uint32_t>(create_surface_palette_409d6e(
        surface.data(),
        vector.input_dc == 0U ? nullptr : pointer(vector.input_dc)));
  } else if (vector.operation == 0x409f80U) {
    result = select_surface_palette_409f80(
        surface.data(),
        vector.input_dc == 0U ? nullptr : pointer(vector.input_dc));
  } else if (vector.operation == 0x409fe8U) {
    result = static_cast<std::uint32_t>(stretch_surface_dibits_409fe8(
        surface.data(), pointer(vector.input_dc),
        vector.destination_x, vector.destination_y,
        vector.destination_width, vector.destination_height));
  } else if (vector.operation == 0x40a095U) {
    result = static_cast<std::uint32_t>(stretch_surface_bitmap_40a095(
        surface.data(), pointer(vector.input_dc),
        vector.destination_x, vector.destination_y,
        vector.destination_width, vector.destination_height));
  } else if (vector.operation == 0x40a154U) {
    result = static_cast<std::uint32_t>(render_surface_40a154(
        surface.data(), pointer(vector.input_dc),
        vector.destination_x, vector.destination_y,
        vector.destination_width, vector.destination_height));
  } else if (vector.operation == 0x40a28bU) {
    result = static_cast<std::uint32_t>(render_surface_image_list_ex_40a28b(
        surface.data(), pointer(vector.input_dc),
        vector.destination_x, vector.destination_y, vector.foreground_color,
        vector.background_color, vector.draw_flags,
        static_cast<std::uint8_t>(vector.mask_flag)));
  } else {
    throw std::runtime_error("unknown bitmap surface operation");
  }
  reset_bitmap_surface_dependencies();

  const auto compared_output_size =
      vector.operation == 0x430a76U
          ? output.size()
          : (vector.operation == 0x40979dU ||
                     vector.operation == 0x409d6eU ||
                     vector.operation == 0x409f80U ||
                     vector.operation == 0x409fe8U ||
                     vector.operation == 0x40a154U
                 ? output.size()
                 : std::size_t{0x40U});
  auto text = "name=" + vector.name + " trace=" + current.trace +
              " result=" + hex32(result) + " object=" +
              hex32(crc32(surface.data(), surface.size())) + " output=" +
              hex32(raw_crc32(output.data(), compared_output_size));
  if (vector.operation == 0x4306aaU || vector.operation == 0x43087aU ||
      vector.operation == 0x430948U || vector.operation == 0x4303c0U ||
      vector.operation == 0x43053eU || vector.operation == 0x430a76U ||
      vector.operation == 0x40aa39U) {
    text += " source=" + hex32(raw_crc32(source.data(), source.size()));
  }
  if (raw_surface) {
    text += " scratch=" + hex32(raw_crc32(scratch.data(), scratch.size()));
  }
  if (vector.operation == 0x40971dU) {
    const auto header_value = raw(load_pointer(surface.data(), 0));
    const auto bits_value = raw(load_pointer(surface.data(), 4));
    text += " bits=" + hex32(bits_value - header_value);
  }
  return text;
}

}  // namespace bitmap_surface_test_support
