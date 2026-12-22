#pragma once

#include <caocao/native/dialog_flow.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/text_dialog_save_load.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace text_dialog_save_load_test_support {

constexpr std::uint32_t kObjectLabel = 0x52000000U;
constexpr std::uint32_t kHandleLabel = 0x53000000U;
constexpr std::uint32_t kDataLabel = 0x54000000U;
constexpr std::uint32_t kSourceLabel = 0x55000000U;
constexpr std::uint32_t kPathLabel = 0x56000000U;

struct Vector {
  std::string name;
  std::int32_t index{0};
  std::uint32_t confirm{0};
  std::uint32_t header{0};
  std::uint32_t open_zero{0};
  std::uint32_t open_editor{0};
  std::uint32_t editor{0};
  std::uint32_t config_first{0};
  std::uint32_t config_second{0};
  std::uint32_t transition_seed{0};
  std::uint32_t flag_seed{0};
  std::uint32_t map_seed{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::array<std::uint8_t, 0x56DC> data{};
  std::array<std::uint8_t, 0x5000> source{};
  std::array<char, 0x104> path{};
  std::array<std::uint8_t, 4> handle{};
  std::string events;
  std::uint32_t status_count{0};
  std::uint32_t action_count{0};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string fixed(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::uint32_t fnv1a(const std::uint8_t* data, std::size_t size) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= data[index];
    hash *= 16777619U;
  }
  return hash;
}

inline std::vector<std::string> split_tabs(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto separator = line.find('\t', start);
    fields.push_back(line.substr(
        start, separator == std::string::npos ? std::string::npos
                                              : separator - start));
    if (separator == std::string::npos) return fields;
    start = separator + 1;
  }
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    const auto fields = split_tabs(line);
    if (fields.size() != 12U) return {};
    result.push_back({
        fields[0], static_cast<std::int32_t>(parse_hex(fields[1])),
        parse_hex(fields[2]), parse_hex(fields[3]), parse_hex(fields[4]),
        parse_hex(fields[5]), parse_hex(fields[6]), parse_hex(fields[7]),
        parse_hex(fields[8]), parse_hex(fields[9]), parse_hex(fields[10]),
        parse_hex(fields[11]),
    });
  }
  return result;
}

inline void event(const std::string& value) {
  context().events += value + ';';
}

inline void __fastcall init_handle(void* handle, void*) noexcept {
  event("init:handle=" + fixed(kHandleLabel));
  *static_cast<std::uint32_t*>(handle) = 0U;
}

inline int __cdecl format_dialog(
    char* output, const char*, int index, const char* text) noexcept {
  event("format:index=" + fixed(static_cast<std::uint32_t>(index)) +
        ":slot=" + std::string(text));
  return std::snprintf(output, 0x104, "dialog-%d", index);
}

inline std::uint32_t __cdecl confirm_dialog(
    void*, const char*, const char*, std::uint32_t) noexcept {
  event("confirm");
  return context().vector->confirm;
}

inline void __cdecl show_error_dialog(
    void*, const char*, std::uint32_t, std::uint32_t) noexcept {
  event("error-dialog");
}

inline void __cdecl format_stage_name(
    char* output, std::uint32_t index, std::int32_t kind) noexcept {
  event("stage:index=" + fixed(index) + ":kind=" +
        fixed(static_cast<std::uint32_t>(kind)));
  std::snprintf(output, 0x104, "stage-%u-%d", index, kind);
}

inline std::uint32_t __cdecl open_file(
    void*, const char*, std::uint16_t mode) noexcept {
  event("open:mode=" + fixed(mode));
  if (mode == 0U) return context().vector->open_zero;
  if (mode == 2U) return context().vector->open_editor;
  return 0U;
}

inline std::uint32_t __fastcall read_file(
    void*, void*, void* buffer, std::uint32_t bytes) noexcept {
  event("read:bytes=" + fixed(bytes));
  if (bytes == 0x23U)
    *static_cast<std::uint8_t*>(buffer) = static_cast<std::uint8_t>(
        context().vector->header);
  return bytes;
}

inline std::uint32_t __fastcall release_file(void*, void*) noexcept {
  event("release");
  return 1;
}

inline std::uint32_t __fastcall close_file(void*, void*) noexcept {
  event("close");
  return 1;
}

inline void __cdecl reset_status() noexcept { event("reset-status"); }

inline void* __fastcall get_save_source(void*, void*) noexcept {
  event("source");
  return context().source.data();
}

inline void __cdecl copy_bytes(
    const void* source, void* destination, std::uint32_t bytes) noexcept {
  event("copy:bytes=" + fixed(bytes));
  std::memcpy(destination, source, bytes);
}

inline char* __cdecl copy_string(char* destination, const char* source) noexcept {
  event("string:" + fixed(static_cast<std::uint32_t>(
      source - reinterpret_cast<const char*>(context().data.data()))));
  return destination;
}

inline std::uint8_t* __fastcall decode_action_state(
    void*, void*, const std::uint8_t* source) noexcept {
  event("decode-action");
  return const_cast<std::uint8_t*>(source + 0x20U);
}

inline std::uint8_t* __fastcall decode_config(
    void* config, void*, std::uint8_t* source) noexcept {
  event("decode-config");
  caocao::native::write_global_byte_set_startup_mode_slot_1(source[0]);
  caocao::native::write_global_byte_set_startup_mode_slot_2(source[1]);
  return source + 2U;
}

inline std::uint16_t* __fastcall unpack_status(
    void*, void*, const std::uint16_t* source) noexcept {
  ++context().status_count;
  return const_cast<std::uint16_t*>(source + 0x12U);
}

inline std::uint8_t* __fastcall deserialize_action(
    void*, void*, const std::uint8_t* source) noexcept {
  ++context().action_count;
  return const_cast<std::uint8_t*>(source + 0x20U);
}

inline void __cdecl update_cursor(std::int32_t cursor) noexcept {
  event("cursor=" + fixed(static_cast<std::uint32_t>(cursor)));
}

inline std::uint32_t __fastcall load_scene(
    void*, void*, const char*) noexcept {
  event("load-scene");
  return 1;
}

inline std::uint32_t __cdecl editor_mode() noexcept {
  event("editor");
  return context().vector->editor;
}

inline std::uint32_t __fastcall destroy_window_state(void*, void*) noexcept {
  event("destroy-window");
  return 1;
}

inline std::uint8_t __fastcall read_mode_byte(const void*, void*) noexcept {
  event("mode-byte");
  return 0x2AU;
}

inline std::uint32_t __fastcall forward_window_mode(
    void*, void*, std::uint32_t value) noexcept {
  event("forward-mode=" + fixed(value));
  return value;
}

inline void __cdecl render_action_text(char*) noexcept {
  event("render-text");
}

inline char* __cdecl current_directory_path(const char*) noexcept {
  event("current-path");
  return context().path.data();
}

inline std::uint32_t __cdecl create_file(void*, const char*) noexcept {
  event("create");
  return 1;
}

inline void __fastcall read_state_stream(void*, void*, void*) noexcept {
  event("read-state");
}

inline std::uint8_t* __cdecl data_buffer() noexcept {
  return context().data.data();
}

inline std::string run(const Vector& vector) {
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.data.fill(0U);
  ctx.source.fill(0U);
  ctx.path.fill(0);
  ctx.handle.fill(0U);
  ctx.events.clear();
  ctx.status_count = 0U;
  ctx.action_count = 0U;
  ctx.data[0x2DAU] = static_cast<std::uint8_t>(vector.config_first);
  ctx.data[0x2DBU] = static_cast<std::uint8_t>(vector.config_second);

  using namespace caocao::native;
  reset_text_dialog_save_load_state();
  attract_transition_state() = vector.transition_seed;
  set_state_flag(vector.flag_seed);
  set_map_resource_selection(vector.map_seed);
  text_dialog_save_load_dependencies() = {
      &init_handle, &format_dialog, &confirm_dialog, &show_error_dialog,
      &format_stage_name, &open_file, &read_file, &release_file, &close_file,
      &reset_status, &get_save_source, &copy_bytes, &copy_string,
      &decode_action_state, &decode_config, &unpack_status,
      &deserialize_action, &update_cursor, &load_scene, &editor_mode,
      &destroy_window_state, &read_mode_byte, &forward_window_mode,
      &render_action_text, &current_directory_path, &create_file,
      &read_state_stream, &data_buffer,
  };

  std::array<std::uint8_t, 0x280> object{};
  *reinterpret_cast<void**>(object.data() + 0x0CU) =
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x61000000U));
  std::memcpy(object.data() + 0x78U, "SLOT0", 6U);
  for (std::size_t slot = 1; slot < 10U; ++slot) {
    const auto text = "SLOT" + std::to_string(slot);
    std::memcpy(object.data() + 0x78U + slot * 0x32U, text.c_str(),
                text.size() + 1U);
  }
  const auto result = load_text_dialog_progress(
      object.data(), nullptr, static_cast<std::uint32_t>(vector.index));
  reset_text_dialog_save_load_dependencies();

  std::ostringstream output;
  if (ctx.events.find("slot=SLOT") != std::string::npos) {
    const auto slot = ctx.events.find("slot=");
    const auto end = ctx.events.find(';', slot);
    ctx.events.replace(slot + 5U, end - slot - 5U,
                       "SLOT" + std::to_string(vector.index));
  }
  const auto menu = caocao::native::menu_reset_values();
  output << ctx.events << "result=" << fixed(result)
         << ":status-count=" << fixed(ctx.status_count)
         << ":action-count=" << fixed(ctx.action_count)
         << ":scene=" << fixed(scene_status_mode())
         << ":dialog-status=" << fixed(static_cast<std::uint32_t>(
                dialog_flow_state().status_run_start_dialog_flow))
         << ":transition=" << fixed(attract_transition_state())
         << ":flag=" << fixed(state_flag())
         << ":map=" << fixed(map_resource_selection())
         << ":config=" << fixed(read_global_byte_render_status_in_mode_two())
         << ',' << fixed(read_global_byte_default_read_selector())
         << ":menu=" << fixed(menu[0]) << ',' << fixed(menu[1]) << ','
         << fixed(menu[2]) << ":data=" << fixed(fnv1a(ctx.data.data(), 0x5000));
  return output.str();
}

}  // namespace text_dialog_save_load_test_support
