#pragma once

#include <caocao/native/quantity_dialog_input.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace quantity_dialog_input_test_support {

constexpr std::uint32_t kObjectNormalized = 0x51000000U;

struct UpdateVector {
  std::string name;
  std::uint32_t dialog{0};
  std::uint32_t mode{0};
  std::uint32_t quantity{0};
  std::uint32_t factor{0};
  std::uint32_t action{0};
  std::uint32_t multiplier{0};
  std::uint32_t digits{0};
  std::uint32_t value{0};
  std::int32_t translated{0};
  std::uint32_t item_window{0};
  std::int32_t set_text_result{0};
  std::int32_t set_int_result{0};
  std::int32_t enable_result{0};
  std::intptr_t send_result{0};
  std::uint32_t condition{0};
  std::uint32_t scaled{0};
  std::uint32_t identity{0};
};

struct RouteVector {
  std::string name;
  std::uint32_t dialog{0};
  std::uint32_t message{0};
  std::uint32_t wparam{0};
  std::uint32_t notification_window{0};
  std::uint32_t notification_code{0};
  std::uint32_t get_value{0};
  std::int32_t translated{0};
  std::uint32_t dispatch_result{0};
};

struct UpdateOutput {
  std::string events;
  std::array<std::uint8_t, 0x50> buffer{};
};

struct RouteOutput {
  std::string events;
  std::uint32_t result{0};
};

struct Context {
  const UpdateVector* update{nullptr};
  const RouteVector* route{nullptr};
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

inline std::vector<UpdateVector> load_update_vectors(const char* path) {
  std::vector<UpdateVector> result;
  for (const auto& fields : load_rows(path)) {
    if (fields.size() != 19U) return {};
    UpdateVector vector;
    vector.name = fields[0];
    vector.dialog = parse_hex(fields[1]);
    vector.mode = parse_hex(fields[2]);
    vector.quantity = parse_hex(fields[3]);
    vector.factor = parse_hex(fields[4]);
    vector.action = parse_hex(fields[5]);
    vector.multiplier = parse_hex(fields[6]);
    vector.digits = parse_hex(fields[7]);
    vector.value = parse_hex(fields[8]);
    vector.translated = parse_s32(fields[9]);
    vector.item_window = parse_hex(fields[10]);
    vector.set_text_result = parse_s32(fields[11]);
    vector.set_int_result = parse_s32(fields[12]);
    vector.enable_result = parse_s32(fields[13]);
    vector.send_result = static_cast<std::intptr_t>(parse_s32(fields[14]));
    vector.condition = parse_hex(fields[15]);
    vector.scaled = parse_hex(fields[16]);
    vector.identity = parse_hex(fields[17]);
    // Field 18 is reserved for an independent render-result probe value.
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::vector<RouteVector> load_route_vectors(const char* path) {
  std::vector<RouteVector> result;
  for (const auto& fields : load_rows(path)) {
    if (fields.size() != 9U) return {};
    RouteVector vector;
    vector.name = fields[0];
    vector.dialog = parse_hex(fields[1]);
    vector.message = parse_hex(fields[2]);
    vector.wparam = parse_hex(fields[3]);
    vector.notification_window = parse_hex(fields[4]);
    vector.notification_code = parse_hex(fields[5]);
    vector.get_value = parse_hex(fields[6]);
    vector.translated = parse_s32(fields[7]);
    vector.dispatch_result = parse_hex(fields[8]);
    result.push_back(std::move(vector));
  }
  return result;
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline void store_u8(void* object, std::size_t offset, std::uint8_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::int32_t __stdcall set_dialog_text(
    void* dialog, std::int32_t control, const char* text) noexcept {
  auto& ctx = context();
  ctx.events += "settext:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(dialog))) +
      ":control=" + fixed(static_cast<std::uint32_t>(control)) + ":text=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(text))) +
      ";";
  return ctx.update->set_text_result;
}

inline std::int32_t __stdcall set_dialog_int(
    void* dialog, std::int32_t control, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  auto& ctx = context();
  ctx.events += "setint:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(dialog))) +
      ":control=" + fixed(static_cast<std::uint32_t>(control)) + ":value=" +
      fixed(value) + ":signed=" +
      fixed(static_cast<std::uint32_t>(signed_value)) + ";";
  return ctx.update->set_int_result;
}

inline std::uint32_t __stdcall get_dialog_int(
    void* dialog, std::int32_t control, std::int32_t* translated,
    std::int32_t signed_value) noexcept {
  auto& ctx = context();
  ctx.events += "getint:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(dialog))) +
      ":control=" + fixed(static_cast<std::uint32_t>(control)) + ":signed=" +
      fixed(static_cast<std::uint32_t>(signed_value)) + ";";
  *translated = ctx.route->translated;
  return ctx.route->get_value;
}

inline void* __stdcall get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  auto& ctx = context();
  ctx.events += "getitem:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(dialog))) +
      ":control=" + fixed(static_cast<std::uint32_t>(control)) + ";";
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(ctx.update->item_window));
}

inline std::int32_t __stdcall enable_window(
    void* window, std::int32_t enabled) noexcept {
  auto& ctx = context();
  ctx.events += "enable:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
      ":enabled=" + fixed(static_cast<std::uint32_t>(enabled)) + ";";
  return ctx.update->enable_result;
}

inline std::intptr_t __stdcall send_dialog_item(
    void* dialog, std::int32_t control, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept {
  auto& ctx = context();
  ctx.events += "senditem:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(dialog))) +
      ":control=" + fixed(static_cast<std::uint32_t>(control)) + ":message=" +
      fixed(message) + ":wparam=" +
      fixed(static_cast<std::uint32_t>(wparam)) + ":lparam=" +
      fixed(static_cast<std::uint32_t>(lparam)) + ";";
  return ctx.update->send_result;
}

inline std::uint32_t __fastcall condition_value(
    const std::uint8_t* entry, void*, std::uint32_t modifier) noexcept {
  auto& ctx = context();
  ctx.events += "condition:entry=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(entry))) +
      ":modifier=" + fixed(modifier) + ";";
  return ctx.update->condition;
}

inline std::uint32_t __fastcall scaled_byte(
    const std::uint8_t* entry, void*) noexcept {
  auto& ctx = context();
  ctx.events += "scaled:entry=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(entry))) +
      ";";
  return ctx.update->scaled;
}

inline std::uintptr_t __fastcall identity(
    const std::uint8_t* entry, void*) noexcept {
  auto& ctx = context();
  ctx.events += "identity:entry=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(entry))) +
      ";";
  return ctx.update->identity;
}

inline void __cdecl format_fragment(
    void* receiver, const char* format, std::uint32_t value) noexcept {
  auto& ctx = context();
  ctx.events += "format:object=" + fixed(kObjectNormalized) + ":format=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(format))) +
      ":value=" + fixed(value) + ";";
}

inline void __fastcall render_purchase_message(
    void* receiver, void*) noexcept {
  (void)receiver;
  context().events += "purchase;";
}

inline UpdateOutput run_update(const UpdateVector& vector) {
  auto& ctx = context();
  ctx.update = &vector;
  ctx.events.clear();
  UpdateOutput output;
  output.buffer.fill(0xA5U);
  std::memcpy(output.buffer.data() + 0x04U, &vector.dialog,
              sizeof(vector.dialog));
  std::memcpy(output.buffer.data() + 0x3CU, &vector.mode, sizeof(vector.mode));
  std::memcpy(output.buffer.data() + 0x40U, &vector.quantity,
              sizeof(vector.quantity));
  std::memcpy(output.buffer.data() + 0x41U, &vector.factor,
              sizeof(vector.factor));
  std::memcpy(output.buffer.data() + 0x44U, &vector.action,
              sizeof(vector.action));
  std::memcpy(output.buffer.data() + 0x48U, &vector.multiplier,
              sizeof(vector.multiplier));
  std::memcpy(output.buffer.data() + 0x4CU, &vector.digits,
              sizeof(vector.digits));
  ctx.object = output.buffer.data();
  using namespace caocao::native;
  quantity_dialog_value_update_dependencies() = {
      &set_dialog_text, &set_dialog_int, &get_dialog_item, &enable_window,
      &send_dialog_item, &condition_value, &scaled_byte, &identity,
      &format_fragment, &render_purchase_message,
  };
  update_quantity_dialog_value_46e1ac(output.buffer.data(), nullptr,
                                      vector.value, vector.translated);
  reset_quantity_dialog_value_update_dependencies();
  ctx.object = nullptr;
  output.events = ctx.events;
  return output;
}

inline std::int32_t __stdcall hide_caret(void* window) noexcept {
  auto& ctx = context();
  ctx.events += "hide:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
      ";";
  return 1;
}

inline std::uint32_t __stdcall route_get_dialog_int(
    void* dialog, std::int32_t control, std::int32_t* translated,
    std::int32_t signed_value) noexcept {
  auto& ctx = context();
  ctx.events += "getint:window=" +
      fixed(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(dialog))) +
      ":control=" + fixed(static_cast<std::uint32_t>(control)) + ":signed=" +
      fixed(static_cast<std::uint32_t>(signed_value)) + ";";
  *translated = ctx.route->translated;
  return ctx.route->get_value;
}

inline void __fastcall update_value(
    void* object, void*, std::uint32_t value,
    std::int32_t translated) noexcept {
  auto& ctx = context();
  ctx.events += "update:object=" + fixed(kObjectNormalized) + ":value=" +
      fixed(value) + ":translated=" + fixed(static_cast<std::uint32_t>(translated)) +
      ";";
}

inline std::uint32_t __fastcall dispatch_virtual(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& ctx = context();
  ctx.events += "dispatch:object=" + fixed(kObjectNormalized) + ":message=" +
      fixed(message) + ":wparam=" + fixed(wparam) + ":lparam=" +
      fixed(0x71000000U) + ";";
  return ctx.route->dispatch_result;
}

struct Notification {
  std::uint32_t window;
  std::uint32_t reserved;
  std::uint32_t code;
};

inline RouteOutput run_route(const RouteVector& vector) {
  auto& ctx = context();
  ctx.route = &vector;
  ctx.events.clear();
  std::array<std::uint8_t, 0x50> object{};
  object.fill(0xA5U);
  store_u32(object.data(), 0x00U, 0x12345678U);
  store_u32(object.data(), 0x04U, vector.dialog);
  Notification notification{vector.notification_window, 0, vector.notification_code};
  using namespace caocao::native;
  quantity_dialog_window_message_dependencies() = {
      &route_get_dialog_int,
      &hide_caret,
      &update_value,
      &dispatch_virtual,
  };
  RouteOutput output;
  output.result = handle_quantity_dialog_message_46de9c(
      object.data(), nullptr, vector.message, vector.wparam,
      static_cast<std::uintptr_t>(reinterpret_cast<std::uintptr_t>(&notification)));
  reset_quantity_dialog_window_message_dependencies();
  output.events = ctx.events;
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

}  // namespace quantity_dialog_input_test_support
