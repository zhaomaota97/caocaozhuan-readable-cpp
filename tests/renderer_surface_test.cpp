#include <caocao/native/game_globals.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace {

std::uint32_t object_bits = 0;
std::vector<std::string> events;

std::uint32_t __stdcall mock_get_palette_entries(
    void*, std::uint32_t first, std::uint32_t count, void* output) noexcept {
  events.push_back("palette");
  auto* bytes = static_cast<std::uint8_t*>(output);
  for (std::uint32_t index = 0; index < count; ++index) {
    bytes[index * 4] = static_cast<std::uint8_t>(index);
    bytes[index * 4 + 1] = static_cast<std::uint8_t>(index + 7U);
    bytes[index * 4 + 2] = static_cast<std::uint8_t>(index + 13U);
    bytes[index * 4 + 3] = static_cast<std::uint8_t>(index + 19U);
  }
  return first == 0 && count == 256 ? count : 0;
}

std::uint32_t __stdcall set_dib_color_table(
    void*, std::uint32_t first, std::uint32_t count, void* colors) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(colors);
  if (first != 0 || count != 256 || bytes[0] != 13 || bytes[1] != 7 ||
      bytes[2] != 0 || bytes[3] != 0 || bytes[1020] != 12 ||
      bytes[1021] != 6 || bytes[1022] != 255 || bytes[1023] != 0) {
    events.push_back("bad-dib");
  } else {
    events.push_back("dib");
  }
  return count;
}

void* __stdcall mock_get_device_context(void* window) noexcept {
  events.push_back(window == reinterpret_cast<void*>(0x00110000U)
                       ? "dc" : "bad-dc");
  return reinterpret_cast<void*>(0x00330000U);
}

void* __stdcall mock_select_palette(
    void* device_context, void* palette, std::int32_t background) noexcept {
  if (device_context != reinterpret_cast<void*>(0x00330000U) ||
      palette != reinterpret_cast<void*>(0x00120000U) || background != 0) {
    events.push_back("bad-palette");
  } else {
    events.push_back("select");
  }
  return reinterpret_cast<void*>(0x00440000U);
}

std::uint32_t __stdcall mock_realize_palette(void* device_context) noexcept {
  events.push_back(device_context == reinterpret_cast<void*>(0x00330000U)
                       ? "realize" : "bad-realize");
  return 1U;
}

std::int32_t __stdcall mock_release_device_context(
    void* window, void* device_context) noexcept {
  if (window != reinterpret_cast<void*>(0x00110000U) ||
      device_context != reinterpret_cast<void*>(0x00330000U)) {
    events.push_back("bad-release");
  } else {
    events.push_back("release");
  }
  return 1;
}

std::int32_t __stdcall bitblt(
    void*, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, void*, std::int32_t source_x,
    std::int32_t source_y, std::uint32_t operation) noexcept {
  if (x != 10 || y != 20 || width != 80 || height != 40 ||
      source_x != 10 || source_y != 20 || operation != 0x00cc0020U) {
    events.push_back("bad-blit");
  } else {
    events.push_back("blit");
  }
  return 1;
}

std::int32_t __stdcall get_object(
    void*, std::int32_t size, void* output) noexcept {
  if (size != 24) return 0;
  auto* bytes = static_cast<std::uint8_t*>(output);
  std::memset(bytes, 0xa5, 24);
  std::memcpy(bytes + 20, &object_bits, sizeof(object_bits));
  return 24;
}

bool expect(bool condition) noexcept { return condition; }

}  // namespace

int main() {
  using namespace caocao::native;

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

  set_differential_global_value(0x004bd044U, 0);
  set_differential_global_value(0x004bc018U, 1);
  set_differential_global_value(0x004bc028U, 2);
  set_differential_global_value(0x004bc02cU, 0);
  set_differential_global_value(0x004b9220U, 320);
  set_differential_global_value(0x004b9ae0U, 200);
  set_differential_global_value(0x004b9948U, 0x00220000U);
  set_differential_global_value(0x004bbe80U, 0x00110000U);
  set_differential_global_value(0x004b8bdcU, 0x00120000U);
  set_differential_global_value(0x004b7db0U, 0);

  add_surface_dirty_rectangle_47c883(10, 20, 30, 40);
  auto state = surface_update_snapshot();
  if (!expect(state.rectangle_x_4b7dc8 == 10) ||
      !expect(state.rectangle_y_4b7f58 == 20) ||
      !expect(state.rectangle_width_4b7a90 == 30) ||
      !expect(state.rectangle_height_4b7c20 == 40)) return 1;

  add_surface_dirty_rectangle_47c883(20, 25, 40, 50);
  state = surface_update_snapshot();
  if (!expect(state.rectangle_x_4b7dc8 == 10) ||
      !expect(state.rectangle_y_4b7f58 == 20) ||
      !expect(state.rectangle_width_4b7a90 == 50) ||
      !expect(state.rectangle_height_4b7c20 == 55)) return 2;

  add_surface_dirty_rectangle_47c883(0, 5, 20, 15);
  state = surface_update_snapshot();
  if (!expect(state.rectangle_x_4b7dc8 == 0) ||
      !expect(state.rectangle_y_4b7f58 == 5) ||
      !expect(state.rectangle_width_4b7a90 == 60) ||
      !expect(state.rectangle_height_4b7c20 == 70)) return 3;

  const std::string accumulation_events = events.size() == 0 ? "" : "unexpected";
  if (!expect(accumulation_events.empty())) return 4;

  set_differential_global_value(0x004bd044U, 1);
  set_differential_global_value(0x004bc018U, 0);
  set_differential_global_value(0x004b9220U + 4U, 80);
  set_differential_global_value(0x004b9ae0U + 4U, 40);
  set_differential_global_value(0x004b9948U + 4U, 0x00220000U);
  set_differential_global_value(0x004bbe80U + 4U, 0x00110000U);
  add_surface_dirty_rectangle_47c883(10, 20, 100, 50);
  state = surface_update_snapshot();
  if (!expect(state.rectangle_width_4b7a90 == 0) ||
      !expect(state.rectangle_height_4b7c20 == 0) ||
      !expect(events.size() == 7) || !expect(events[0] == "palette") ||
      !expect(events[1] == "dib") || !expect(events[2] == "dc") ||
      !expect(events[3] == "select") || !expect(events[4] == "realize") ||
      !expect(events[5] == "blit") || !expect(events[6] == "release")) {
    return 5;
  }

  events.clear();
  set_differential_global_value(0x004b7db0U, 1);
  blend_surface_rectangle_47c966(1, 10, 20, 100, 50);
  if (!expect(events.size() == 5) || !expect(events[0] == "dc") ||
      !expect(events[4] == "release")) return 6;

  object_bits = 0x55667788U;
  set_differential_global_value(0x004b7750U + 4U, 0x00660000U);
  select_surface_draw_base_47cae3(1);
  state = surface_update_snapshot();
  if (!expect(state.current_surface_index == 1) ||
      !expect(state.draw_base_4ba21c == object_bits)) return 7;
  select_surface_draw_base_47cae3(2);
  if (!expect(surface_update_snapshot().current_surface_index == 1)) return 8;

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
