#pragma once

#include <caocao/native/quantity_dialog_control_setup.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace quantity_dialog_control_setup_test_support {

constexpr std::uint32_t kObjectNormalized = 0x51000000U;

struct SetupVector {
  std::string name;
  std::uint32_t dialog{0};
  std::uint32_t mode{0};
  std::uint32_t quantity{0};
  std::uint32_t factor{0};
  std::uint32_t action{0};
  std::uint32_t item_window{0};
  std::int32_t set_text_result{0};
  std::intptr_t send_result{0};
  std::uintptr_t focus_result{0};
  std::uint32_t condition{0};
  std::uint32_t identity{0};
  std::uint32_t dispatch_result{0};
};

struct SetupOutput {
  std::string events;
  std::array<std::uint8_t, 0x50> buffer{};
  std::uint32_t result{0};
};

struct Context {
  const SetupVector* vector{nullptr};
  void* object{nullptr};
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_s32(const std::string& text) {
  return static_cast<std::int32_t>(parse_hex(text));
}

inline std::string fixed(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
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

inline std::vector<std::vector<std::string>> load_rows(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<std::vector<std::string>> rows;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (!line.empty()) rows.push_back(split_tabs(line));
  }
  return rows;
}

inline std::vector<SetupVector> load_setup_vectors(const char* path) {
  std::vector<SetupVector> result;
  for (const auto& fields : load_rows(path)) {
    if (fields.size() != 13U) return {};
    SetupVector vector;
    vector.name = fields[0];
    vector.dialog = parse_hex(fields[1]);
    vector.mode = parse_hex(fields[2]);
    vector.quantity = parse_hex(fields[3]);
    vector.factor = parse_hex(fields[4]);
    vector.action = parse_hex(fields[5]);
    vector.item_window = parse_hex(fields[6]);
    vector.set_text_result = parse_s32(fields[7]);
    vector.send_result = static_cast<std::intptr_t>(parse_s32(fields[8]));
    vector.focus_result = parse_hex(fields[9]);
    vector.condition = parse_hex(fields[10]);
    vector.identity = parse_hex(fields[11]);
    vector.dispatch_result = parse_hex(fields[12]);
    result.push_back(std::move(vector));
  }
  return result;
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::intptr_t __stdcall send_dialog_item(
    void* dialog, std::int32_t control, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept {
  auto& ctx = context();
  ctx.events += "senditem:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(dialog))) +
      ":control=" + fixed(static_cast<std::uint32_t>(control)) + ":message=" +
      fixed(message) + ":wparam=" + fixed(static_cast<std::uint32_t>(wparam)) +
      ":lparam=" + fixed(static_cast<std::uint32_t>(lparam)) + ";";
  return ctx.vector->send_result;
}

inline void* __stdcall get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  auto& ctx = context();
  ctx.events += "getitem:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(dialog))) +
      ":control=" + fixed(static_cast<std::uint32_t>(control)) + ";";
  return reinterpret_cast<void*>(ctx.vector->item_window);
}

inline void* __stdcall set_focus(void* window) noexcept {
  auto& ctx = context();
  ctx.events += "focus:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
      ";";
  return reinterpret_cast<void*>(ctx.vector->focus_result);
}

inline void __fastcall update_value(
    void* object, void*, std::uint32_t value,
    std::int32_t translated) noexcept {
  auto& ctx = context();
  (void)object;
  ctx.events += "update:object=" + fixed(kObjectNormalized) + ":value=" +
      fixed(value) + ":translated=" +
      fixed(static_cast<std::uint32_t>(translated)) + ";";
}

inline void __cdecl format_window_text(
    void* window, const char* format, std::uint32_t first,
    std::uint32_t second) noexcept {
  auto& ctx = context();
  ctx.events += "formatwindow:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
      ":format=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(format))) +
      ":first=" + fixed(first) + ":second=" + fixed(second) + ";";
}

inline std::uint32_t __fastcall condition_value(
    const std::uint8_t* record, void*, std::uint32_t value) noexcept {
  auto& ctx = context();
  ctx.events += "condition:entry=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(record))) +
      ":value=" + fixed(value) + ";";
  return ctx.vector->condition;
}

inline std::uintptr_t __fastcall identity(
    const std::uint8_t* entry, void*) noexcept {
  auto& ctx = context();
  ctx.events += "identity:entry=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(entry))) +
      ";";
  return ctx.vector->identity;
}

inline void __cdecl format_fragment(
    void* receiver, const char* format, std::uintptr_t value) noexcept {
  auto& ctx = context();
  (void)receiver;
  ctx.events += "formatfragment:object=" + fixed(kObjectNormalized) +
      ":format=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(format))) +
      ":value=" + fixed(static_cast<std::uint32_t>(value)) + ";";
}

inline std::int32_t __stdcall enable_window(
    void* window, std::int32_t enabled) noexcept {
  auto& ctx = context();
  ctx.events += "enable:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
      ":enabled=" + fixed(static_cast<std::uint32_t>(enabled)) + ";";
  return 1;
}

inline std::int32_t __stdcall set_dialog_text(
    void* dialog, std::int32_t control, const char* text) noexcept {
  auto& ctx = context();
  ctx.events += "settext:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(dialog))) +
      ":control=" + fixed(static_cast<std::uint32_t>(control)) + ":text=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(text))) +
      ";";
  return ctx.vector->set_text_result;
}

inline std::uint32_t __fastcall dispatch_vtable_10(
    void* object, void*) noexcept {
  auto& ctx = context();
  store_u32(object, 0x38U, 1U);
  ctx.events += "dispatch:object=" + fixed(kObjectNormalized) + ";";
  return ctx.vector->dispatch_result;
}

inline SetupOutput run_setup(const SetupVector& vector) {
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.events.clear();

  SetupOutput output;
  output.buffer.fill(0xA5U);
  store_u32(output.buffer.data(), 0x00U, 0x12345678U);
  store_u32(output.buffer.data(), 0x04U, vector.dialog);
  store_u32(output.buffer.data(), 0x3CU, vector.mode);
  output.buffer[0x40U] = static_cast<std::uint8_t>(vector.quantity);
  output.buffer[0x41U] = static_cast<std::uint8_t>(vector.factor);
  store_u32(output.buffer.data(), 0x44U, vector.action);
  ctx.object = output.buffer.data();

  using namespace caocao::native;
  quantity_dialog_control_setup_dependencies() = {
      &send_dialog_item,
      &get_dialog_item,
      &set_focus,
      &update_value,
      &format_window_text,
      &condition_value,
      &identity,
      &format_fragment,
      &enable_window,
      &set_dialog_text,
      &dispatch_vtable_10,
  };
  output.result = initialize_quantity_dialog_controls_46dfa0(
      output.buffer.data(), nullptr);
  reset_quantity_dialog_control_setup_dependencies();
  output.events = ctx.events;
  ctx.object = nullptr;
  return output;
}

inline std::string buffer_hex(const std::array<std::uint8_t, 0x50>& buffer) {
  std::ostringstream stream;
  for (const auto byte : buffer) {
    stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(2)
           << static_cast<std::uint32_t>(byte);
  }
  return stream.str();
}

}  // namespace quantity_dialog_control_setup_test_support
