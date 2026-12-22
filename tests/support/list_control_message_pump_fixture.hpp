#pragma once

#include <caocao/native/list_control_message_pump.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace list_control_message_pump_test_support {

constexpr std::uint32_t kReceiver = 0x51000000U;
constexpr std::uint32_t kNormalCursorAddress = 0x00498018U;
constexpr std::uint32_t kPressedCursorAddress = 0x0049801CU;

struct Message {
  std::int32_t result{0};
  std::uint32_t window{0};
  std::uint32_t message{0};
  std::uint32_t wparam{0};
  std::uint32_t lparam{0};
};

struct Vector {
  std::string name;
  std::uint32_t window{0};
  std::uint32_t timer{0};
  std::uint32_t old_cursor{0};
  std::uint32_t normal_cursor{0};
  std::uint32_t pressed_cursor{0};
  std::uint32_t kill_result{0};
  std::uint32_t final_state{0};
  std::vector<Message> messages;
};

struct Context {
  const Vector* vector{nullptr};
  void* object{nullptr};
  std::size_t message_index{0};
  std::string events;
};

struct Output {
  std::string events;
  std::uint32_t result{0};
  std::array<std::uint8_t, 0x48> buffer{};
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
    if (fields.size() < 9U) return {};
    Vector vector;
    vector.name = fields[0];
    vector.window = parse_hex(fields[1]);
    vector.timer = parse_hex(fields[2]);
    vector.old_cursor = parse_hex(fields[3]);
    vector.normal_cursor = parse_hex(fields[4]);
    vector.pressed_cursor = parse_hex(fields[5]);
    vector.kill_result = parse_hex(fields[6]);
    vector.final_state = parse_hex(fields[7]);
    const auto count = parse_hex(fields[8]);
    if (fields.size() != 9U + count * 5U) return {};
    for (std::uint32_t index = 0; index < count; ++index) {
      const auto offset = 9U + index * 5U;
      vector.messages.push_back({
          parse_s32(fields[offset]),
          parse_hex(fields[offset + 1U]),
          parse_hex(fields[offset + 2U]),
          parse_hex(fields[offset + 3U]),
          parse_hex(fields[offset + 4U]),
      });
    }
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::uint32_t __stdcall set_timer(
    std::uint32_t window, std::uintptr_t identifier,
    std::uint32_t milliseconds, void* procedure) noexcept {
  auto& ctx = context();
  ctx.events += "T" + fixed(window) + ":" +
      fixed(static_cast<std::uint32_t>(identifier)) + ":" +
      fixed(milliseconds) + ":" +
      fixed(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(procedure))) + ";";
  return ctx.vector->timer;
}

inline std::uintptr_t __stdcall set_cursor(std::uintptr_t cursor) noexcept {
  auto& ctx = context();
  ctx.events += "S" + fixed(static_cast<std::uint32_t>(cursor)) + ";";
  return ctx.vector->old_cursor;
}

inline std::int32_t __stdcall get_message(
    caocao::native::NativeMessage32* message, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept {
  auto& ctx = context();
  const auto state = [&] {
    std::uint32_t value = 0;
    std::memcpy(&value, static_cast<std::uint8_t*>(ctx.object) + 0x28U,
                sizeof(value));
    return value;
  }();
  if (ctx.message_index < ctx.vector->messages.size()) {
    const auto& source = ctx.vector->messages[ctx.message_index++];
    message->window = source.window;
    message->message = source.message;
    message->wparam = source.wparam;
    message->lparam = source.lparam;
    message->time = static_cast<std::uint32_t>(0x40000000U +
                                                ctx.message_index);
    message->point_x = static_cast<std::int32_t>(ctx.message_index + 1U);
    message->point_y = static_cast<std::int32_t>(ctx.message_index + 2U);
    ctx.events += "G" + fixed(state) + ":" +
        fixed(static_cast<std::uint32_t>(source.result)) + ";";
    return source.result;
  }
  *message = {};
  ctx.events += "G" + fixed(state) + ":00000000;";
  return 0;
}

inline std::int32_t __stdcall translate(
    const caocao::native::NativeMessage32* message) noexcept {
  context().events += "M" + fixed(message->message) + ";";
  return 1;
}

inline std::intptr_t __stdcall dispatch(
    const caocao::native::NativeMessage32* message) noexcept {
  context().events += "D" + fixed(message->message) + ";";
  return 0;
}

inline std::int32_t __stdcall kill_timer(
    std::uint32_t window, std::uintptr_t identifier) noexcept {
  auto& ctx = context();
  ctx.events += "K" + fixed(window) + ":" +
      fixed(static_cast<std::uint32_t>(identifier)) + ";";
  return static_cast<std::int32_t>(ctx.vector->kill_result);
}

inline std::uint32_t __cdecl cursor_value(std::uint32_t address) noexcept {
  auto& ctx = context();
  if (address == kNormalCursorAddress) return ctx.vector->normal_cursor;
  if (address == kPressedCursorAddress) return ctx.vector->pressed_cursor;
  return 0xDEADBEEFU;
}

inline Output run(const Vector& vector) {
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.message_index = 0;
  ctx.events.clear();
  Output output;
  output.buffer.fill(0xA5U);
  std::memcpy(output.buffer.data() + 0x04U, &vector.window,
              sizeof(vector.window));
  ctx.object = output.buffer.data();
  using namespace caocao::native;
  list_control_message_pump_dependencies() = {
      &set_timer, &set_cursor, &get_message, &kill_timer, &translate,
      &dispatch, &cursor_value,
  };
  output.result = pump_list_control_messages_46d4d7(output.buffer.data());
  reset_list_control_message_pump_dependencies();
  ctx.object = nullptr;
  output.events = ctx.events;
  return output;
}

inline std::uint32_t load_u32(const Output& output, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, output.buffer.data() + offset, sizeof(value));
  return value;
}

}  // namespace list_control_message_pump_test_support
