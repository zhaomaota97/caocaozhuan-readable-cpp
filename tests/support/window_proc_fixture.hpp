#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>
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

namespace window_proc_test_support {

using namespace caocao::native;

constexpr std::array<const char*, 22> kFields = {
    "operation", "window", "message", "wparam", "lparam",
    "callback_value", "block_copy", "surface_count", "palette",
    "legacy_mode", "realize_result", "invalidate_result", "def_result",
    "begin_dc", "surface_window_0", "surface_window_1", "surface_width",
    "surface_height", "exit_code", "surface_dc_0", "surface_dc_1",
    "initial_active"};

struct Vector {
  std::string name;
  std::array<std::uint32_t, kFields.size()> values{};

  std::uint32_t operator[](const char* field) const {
    for (std::size_t index = 0; index < kFields.size(); ++index) {
      if (std::string(kFields[index]) == field) return values[index];
    }
    throw std::runtime_error("unknown window procedure vector field");
  }
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open window procedure vectors");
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
    if (!row) throw std::runtime_error("malformed window procedure vector");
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

namespace detail {

inline std::string events;
inline std::uint32_t realize_result = 1;
inline std::uint32_t invalidate_result = 1;
inline std::uint32_t def_result = 0xdeadbeefU;
inline std::uint32_t begin_dc = 0x70000000U;

inline std::uint32_t word(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void __cdecl app_callback_bool(std::int32_t value) noexcept {
  events += "callback-bool:" + hex8(static_cast<std::uint32_t>(value)) + '/';
}

inline void __cdecl app_callback_none() noexcept {
  events += "callback-none/";
}

inline void* __stdcall begin_paint(void* window, void*) noexcept {
  events += "begin:" + hex8(word(window)) + '/';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(begin_dc));
}

inline std::int32_t __stdcall end_paint(void* window, const void*) noexcept {
  events += "end:" + hex8(word(window)) + '/';
  return 1;
}

inline std::uintptr_t __stdcall def_window_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  events += "def:" + hex8(word(window)) + ':' + hex8(message) + ':' +
            hex8(wparam) + ':' + hex8(static_cast<std::uint32_t>(lparam)) + '/';
  return def_result;
}

inline void __stdcall post_quit_message(std::int32_t exit_code) noexcept {
  events += "quit:" + hex8(static_cast<std::uint32_t>(exit_code)) + '/';
}

inline std::int32_t __stdcall destroy_window(void* window) noexcept {
  events += "destroy:" + hex8(word(window)) + '/';
  return 1;
}

inline void __stdcall exit_process(std::uint32_t exit_code) noexcept {
  events += "exit:" + hex8(exit_code) + '/';
}

inline std::int32_t __stdcall invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  events += "invalidate:" + hex8(word(window)) + ':' + hex8(word(rectangle)) +
            ':' + hex8(erase) + '/';
  return static_cast<std::int32_t>(invalidate_result);
}

inline void* __stdcall select_palette(void* dc, void* palette,
                                      std::int32_t background) noexcept {
  events += "select:" + hex8(word(dc)) + ':' + hex8(word(palette)) + ':' +
            hex8(background) + '/';
  return nullptr;
}

inline std::uint32_t __stdcall realize_palette(void* dc) noexcept {
  events += "realize:" + hex8(word(dc)) + '/';
  return realize_result;
}

inline std::uint32_t __stdcall set_dib_color_table(
    void* dc, std::uint32_t first, std::uint32_t count, void*) noexcept {
  events += "dib:" + hex8(word(dc)) + ':' + hex8(first) + ':' +
            hex8(count) + '/';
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

struct CallbackState {
  BeginPaintEntry begin = get_begin_paint_entry();
  EndPaintEntry end = get_end_paint_entry();
  DefWindowProcEntry def = get_def_window_proc_entry();
  PostQuitMessageEntry quit = get_post_quit_message_entry();
  DestroyWindowEntry destroy = get_destroy_window_entry();
  ExitProcessEntry exit = get_exit_process_entry();
  InvalidateRectEntry invalidate = get_invalidate_rect_entry();
  SelectPaletteEntry select = get_select_palette_entry();
  RealizePaletteEntry realize = get_realize_palette_entry();
  SetDibColorTableEntry dib = get_set_dib_color_table_entry();
  GetDeviceContextEntry get_dc = get_get_device_context_entry();
  ReleaseDeviceContextEntry release = get_release_device_context_entry();

  CallbackState() noexcept {
    set_begin_paint_entry(&begin_paint);
    set_end_paint_entry(&end_paint);
    set_def_window_proc_entry(&def_window_proc);
    set_post_quit_message_entry(&post_quit_message);
    set_destroy_window_entry(&destroy_window);
    set_exit_process_entry(&exit_process);
    set_invalidate_rect_entry(&invalidate_rect);
    set_select_palette_entry(&select_palette);
    set_realize_palette_entry(&realize_palette);
    set_set_dib_color_table_entry(&set_dib_color_table);
    set_get_device_context_entry(&get_device_context);
    set_release_device_context_entry(&release_device_context);
  }

  ~CallbackState() noexcept {
    set_begin_paint_entry(begin);
    set_end_paint_entry(end);
    set_def_window_proc_entry(def);
    set_post_quit_message_entry(quit);
    set_destroy_window_entry(destroy);
    set_exit_process_entry(exit);
    set_invalidate_rect_entry(invalidate);
    set_select_palette_entry(select);
    set_realize_palette_entry(realize);
    set_set_dib_color_table_entry(dib);
    set_get_device_context_entry(get_dc);
    set_release_device_context_entry(release);
  }
};

}  // namespace detail

inline void set_word(std::uint32_t address, std::uint32_t value) noexcept {
  set_differential_global_value(address, value);
}

inline std::string run(const Vector& vector) {
  detail::events.clear();
  detail::realize_result = vector["realize_result"];
  detail::invalidate_result = vector["invalidate_result"];
  detail::def_result = vector["def_result"];
  detail::begin_dc = vector["begin_dc"];
  detail::CallbackState callbacks;

  const auto callback = vector["callback_value"] == 0U
      ? std::uintptr_t{0}
      : (vector["message"] == 6U
             ? reinterpret_cast<std::uintptr_t>(&detail::app_callback_bool)
             : reinterpret_cast<std::uintptr_t>(&detail::app_callback_none));
  set_window_callback_run_slot_1(callback);
  set_window_callback_run_slot_2(callback);
  set_word(0x004bc02cU, vector["block_copy"]);
  set_word(0x004bc028U, vector["surface_count"]);
  set_word(0x004b8bdcU, vector["palette"]);
  set_word(0x004b7db0U, vector["legacy_mode"]);
  set_word(0x004b93b4U, vector["exit_code"]);
  set_word(0x004bc030U, vector["initial_active"]);
  set_word(0x004b9948U, 0U);
  set_word(0x004b994cU, 0U);
  set_word(0x004bbe80U, vector["surface_window_0"]);
  set_word(0x004bbe84U, vector["surface_window_1"]);
  set_word(0x004b9220U, vector["surface_width"]);
  set_word(0x004b9224U, vector["surface_width"]);
  set_word(0x004b9ae0U, vector["surface_height"]);
  set_word(0x004b9ae4U, vector["surface_height"]);
  set_word(0x004b9948U, vector["surface_dc_0"]);
  set_word(0x004b994cU, vector["surface_dc_1"]);
  set_word(0x004b8bd8U, 3U);
  set_word(0x004b9ad8U, 4U);
  set_renderer_input_state(0U);
  clear_input_queue();
  for (std::uint32_t offset = 0U; offset < 0x20U; offset += 2U) {
    set_differential_input_queue_value(0x004ba3c0U + offset, 0U);
  }

  std::uintptr_t result = 0;
  if (vector["operation"] == 0U) {
    result = window_proc_game_window_proc(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector["window"])),
        vector["message"], vector["wparam"],
        static_cast<std::intptr_t>(std::bit_cast<std::int32_t>(
            vector["lparam"])));
  } else {
    terminate_renderer(vector["exit_code"]);
  }

  const auto globals = global_state_snapshot();
  const auto input = input_queue_state_snapshot();
  std::ostringstream output;
  output << "name=" << vector.name << " result="
         << hex8(static_cast<std::uint32_t>(result)) << " events="
         << detail::events << " callback=" << (globals.value_global_state_snapshot_slot_1 != 0U)
         << " block_copy=" << hex8(globals.value_global_state_snapshot_slot_34) << ':'
         << hex8(globals.value_global_state_snapshot_slot_32) << " active="
         << hex8(globals.value_global_state_snapshot_slot_32) << " input_state="
         << hex8(renderer_input_state()) << " input_count="
         << hex8(input.count) << " input_read=" << hex8(input.read_index);
  for (std::size_t index = 0; index < input.values.size(); ++index) {
    output << " i" << index << '=' << hex8(input.values[index]);
  }
  output << " exit=" << hex8(globals.value_global_state_snapshot_slot_31);
  return output.str();
}

}  // namespace window_proc_test_support
