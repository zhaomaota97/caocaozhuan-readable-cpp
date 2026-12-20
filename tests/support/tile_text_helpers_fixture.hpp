#pragma once

#include <caocao/native/tile_text_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace tile_text_helpers_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::array<std::uint32_t, 6> arguments;
  std::vector<std::uint8_t> text;
  std::uint8_t stop_char;
  std::uint32_t result;
  std::uint32_t begin_result;
  std::uint32_t end_result;
};

struct Context {
  const Vector* vector = nullptr;
  const void* expected_receiver = nullptr;
  const std::uint8_t* expected_text = nullptr;
  bool normalize_pointers = false;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string hex8(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << static_cast<unsigned>(value);
  return stream.str();
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> bytes;
  for (std::size_t index = 0; index + 1 < text.size(); index += 2) {
    bytes.push_back(static_cast<std::uint8_t>(
        parse_hex(text.substr(index, 2))));
  }
  return bytes;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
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
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        {parse_hex(fields[3]), parse_hex(fields[4]),
         parse_hex(fields[5]), parse_hex(fields[6]),
         parse_hex(fields[7]), parse_hex(fields[8])},
        parse_bytes(fields[9]),
        static_cast<std::uint8_t>(parse_hex(fields[10])),
        parse_hex(fields[11]), parse_hex(fields[12]),
        parse_hex(fields[13])});
  }
  return vectors;
}

inline std::uint32_t __cdecl configure(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  context().events += "configure:first=" + hex32(first) +
      ":second=" + hex32(second) + ":third=" + hex32(third) + ";";
  return 0;
}

inline std::uint32_t __cdecl draw(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  context().events += "draw:first=" + hex32(first) +
      ":second=" + hex32(second) + ":third=" + hex32(third) +
      ":fourth=" + hex32(fourth) + ":fifth=" + hex32(fifth) + ";";
  return context().vector->result;
}

inline std::uint32_t __fastcall walk(
    void* receiver, void*, std::uint32_t byte,
    std::uint32_t trailing) noexcept {
  context().events += "walk:object=" + hex32(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver))) +
      ":first=" + hex8(static_cast<std::uint8_t>(byte)) +
      ":second=" + hex32(trailing) + ";";
  return static_cast<std::uint8_t>(byte) == context().vector->stop_char
             ? context().vector->result
             : 0U;
}

inline std::uint32_t __cdecl begin() noexcept {
  context().events += "begin;";
  return context().vector->begin_result;
}

inline std::uint32_t __cdecl append(
    void* receiver, const std::uint8_t* text) noexcept {
  auto& current = context();
  if (current.normalize_pointers) {
    current.events += "append:object=" + hex32(
        receiver == current.expected_receiver ? 1U : 0U) +
        ":text=" + hex32(text == current.expected_text ? 1U : 0U) + ";";
  } else {
    current.events += "append:object=" + hex32(
        reinterpret_cast<std::uintptr_t>(receiver)) +
        ":text=" + hex32(current.vector->arguments[0]) + ";";
  }
  return context().vector->result;
}

inline std::uint32_t __cdecl end() noexcept {
  context().events += "end;";
  if (context().vector->operation == 0x0040FA1AU ||
      context().vector->operation == 0x0040FA39U) {
    context().events += "order=010203;";
  }
  return context().vector->end_result;
}

inline void install_dependencies() {
  caocao::native::tile_text_helper_dependencies() = {
      &configure, &draw, &walk, &begin, &append, &end,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.normalize_pointers = vector.operation == 0x0040FA39U;
  install_dependencies();
  auto* receiver = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.receiver));
  std::vector<std::uint8_t> text = vector.text;
  text.push_back(0U);
  current.expected_receiver = receiver;
  current.expected_text = text.data();
  std::uint32_t result = 0;
  using namespace caocao::native;
  switch (vector.operation) {
    case 0x0040F501U:
      result = configure_and_draw_tile_40f501(
          vector.arguments[0], vector.arguments[1],
          vector.arguments[2], vector.arguments[3],
          vector.arguments[4], vector.arguments[5]);
      break;
    case 0x0040F9CFU:
      result = append_text_bytes_40f9cf(receiver, text.data());
      break;
    case 0x0040FA1AU:
      result = process_text_bytes_40fa1a(receiver, text.data());
      break;
    case 0x0040FA39U: {
      std::array<std::uint8_t, 0x4A> object{};
      std::memcpy(object.data() + 0x04, &vector.arguments[1],
                  sizeof(std::uint32_t));
      std::memcpy(object.data() + 0x0C, &vector.arguments[2],
                  sizeof(std::uint32_t));
      std::memcpy(object.data() + 0x10, &vector.arguments[3],
                  sizeof(std::uint32_t));
      current.expected_receiver = object.data();
      center_and_process_text_40fa39(
          object.data(), vector.arguments[0], text.data());
      std::uint32_t cursor_x = 0;
      std::memcpy(&cursor_x, object.data() + 0x04,
                  sizeof(cursor_x));
      current.events += "cursor=" + hex32(cursor_x);
      break;
    }
    default:
      reset_tile_text_helper_dependencies();
      return {};
  }
  reset_tile_text_helper_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + current.events;
}

}  // namespace tile_text_helpers_test_support
