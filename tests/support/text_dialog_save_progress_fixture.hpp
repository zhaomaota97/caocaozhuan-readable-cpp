#pragma once

#include <caocao/native/dialog_flow.hpp>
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

namespace text_dialog_save_progress_test_support {

constexpr std::uint32_t kHandleLabel = 0x53000000U;
constexpr std::uint32_t kTitleLabel = 0x62000000U;

struct Vector {
  std::string name;
  std::uint32_t index{0};
  std::uint32_t confirm{0};
  std::uint32_t open_state{0};
  std::uint32_t editor{0};
  std::uint32_t config_first{0};
  std::uint32_t config_third{0};
  std::uint32_t editor_value{0};
  std::uint32_t regular_value{0};
  std::uint32_t record_byte{0};
  std::uint32_t unit_fill{0};
  std::uint32_t status_fill{0};
  std::uint32_t action_fill{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::array<std::uint8_t, 0x56DC> data{};
  std::array<char, 0x104> path{};
  std::array<std::uint8_t, 4> handle{};
  std::string events;
  std::uint32_t status_count{0};
  std::uint32_t action_count{0};
  std::uint32_t payload_bytes{0};
  std::uint32_t payload_hash{0};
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
    if (fields.size() != 13U) return {};
    result.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8]),
        parse_hex(fields[9]), parse_hex(fields[10]), parse_hex(fields[11]),
        parse_hex(fields[12]),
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
    char* output, const char*, int index, const char*) noexcept {
  event("format:index=" + fixed(static_cast<std::uint32_t>(index)));
  return std::snprintf(output, 0x104, "dialog-%d", index);
}

inline std::uint32_t __cdecl confirm_dialog(
    void*, const char*, const char*, std::uint32_t) noexcept {
  event("confirm");
  return context().vector->confirm;
}

inline void __cdecl fixed_dialog(
    void*, const char*, std::uint32_t first,
    std::uint32_t second) noexcept {
  event("fixed-dialog:" + fixed(first) + ':' + fixed(second));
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
  if (mode == 1U) return context().vector->open_state;
  return 1U;
}

inline std::uint32_t __fastcall release_file(void*, void*) noexcept {
  event("release");
  return 1U;
}

inline std::uint32_t __fastcall close_file(void*, void*) noexcept {
  event("close");
  return 1U;
}

inline void __cdecl update_cursor(std::int32_t cursor) noexcept {
  event("cursor=" + fixed(static_cast<std::uint32_t>(cursor)));
}

inline std::uint8_t __fastcall read_record_byte(const void*, void*) noexcept {
  event("record-byte");
  return static_cast<std::uint8_t>(context().vector->record_byte);
}

inline std::uint8_t __fastcall read_config_first(const void*, void*) noexcept {
  event("config-first");
  return static_cast<std::uint8_t>(context().vector->config_first);
}

inline std::uint32_t __fastcall read_action_state(void*, void*) noexcept {
  event("state-byte");
  return context().vector->config_third;
}

inline std::uint8_t __fastcall read_editor_value(const void*, void*) noexcept {
  event("branch:editor");
  return static_cast<std::uint8_t>(context().vector->editor_value);
}

inline std::uint8_t __fastcall read_regular_value(const void*, void*) noexcept {
  event("branch:regular");
  return static_cast<std::uint8_t>(context().vector->regular_value);
}

inline char* __cdecl copy_string(char* destination, const char* source) noexcept {
  const bool action = source == reinterpret_cast<const char*>(0x004A1128U);
  event(std::string("string:") + (action ? "action" : "notification"));
  destination[0] = action ? 'A' : 'N';
  destination[1] = '\0';
  return destination;
}

inline std::uint8_t* __fastcall encode_unit(
    void*, void*, std::uint8_t* output) noexcept {
  event("encode-unit");
  std::memset(output, static_cast<int>(context().vector->unit_fill), 0x2A8U);
  return output + 0x2A8U;
}

inline std::uint8_t* __fastcall encode_config(
    void*, void*, std::uint8_t* output) noexcept {
  event("encode-config");
  output[0] = 0xAAU;
  output[1] = 0xBBU;
  return output + 2U;
}

inline std::uint16_t* __fastcall pack_status(
    const void*, void*, std::uint16_t* output) noexcept {
  ++context().status_count;
  std::memset(output, static_cast<int>(context().vector->status_fill), 0x24U);
  return reinterpret_cast<std::uint16_t*>(
      reinterpret_cast<std::uint8_t*>(output) + 0x24U);
}

inline std::uint8_t* __fastcall serialize_action(
    const void*, void*, std::uint8_t* output) noexcept {
  ++context().action_count;
  std::memset(output, static_cast<int>(context().vector->action_fill), 0x20U);
  return output + 0x20U;
}

inline std::uint32_t __fastcall save_scene(void*, void*, const char*) noexcept {
  event("save-scene");
  return 1U;
}

inline void __fastcall write_state_stream(void*, void*, void*) noexcept {
  event("write-state");
}

inline std::uint32_t __fastcall write_file(
    void*, void*, const void* buffer, std::uint32_t bytes) noexcept {
  auto& ctx = context();
  ctx.payload_bytes = bytes;
  ctx.payload_hash = fnv1a(static_cast<const std::uint8_t*>(buffer), bytes);
  event("write:bytes=" + fixed(bytes) + ":hash=" + fixed(ctx.payload_hash));
  return bytes;
}

inline std::uint32_t __fastcall write_file_at(
    void*, void*, std::int32_t offset, const void* buffer,
    std::uint32_t bytes) noexcept {
  event("write-at:offset=" + fixed(static_cast<std::uint32_t>(offset)) +
        ":bytes=" + fixed(bytes) + ":hash=" + fixed(fnv1a(
            static_cast<const std::uint8_t*>(buffer), bytes)));
  return bytes;
}

inline void* __fastcall get_scene_title(void*, void*) noexcept {
  event("scene-title");
  static std::array<std::uint8_t, 0x1E> title{};
  return title.data();
}

inline char* __cdecl current_directory_path(const char*) noexcept {
  event("current-path");
  return context().path.data();
}

inline std::uint32_t __cdecl create_file(void*, const char*) noexcept {
  event("create");
  return 1U;
}

inline std::uint32_t __cdecl editor_mode() noexcept {
  event("editor");
  return context().vector->editor;
}

inline std::uint8_t* __cdecl data_buffer() noexcept {
  return context().data.data();
}

inline void install_dependencies() {
  using namespace caocao::native;
  reset_text_dialog_save_load_dependencies();
  auto& deps = text_dialog_save_load_dependencies();
  deps.init_handle = &init_handle;
  deps.format_dialog = &format_dialog;
  deps.confirm_dialog = &confirm_dialog;
  deps.show_error_dialog = &fixed_dialog;
  deps.format_stage_name = &format_stage_name;
  deps.open_file = &open_file;
  deps.release_file = &release_file;
  deps.close_file = &close_file;
  deps.update_cursor = &update_cursor;
  deps.read_record_byte = &read_record_byte;
  deps.read_config_first_byte = &read_config_first;
  deps.read_action_state_value = &read_action_state;
  deps.read_editor_value = &read_editor_value;
  deps.read_regular_value = &read_regular_value;
  deps.copy_string = &copy_string;
  deps.encode_unit_record = &encode_unit;
  deps.encode_config = &encode_config;
  deps.pack_status = &pack_status;
  deps.serialize_action = &serialize_action;
  deps.save_scene = &save_scene;
  deps.write_state_stream = &write_state_stream;
  deps.write_file = &write_file;
  deps.write_file_at = &write_file_at;
  deps.get_scene_title = &get_scene_title;
  deps.current_directory_path = &current_directory_path;
  deps.create_file = &create_file;
  deps.editor_mode = &editor_mode;
  deps.data_buffer = &data_buffer;
}

inline std::string run(const Vector& vector) {
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.data.fill(0U);
  ctx.path.fill(0);
  ctx.handle.fill(0U);
  ctx.events.clear();
  ctx.status_count = 0U;
  ctx.action_count = 0U;
  ctx.payload_bytes = 0U;
  ctx.payload_hash = 0U;

  using namespace caocao::native;
  reset_text_dialog_save_load_state();
  install_dependencies();

  std::array<std::uint8_t, 0x280> object{};
  *reinterpret_cast<void**>(object.data() + 0x0CU) =
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x61000000U));
  for (std::size_t slot = 0; slot < 10U; ++slot) {
    const auto text = "SLOT" + std::to_string(slot);
    std::memcpy(object.data() + 0x78U + slot * 0x32U, text.c_str(),
                text.size() + 1U);
  }

  const auto result = save_text_dialog_progress_41b16a(
      object.data(), nullptr, vector.index);
  reset_text_dialog_save_load_dependencies();

  const auto& state = dialog_flow_state();
  std::ostringstream output;
  output << ctx.events << "result=" << fixed(result)
         << ":selected=" << fixed(state.selected_option_49773c)
         << ":marker=" << fixed(state.save_marker_497740)
         << ":status-count=" << fixed(ctx.status_count)
         << ":action-count=" << fixed(ctx.action_count)
         << ":payload-bytes=" << fixed(ctx.payload_bytes)
         << ":payload-hash=" << fixed(ctx.payload_hash)
         << ":data=" << fixed(fnv1a(ctx.data.data(), 0x56DCU));
  return output.str();
}

}  // namespace text_dialog_save_progress_test_support
