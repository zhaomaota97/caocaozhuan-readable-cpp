#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/status_render.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint32_t x;
  std::uint32_t y;
  std::uint32_t count;
};

std::string trace;

void append_hex(std::string& output, std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  output += stream.str();
}

void __cdecl select_surface(std::int32_t value) noexcept {
  trace += "select=";
  append_hex(trace, static_cast<std::uint32_t>(value));
  trace.push_back(';');
}

void __cdecl configure_surface(std::uint32_t state, std::uint32_t color,
                              std::uint32_t tail) noexcept {
  trace += "configure=";
  append_hex(trace, state);
  trace.push_back(',');
  append_hex(trace, color);
  trace.push_back(',');
  append_hex(trace, tail);
  trace.push_back(';');
}

void __cdecl copy_pair(void* object) noexcept {
  caocao::native::copy_word_pair_42b040(object);
  trace += "copy;";
}

void __cdecl store_pair(void* object, std::uint32_t first,
                        std::uint32_t second) noexcept {
  caocao::native::store_word_pair_42ae60(object, first, second);
  trace += "pair=";
  append_hex(trace, first & 0xffffU);
  trace.push_back(',');
  append_hex(trace, second & 0xffffU);
  trace.push_back(';');
}

std::uint32_t __cdecl nested_offset(const void* object) noexcept {
  const auto value = static_cast<std::uint32_t>(
      caocao::native::nested_record_offset_42b010(object) - 0x00400000U);
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  trace += "bitmap=" + stream.str() + ';';
  return value;
}

void __cdecl draw_bitmap(std::int32_t x, std::int32_t y,
                         std::uint32_t width, std::int32_t height,
                         const std::uint8_t* bitmap) noexcept {
  trace += "draw=";
  append_hex(trace, static_cast<std::uint32_t>(x));
  trace.push_back(',');
  append_hex(trace, static_cast<std::uint32_t>(y));
  trace.push_back(',');
  append_hex(trace, width);
  trace.push_back(',');
  append_hex(trace, static_cast<std::uint32_t>(height));
  trace.push_back(',');
  append_hex(trace, static_cast<std::uint32_t>(
                        reinterpret_cast<std::uintptr_t>(bitmap)));
  trace.push_back(';');
}

std::uint16_t __cdecl clip_footprint(std::uint32_t x, std::uint32_t y,
                                    std::uint32_t width,
                                    std::uint32_t height) noexcept {
  trace += "clip=";
  for (const auto value : {x, y, width, height}) {
    append_hex(trace, value);
    trace.push_back(',');
  }
  trace.push_back(';');
  return 1;
}

void __cdecl select_status_objects_traced() noexcept {
  trace += "select-objects;";
}

void __cdecl sort_status_objects_traced() noexcept {
  trace += "sort-objects;";
}

void __cdecl configure_clip_traced(std::int32_t x, std::int32_t y,
                                  std::int32_t width,
                                  std::int32_t height) noexcept {
  trace += "clip-config=";
  for (const auto value : {x, y, width, height}) {
    append_hex(trace, static_cast<std::uint32_t>(value));
    trace.push_back(',');
  }
  trace.push_back(';');
}

std::uint16_t __cdecl map_grid_word_traced(std::size_t index) noexcept {
  return caocao::native::map_grid_word_from_current_pointer(index);
}

std::uint32_t __cdecl tile_source_traced(std::uint32_t offset) noexcept {
  const auto address = 0x001000U;
  trace += "tile=";
  append_hex(trace, offset);
  trace.push_back(',');
  append_hex(trace, address);
  trace.push_back(';');
  return address;
}

void install_dependencies() {
  caocao::native::status_render_dependencies() = {
      &select_surface,
      &configure_surface,
      &copy_pair,
      &store_pair,
      &nested_offset,
      &draw_bitmap,
      &clip_footprint,
  };
}

void install_map_dependencies() {
  caocao::native::status_map_render_dependencies() = {
      &select_status_objects_traced,
      &sort_status_objects_traced,
      &configure_clip_traced,
      &caocao::native::map_grid_flag_word,
      &map_grid_word_traced,
      &caocao::native::map_tile_draw_origin_x_49cef0,
      &caocao::native::map_grid_row_advance_49ceb0,
      &tile_source_traced,
  };
}

void store_word(std::uint8_t* object, std::size_t offset,
                std::uint16_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

void store_u32(std::uint8_t* object, std::size_t offset,
               std::uint32_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

std::uint16_t load_word(const std::uint8_t* object, std::size_t offset) {
  std::uint16_t value = 0;
  std::memcpy(&value, object + offset, sizeof(value));
  return value;
}

void append_object(std::string& output, const std::uint8_t* object) {
  for (const auto offset : {0x1eU, 0x20U, 0x22U, 0x24U}) {
    std::ostringstream stream;
    stream << std::hex << std::setfill('0') << std::setw(4)
           << load_word(object, offset) << ',';
    output += stream.str();
  }
}

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 0));
}

void seed_object(std::uint8_t* object, std::size_t index) {
  store_word(object, 0x04U, static_cast<std::uint16_t>(index + 1U));
  store_word(object, 0x06U, static_cast<std::uint16_t>(index + 2U));
  store_word(object, 0x08U, 0U);
  store_u32(object, 0x10U, 0x004aeb38U);
  store_word(object, 0x1eU, static_cast<std::uint16_t>(0x1000U + index));
  store_word(object, 0x20U, static_cast<std::uint16_t>(0x2000U + index));
  store_word(object, 0x2eU, 2U);
  store_word(object, 0x2aU, 3U);
}

void seed_map_scene() {
  using namespace caocao::native;
  set_differential_map_grid_pointer_offset(0U);
  for (std::size_t index = 0; index < kMapGridWords; ++index) {
    set_differential_map_grid_flag_word(index, 0U);
  }
  for (std::size_t index = 0; index < 0x9c50U / sizeof(std::uint16_t);
       ++index) {
    set_differential_map_grid_word(
        index, static_cast<std::uint16_t>(0x100U + (index * 17U & 0x3ffU)));
  }
  set_differential_map_grid_flag_word(0U, 1U);
  set_differential_map_grid_flag_word(kMapGridColumns, 1U);
  set_differential_map_grid_flag_word(kMapGridColumns + 1U, 3U);
  set_differential_map_grid_flag_word(kMapGridWords - 1U, 2U);
}

}  // namespace

int main(int argc, char** argv) {
  using namespace caocao::native;
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 5> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto end = line.find('\t', start);
      fields[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      start = end == std::string::npos ? line.size() : end + 1U;
    }
    const Vector vector{fields[0], parse_hex(fields[1]),
                        parse_hex(fields[2]), parse_hex(fields[3]),
                        parse_hex(fields[4])};

    install_dependencies();
    install_map_dependencies();
    trace.clear();
    seed_differential_game_status_state(0x00427e77U, 0U);
    std::string object_output;
    if (vector.function == 0x0042a2c4U) {
      std::array<std::uint8_t, 0x40> object{};
      seed_object(object.data(), 0U);
      draw_status_object_42a2c4(
          object.data(), static_cast<std::uint16_t>(vector.x),
          static_cast<std::uint16_t>(vector.y));
      append_object(object_output, object.data());
    } else if (vector.function == 0x00427a94U) {
      set_differential_global_value(0x0049ceb4U, 0U);
      set_differential_global_value(0x0049ceb6U, 0U);
      set_differential_global_value(0x00498074U, vector.count);
      for (std::size_t index = 0; index < vector.count; ++index) {
        set_differential_selected_status_object_offset(
            static_cast<std::uint16_t>(index),
            static_cast<std::uint16_t>(index * 0x40U));
        const auto* object = static_cast<std::uint8_t*>(
            selected_status_object(static_cast<std::uint16_t>(index)));
        if (object == nullptr) return 4;
        auto* mutable_object = const_cast<std::uint8_t*>(object);
        seed_object(mutable_object, index);
      }
      draw_status_objects_427a94();
      for (std::size_t index = 0; index < vector.count; ++index) {
        append_object(object_output, static_cast<const std::uint8_t*>(
            selected_status_object(static_cast<std::uint16_t>(index))));
      }
    } else if (vector.function == 0x00427ff2U) {
      set_differential_map_tile_globals(
          static_cast<std::uint16_t>(vector.x),
          static_cast<std::uint16_t>(vector.y));
      seed_map_scene();
      set_differential_global_value(0x00498074U, vector.count);
      for (std::size_t index = 0; index < vector.count; ++index) {
        set_differential_selected_status_object_offset(
            static_cast<std::uint16_t>(index),
            static_cast<std::uint16_t>(index * 0x40U));
        auto* object = static_cast<std::uint8_t*>(
            selected_status_object(static_cast<std::uint16_t>(index)));
        if (object == nullptr) return 6;
        seed_object(object, index);
      }
      draw_status_map_layer_427ff2();
      for (std::size_t index = 0; index < vector.count; ++index) {
        append_object(object_output, static_cast<const std::uint8_t*>(
            selected_status_object(static_cast<std::uint16_t>(index))));
      }
    } else {
      return 5;
    }
    std::cout << "case=" << vector.name << " trace=" << trace
              << " object=" << object_output << '\n';
  }
  reset_status_render_dependencies();
  reset_status_map_render_dependencies();
  return 0;
}
