#pragma once

#include <caocao/native/native_message_dialog.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdarg>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace native_message_dialog_test_support {

struct Argument {
  bool is_string = false;
  std::uint32_t word = 0;
  std::string text;
};

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t window = 0;
  int message_box_result = 0;
  std::string format;
  std::vector<Argument> arguments;
};

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::string> split_tabs(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto tab = line.find('\t', start);
    fields.push_back(line.substr(start, tab == std::string::npos
                                            ? std::string::npos
                                            : tab - start));
    if (tab == std::string::npos) return fields;
    start = tab + 1;
  }
}

inline Argument parse_argument(const std::string& field) {
  if (field.empty()) return {};
  if (field.size() < 3 || field[1] != ':') {
    throw std::runtime_error("malformed native message argument");
  }
  if (field[0] == 'n') return {false, parse_word(field.substr(2)), {}};
  if (field[0] == 's') return {true, 0, field.substr(2)};
  throw std::runtime_error("unknown native message argument type");
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open native message vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split_tabs(line);
    if (fields.size() != 10U) {
      throw std::runtime_error("malformed native message vector");
    }
    const auto count = parse_word(fields[5]);
    if (count > 4U) throw std::runtime_error("too many native message args");
    Vector vector;
    vector.name = fields[0];
    vector.operation = parse_word(fields[1]);
    vector.window = parse_word(fields[2]);
    vector.message_box_result = static_cast<int>(parse_word(fields[3]));
    vector.format = fields[4];
    for (std::uint32_t index = 0; index < count; ++index) {
      vector.arguments.push_back(parse_argument(fields[6U + index]));
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const char* text) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (const auto* cursor = reinterpret_cast<const unsigned char*>(text);
       *cursor != 0U; ++cursor) {
    output << std::setw(2) << static_cast<unsigned>(*cursor);
  }
  return output.str();
}

namespace detail {

const Vector* active = nullptr;
std::string events;

inline int __cdecl format_message(char* destination, const char* format,
                                  va_list arguments) noexcept {
  const auto result = ::wvsprintfA(destination, format, arguments);
  events += "format=" + hex32(static_cast<std::uint32_t>(result)) + ':' +
            hex_bytes(destination) + ';';
  return result;
}

inline int __stdcall message_box(void* window, const char* text,
                                 const char* caption,
                                 std::uint32_t type) noexcept {
  events += "box=" + hex32(static_cast<std::uint32_t>(
                    reinterpret_cast<std::uintptr_t>(window))) + ':' +
            hex_bytes(text) + ':' + hex_bytes(caption) + ':' +
            hex32(type) + ';';
  return active->message_box_result;
}

}  // namespace detail

inline std::uintptr_t argument_value(const Argument& argument) {
  return argument.is_string
             ? reinterpret_cast<std::uintptr_t>(argument.text.c_str())
             : static_cast<std::uintptr_t>(argument.word);
}

inline std::uint32_t invoke(const Vector& vector) {
  using namespace caocao::native;
  const auto& args = vector.arguments;
  const auto a0 = args.size() > 0 ? argument_value(args[0]) : 0U;
  const auto a1 = args.size() > 1 ? argument_value(args[1]) : 0U;
  const auto a2 = args.size() > 2 ? argument_value(args[2]) : 0U;
  const auto a3 = args.size() > 3 ? argument_value(args[3]) : 0U;
  const auto* format = vector.format.c_str();
  if (vector.operation == 0x00474BD7U) {
    switch (args.size()) {
      case 0: show_native_error_message_474bd7(format); break;
      case 1: show_native_error_message_474bd7(format, a0); break;
      case 2: show_native_error_message_474bd7(format, a0, a1); break;
      case 3: show_native_error_message_474bd7(format, a0, a1, a2); break;
      case 4: show_native_error_message_474bd7(format, a0, a1, a2, a3); break;
      default: throw std::runtime_error("unsupported argument count");
    }
    return 0U;
  }
  if (vector.operation != 0x00474C11U) {
    throw std::runtime_error("unknown native message operation");
  }
  bool result = false;
  switch (args.size()) {
    case 0: result = confirm_native_message_474c11(format); break;
    case 1: result = confirm_native_message_474c11(format, a0); break;
    case 2: result = confirm_native_message_474c11(format, a0, a1); break;
    case 3: result = confirm_native_message_474c11(format, a0, a1, a2); break;
    case 4: result = confirm_native_message_474c11(format, a0, a1, a2, a3); break;
    default: throw std::runtime_error("unsupported argument count");
  }
  return result ? 1U : 0U;
}

inline std::string run(const Vector& vector) {
  detail::active = &vector;
  detail::events.clear();
  caocao::native::set_game_window_handle_4b6a68(vector.window);
  auto& hooks = caocao::native::native_message_dialog_dependencies();
  hooks.format_message = &detail::format_message;
  hooks.message_box = &detail::message_box;
  const auto result = invoke(vector);
  caocao::native::reset_native_message_dialog_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + detail::events;
}

}  // namespace native_message_dialog_test_support
