#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace input_pump_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t operation = 0;
  std::uint32_t queue_count = 0;
  std::uint32_t queue_write = 0;
  std::uint32_t queue_read = 0;
  std::uint32_t state = 0;
  std::uint32_t queue_seed = 0;
  std::uint32_t inject_after_empty = 0;
  std::uint32_t message_count = 0;
  std::array<std::uint32_t, 4> messages{};
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(
      std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vectors: " + path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 14> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    Vector vector;
    vector.name = fields[0];
    vector.function = parse_hex(fields[1]);
    vector.operation = parse_hex(fields[2]);
    vector.queue_count = parse_hex(fields[3]);
    vector.queue_write = parse_hex(fields[4]);
    vector.queue_read = parse_hex(fields[5]);
    vector.state = parse_hex(fields[6]);
    vector.queue_seed = parse_hex(fields[7]);
    vector.inject_after_empty = parse_hex(fields[8]);
    vector.message_count = parse_hex(fields[9]);
    for (std::size_t index = 0; index < vector.messages.size(); ++index) {
      vector.messages[index] = parse_hex(fields[10 + index]);
    }
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("vector file is empty");
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

namespace detail {

const Vector* active_vector = nullptr;
std::uint32_t message_index = 0;
std::string events;

inline std::int32_t __stdcall peek_message(
    NativeWindowMessage* message, void*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {
  auto resolved = 0U;
  if (active_vector != nullptr && message_index < active_vector->message_count) {
    const auto index = message_index < active_vector->messages.size()
                           ? message_index
                           : active_vector->messages.size() - 1U;
    resolved = active_vector->messages[index];
    message->window = reinterpret_cast<void*>(
        0x10000000U + message_index * 0x10U);
    message->message = resolved;
    message->w_param = static_cast<std::uintptr_t>(0x20000000U +
                                                   message_index);
    message->l_param = static_cast<std::intptr_t>(0x30000000U +
                                                  message_index);
    message->time = 0x40000000U + message_index;
    message->x = static_cast<std::int32_t>(message_index + 1U);
    message->y = static_cast<std::int32_t>(message_index + 2U);
    ++message_index;
    events += 'p' + hex8(resolved) + '/';
    return 1;
  }

  if (message != nullptr) *message = {};
  events += "p00000000/";
  if (active_vector != nullptr && active_vector->inject_after_empty != 0U &&
      input_queue_state_snapshot().count == 0U) {
    const auto read = input_queue_state_snapshot().read_index & 0x0fU;
    set_differential_global_value(0x004bc01cU, 1U);
    set_differential_global_value(0x004ba3c0U + read * 2U,
                                  active_vector->inject_after_empty);
  }
  return 0;
}

inline std::int32_t __stdcall translate_message(
    const NativeWindowMessage* message) noexcept {
  events += 't' + hex8(message->message) + '/';
  return 1;
}

inline std::intptr_t __stdcall dispatch_message(
    const NativeWindowMessage* message) noexcept {
  events += 'd' + hex8(message->message) + '/';
  return 0;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  for (std::uint32_t index = 0; index < kInputQueueCapacity; ++index) {
    set_differential_global_value(
        0x004ba3c0U + index * 2U,
        static_cast<std::uint16_t>(vector.queue_seed + index * 0x0107U));
  }
  set_differential_global_value(0x004bc01cU, vector.queue_count);
  set_differential_global_value(0x004bc020U, vector.queue_write);
  set_differential_global_value(0x004bc024U, vector.queue_read);
  set_differential_global_value(0x004ba3b8U, vector.state);

  detail::active_vector = &vector;
  detail::message_index = 0;
  detail::events.clear();
  set_peek_window_message_entry(&detail::peek_message);
  set_translate_window_message_entry(&detail::translate_message);
  set_dispatch_window_message_entry(&detail::dispatch_message);

  std::uint32_t result = 0;
  std::uint32_t value = 0;
  std::uint32_t source = 0;
  if (vector.function == 0x0047ea6aU) {
    result = pump_and_check_input_47ea6a() ? 1U : 0U;
  } else if (vector.function == 0x0047ea7bU) {
    wait_for_input_47ea7b(value, source);
  } else if (vector.function == 0x0047eac4U) {
    pump_window_message_47eac4();
  } else if (vector.function == 0x0047eaf5U) {
    process_renderer_input_47eaf5(
        static_cast<std::int32_t>(vector.operation));
  } else {
    throw std::runtime_error("unsupported function: " + hex8(vector.function));
  }

  const auto queue = input_queue_state_snapshot();
  std::ostringstream text;
  text << "name=" << vector.name << " result=" << result
       << " value=" << hex8(value) << " source=" << hex8(source)
       << " count=" << hex8(queue.count)
       << " write=" << hex8(queue.write_index)
       << " read=" << hex8(queue.read_index)
       << " state=" << hex8(renderer_input_state_47eaf5())
       << " queue=";
  for (const auto word : queue.values) {
    text << std::hex << std::setfill('0') << std::setw(4) << word;
  }
  text << " events=" << detail::events;
  return text.str();
}

}  // namespace input_pump_test_support
