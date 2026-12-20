#pragma once

#include <caocao/native/action_window_constructors.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_window_constructors_test_support {

constexpr std::size_t kObjectSize = 0xB00U;
constexpr std::uint32_t kWindow = 0x004c1000U;
using Buffer = std::array<std::uint8_t, kObjectSize>;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::string seed;
  std::uint32_t result;
  std::uint32_t action_record;
};

struct Context {
  Buffer* object = nullptr;
  std::string trace;
  std::uint32_t result = 0;
  caocao::native::SendMessageEntry previous_send = nullptr;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 5> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({fields[0], parse_hex(fields[1]), fields[2],
                       parse_hex(fields[3]), parse_hex(fields[4])});
  }
  return vectors;
}

inline void store_u32(Buffer& object, std::size_t offset,
                      std::uint32_t value) {
  object[offset + 0] = static_cast<std::uint8_t>(value);
  object[offset + 1] = static_cast<std::uint8_t>(value >> 8U);
  object[offset + 2] = static_cast<std::uint8_t>(value >> 16U);
  object[offset + 3] = static_cast<std::uint8_t>(value >> 24U);
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto& current = context();
  current.trace += "send=window:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) +
      ",message:" + hex32(message) + ",wparam:" + hex32(
          static_cast<std::uint32_t>(wparam));
  if (message == 0x1007U) {
    const auto* request = reinterpret_cast<const std::uint32_t*>(lparam);
    current.trace += ",request:";
    for (std::size_t index = 0; index < 9; ++index) {
      current.trace += hex32(request[index]);
    }
    current.trace += ",record:" + hex32(request[8]);
  } else {
    current.trace += ",lparam:" + hex32(static_cast<std::uint32_t>(lparam));
  }
  current.trace += ",result:" + hex32(current.result) + ";";
  return static_cast<std::intptr_t>(
      static_cast<std::int32_t>(current.result));
}

inline std::string encode(const Buffer& object) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : object) {
    stream << std::setw(2) << static_cast<unsigned>(byte);
  }
  return stream.str();
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  Buffer object{};
  current.object = &object;
  current.trace.clear();
  current.result = vector.result;
  if (vector.seed == "pattern") {
    for (std::size_t index = 0; index < object.size(); ++index) {
      object[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
  } else {
    object.fill(static_cast<std::uint8_t>(parse_hex(vector.seed)));
  }
  store_u32(object, 0x10U, kWindow);
  caocao::native::set_native_object_count_4b68c8(0);
  current.previous_send = caocao::native::get_send_message_entry();
  caocao::native::set_send_message_entry(&send_message);

  std::string result = "void";
  if (vector.operation == 0x00473080U) {
    caocao::native::dispatch_window_action_473080(
        object.data(), nullptr, vector.action_record);
  } else if (vector.operation == 0x00475620U) {
    const auto returned = caocao::native::construct_text_layout_pair_475620(
        object.data(), nullptr);
    result = returned == object.data() ? "object" : "other";
  } else if (vector.operation == 0x00475700U) {
    const auto returned =
        caocao::native::construct_nested_window_module_table_475700(
            object.data(), nullptr);
    result = returned == object.data() ? "object" : "other";
  } else if (vector.operation == 0x004757b0U) {
    const auto returned = caocao::native::construct_window_module_table_4757b0(
        object.data(), nullptr);
    result = returned == object.data() ? "object" : "other";
  } else if (vector.operation == 0x00475850U) {
    const auto returned = caocao::native::initialize_window_module_475850(
        object.data(), nullptr);
    result = returned == object.data() ? "object" : "other";
  } else {
    caocao::native::set_send_message_entry(current.previous_send);
    current.object = nullptr;
    return {};
  }

  const auto count = caocao::native::global_object_count_4b68c8();
  caocao::native::set_send_message_entry(current.previous_send);
  const auto row = "name=" + vector.name + " count=" + hex32(count) +
                   " result=" + result + " object=" + encode(object) +
                   " events=" + current.trace;
  current.object = nullptr;
  return row;
}

}  // namespace action_window_constructors_test_support
