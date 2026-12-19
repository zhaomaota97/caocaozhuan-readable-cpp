#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/status_render.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

namespace {

struct Trace {
  std::string calls;
  std::uint32_t nested_address = 0x004aeb38U;
};

Trace trace{};

void check(bool condition) {
  if (!condition) std::abort();
}

void check_trace(const std::string& expected) {
  if (trace.calls != expected) {
    std::cerr << "expected: " << expected << "\nactual:   " << trace.calls
              << "\nexpected-size: " << expected.size()
              << " actual-size: " << trace.calls.size() << '\n';
    const auto common = std::min(expected.size(), trace.calls.size());
    for (std::size_t index = 0; index < common; ++index) {
      if (expected[index] != trace.calls[index]) {
        std::cerr << "first difference at " << index << " expected='"
                  << expected[index] << "' actual='" << trace.calls[index]
                  << "'\n";
        break;
      }
    }
    std::abort();
  }
}

void append_word(std::string& output, std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  for (int shift = 28; shift >= 0; shift -= 4) {
    output.push_back(digits[(value >> shift) & 0xfU]);
  }
}

void __cdecl select_surface(std::int32_t value) noexcept {
  trace.calls += "select=";
  append_word(trace.calls, static_cast<std::uint32_t>(value));
  trace.calls.push_back(';');
}

void __cdecl configure_surface(std::uint32_t state, std::uint32_t color,
                              std::uint32_t tail) noexcept {
  trace.calls += "configure=";
  append_word(trace.calls, state);
  trace.calls.push_back(',');
  append_word(trace.calls, color);
  trace.calls.push_back(',');
  append_word(trace.calls, tail);
  trace.calls.push_back(';');
}

void __cdecl copy_pair(void*) noexcept {
  trace.calls += "copy;";
}

void __cdecl store_pair(void*, std::uint32_t first,
                        std::uint32_t second) noexcept {
  trace.calls += "pair=";
  append_word(trace.calls, first & 0xffffU);
  trace.calls.push_back(',');
  append_word(trace.calls, second & 0xffffU);
  trace.calls.push_back(';');
}

std::uint32_t __cdecl nested_offset(const void*) noexcept {
  return trace.nested_address;
}

void __cdecl draw_bitmap(std::int32_t x, std::int32_t y,
                         std::uint32_t width, std::int32_t height,
                         const std::uint8_t* bitmap) noexcept {
  trace.calls += "draw=";
  append_word(trace.calls, static_cast<std::uint32_t>(x));
  trace.calls.push_back(',');
  append_word(trace.calls, static_cast<std::uint32_t>(y));
  trace.calls.push_back(',');
  append_word(trace.calls, width);
  trace.calls.push_back(',');
  append_word(trace.calls, static_cast<std::uint32_t>(height));
  trace.calls.push_back(',');
  append_word(trace.calls, static_cast<std::uint32_t>(
                               reinterpret_cast<std::uintptr_t>(bitmap)));
  trace.calls.push_back(';');
}

std::uint16_t __cdecl clip_footprint(std::uint32_t x, std::uint32_t y,
                                    std::uint32_t width,
                                    std::uint32_t height) noexcept {
  trace.calls += "clip=";
  for (const auto value : {x, y, width, height}) {
    append_word(trace.calls, value);
    trace.calls.push_back(',');
  }
  trace.calls.push_back(';');
  return 1;
}

void __cdecl select_map_status_objects() noexcept {
  trace.calls += "select-objects;";
}

void __cdecl sort_map_status_objects() noexcept {
  trace.calls += "sort-objects;";
}

void __cdecl configure_map_clip(std::int32_t x, std::int32_t y,
                                std::int32_t width,
                                std::int32_t height) noexcept {
  trace.calls += "clip-config=";
  for (const auto value : {x, y, width, height}) {
    append_word(trace.calls, static_cast<std::uint32_t>(value));
    trace.calls.push_back(',');
  }
  trace.calls.push_back(';');
}

std::uint16_t __cdecl read_map_word(std::size_t index) noexcept {
  return caocao::native::map_grid_word_from_current_pointer(index);
}

std::uint32_t __cdecl map_tile_source(std::uint32_t offset) noexcept {
  trace.calls += "tile=";
  append_word(trace.calls, offset);
  trace.calls += ",00001000;";
  return 0x001000U;
}

void __cdecl reduce_status_words() noexcept {
  trace.calls += "reduce;";
}

void __cdecl draw_map_layer() noexcept {
  trace.calls += "draw-map;";
}

void __cdecl retain_frame() noexcept {
  trace.calls += "retain;";
}

void __cdecl reset_map_flags() noexcept {
  trace.calls += "reset-map;";
}

void __cdecl release_frame() noexcept {
  trace.calls += "release;";
}

void __cdecl render_map_frame() noexcept {
  trace.calls += "render-frame;";
}

void __cdecl restore_palette() noexcept {
  trace.calls += "restore-palette";
}

void reset_trace() {
  trace.calls.clear();
  trace.nested_address = 0x004aeb38U;
}

void install_trace_dependencies() {
  auto& dependencies = caocao::native::status_render_dependencies();
  dependencies = {
      &select_surface,
      &configure_surface,
      &copy_pair,
      &store_pair,
      &nested_offset,
      &draw_bitmap,
      &clip_footprint,
  };
}

void install_map_trace_dependencies() {
  caocao::native::status_map_render_dependencies() = {
      &select_map_status_objects,
      &sort_map_status_objects,
      &configure_map_clip,
      &caocao::native::map_grid_flag_word,
      &read_map_word,
      &caocao::native::map_tile_draw_origin_x_49cef0,
      &caocao::native::map_grid_row_advance_49ceb0,
      &map_tile_source,
  };
}

void set_object_word(std::uint8_t* object, std::size_t offset,
                     std::uint16_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

void set_object_u32(std::uint8_t* object, std::size_t offset,
                    std::uint32_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

}  // namespace

int main() {
  using namespace caocao::native;
  reset_status_render_dependencies();
  reset_status_map_render_dependencies();
  reset_status_map_reset_dependencies();
  reset_status_map_frame_dependencies();
  reset_status_map_return_dependencies();
  install_trace_dependencies();
  install_map_trace_dependencies();

  seed_differential_game_status_state(0x00427e77U, 0U);
  std::array<std::uint8_t, 0x40> object{};
  set_object_word(object.data(), 0x1eU, 0x1111U);
  set_object_word(object.data(), 0x20U, 0x2222U);
  set_object_u32(object.data(), 0x10U, 0x004aeb38U);
  set_object_word(object.data(), 0x2eU, 2U);
  set_object_word(object.data(), 0x2aU, 3U);
  draw_status_object_42a2c4(object.data(), 0x0123U, 0x00c3U);
  check_trace(
      "copy;pair=00000123,00000083;draw=00000123,00000083,00000030,00000040,004aeb38;"
      "clip=00000123,00000083,00000030,00000040,;");

  reset_trace();
  draw_status_object_42a2c4(object.data(), 0x8000U, 0x0040U);
  check_trace(
      "copy;pair=00008000,00000000;draw=ffff8001,00000000,00000030,00000040,004aeb38;"
      "clip=00008000,00000000,00000030,00000040,;");

  reset_trace();
  for (std::size_t index = 0; index < 2; ++index) {
    const std::uint32_t object_address =
        0x0049cf68U + static_cast<std::uint32_t>(index * 0x40U);
    set_differential_game_status_value(
        object_address + 0x04U,
        static_cast<std::uint32_t>(index + 1U));
    set_differential_game_status_value(
        object_address + 0x06U,
        static_cast<std::uint32_t>(index + 2U));
    set_differential_game_status_value(object_address + 0x08U, 0U);
    set_differential_game_status_value(
        object_address + 0x10U, 0x004aeb38U);
    set_differential_selected_status_object_offset(
        static_cast<std::uint16_t>(index),
        static_cast<std::uint16_t>(index * 0x40U));
  }
  set_differential_global_value(0x00498074U, 2U);
  set_differential_global_value(0x0049ceb4U, 0U);
  set_differential_global_value(0x0049ceb6U, 0U);
  draw_status_objects_427a94();
  check_trace(
      "select=00000000;configure=00000004,00000000,00000000;"
      "copy;pair=0000fff0,0000fffc;draw=fffffff1,0000fffc,00000030,00000040,004aeb38;"
      "clip=0000fff0,0000fffc,00000030,00000040,;"
      "copy;pair=0000fff0,00000004;draw=fffffff1,00000004,00000030,00000040,004aeb38;"
      "clip=0000fff0,00000004,00000030,00000040,;"
      "configure=00000000,00000000,00000000;");

  reset_trace();
  set_differential_map_tile_globals(0xfff8U, 3U);
  set_differential_map_grid_pointer_offset(0U);
  for (std::size_t index = 0; index < kMapGridWords; ++index) {
    set_differential_map_grid_flag_word(index, 0U);
  }
  set_differential_map_grid_word(0U, 0x10U);
  set_differential_map_grid_word(3U, 0x11U);
  set_differential_map_grid_word(4U, 0x12U);
  set_differential_map_grid_word(226U, 0x13U);
  set_differential_map_grid_flag_word(0U, 1U);
  set_differential_map_grid_flag_word(kMapGridColumns, 1U);
  set_differential_map_grid_flag_word(kMapGridColumns + 1U, 3U);
  set_differential_map_grid_flag_word(kMapGridWords - 1U, 2U);
  set_differential_global_value(0x00498074U, 0U);
  draw_status_map_layer_427ff2();
  check_trace(
      "select-objects;sort-objects;"
      "clip-config=00000000,00000028,00000280,000001b8,;"
      "select=00000000;configure=00000000,00000000,00000000;"
      "tile=00000400,00001000;draw=0000fff8,00000028,00000008,00000008,00001000;"
      "tile=00000440,00001000;draw=0000fff8,00000030,00000008,00000008,00001000;"
      "tile=00000480,00001000;draw=00000000,00000030,00000008,00000008,00001000;"
      "tile=000004c0,00001000;draw=00000270,000001b0,00000008,00000008,00001000;"
      "select=00000000;configure=00000004,00000000,00000000;"
      "configure=00000000,00000000,00000000;"
      "clip-config=00000000,00000028,00000280,000001b8,;");

  reset_trace();
  status_map_reset_dependencies() = {
      &reduce_status_words,
      &draw_map_layer,
  };
  redraw_status_map_flags_428160();
  check_trace("reduce;draw-map;");
  const auto flags = map_grid_flags_snapshot();
  check(std::all_of(flags.begin(), flags.end(),
                    [](std::uint16_t value) { return value == 9U; }));

  reset_trace();
  status_map_frame_dependencies() = {
      &retain_frame,
      &reset_map_flags,
      &release_frame,
  };
  render_status_map_frame_4281b3();
  check_trace("retain;reset-map;release;");

  reset_trace();
  status_map_return_dependencies() = {
      &render_map_frame,
      &restore_palette,
  };
  check(render_status_map_428b05() == 0U);
  check_trace("render-frame;");
  reset_trace();
  check(render_status_map_and_restore_palette_428b11() == 0U);
  check_trace("render-frame;restore-palette");
  reset_status_render_dependencies();
  reset_status_map_render_dependencies();
  reset_status_map_reset_dependencies();
  reset_status_map_frame_dependencies();
  reset_status_map_return_dependencies();
  return 0;
}
