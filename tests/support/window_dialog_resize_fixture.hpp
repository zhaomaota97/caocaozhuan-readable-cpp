#pragma once

#include <caocao/native/window_dialog_resize.hpp>

#include <array>
#include <bit>
#include <cstdarg>
#include <cstdint>
#include <cstring>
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

namespace window_dialog_resize_test_support {

using namespace caocao::native;

struct Argument {
  bool is_string = false;
  std::uint32_t word = 0;
  std::string text;
};

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t window = 0;
  std::int32_t set_text_result = 0;
  std::string format;
  std::vector<Argument> arguments;
  std::uint32_t receiver = 0;
  std::uint32_t parent = 0;
  std::uint32_t created_first = 0;
  std::uint32_t dialog_first = 0;
  std::uint32_t dialog_second = 0;
  std::uint32_t dialog_show = 0;
  std::uint32_t main_window = 0;
  NativeLayoutRectangle dialog_rectangle{};
  NativeLayoutRectangle client_rectangle{};
  NativeLayoutRectangle control_rectangle{};
  NativeLayoutRectangle text_rectangle{};
  NativeLayoutRectangle parent_rectangle{};
  std::uint32_t base_units = 0;
  std::uint32_t item2_first = 0;
  std::uint32_t item2_second = 0;
  std::uint32_t item59d_first = 0;
  std::uint32_t item59d_second = 0;
  std::uint32_t item59d_third = 0;
  std::int32_t set_position_result = 0;
  std::int32_t client_result = 0;
  std::uint32_t field473140_result = 0;
  std::uint32_t field472840_result = 0;
  std::int32_t show_result = 0;
};

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_signed(const std::string& text) {
  return std::bit_cast<std::int32_t>(parse_word(text));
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
    throw std::runtime_error("malformed dialog argument");
  }
  if (field[0] == 'n') return {false, parse_word(field.substr(2)), {}};
  if (field[0] == 's') return {true, 0, field.substr(2)};
  throw std::runtime_error("unknown dialog argument type");
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open dialog resize vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("dialog resize vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split_tabs(line);
    if (fields.size() != 48U) {
      throw std::runtime_error("dialog resize vector has " +
                               std::to_string(fields.size()) +
                               " columns, expected 48");
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = parse_word(fields[1]);
    vector.window = parse_word(fields[2]);
    vector.set_text_result = parse_signed(fields[3]);
    vector.format = fields[4];
    const auto count = parse_word(fields[5]);
    if (count > 4U) throw std::runtime_error("too many dialog arguments");
    for (std::uint32_t index = 0; index < count; ++index) {
      vector.arguments.push_back(parse_argument(fields[6U + index]));
    }
    vector.receiver = parse_word(fields[10]);
    vector.parent = parse_word(fields[11]);
    vector.created_first = parse_word(fields[12]);
    vector.dialog_first = parse_word(fields[13]);
    vector.dialog_second = parse_word(fields[14]);
    vector.dialog_show = parse_word(fields[15]);
    vector.main_window = parse_word(fields[16]);
    vector.dialog_rectangle = {
        parse_signed(fields[17]), parse_signed(fields[18]),
        parse_signed(fields[19]), parse_signed(fields[20])};
    vector.client_rectangle = {
        parse_signed(fields[21]), parse_signed(fields[22]),
        parse_signed(fields[23]), parse_signed(fields[24])};
    vector.control_rectangle = {
        parse_signed(fields[25]), parse_signed(fields[26]),
        parse_signed(fields[27]), parse_signed(fields[28])};
    vector.text_rectangle = {
        parse_signed(fields[29]), parse_signed(fields[30]),
        parse_signed(fields[31]), parse_signed(fields[32])};
    vector.parent_rectangle = {
        parse_signed(fields[33]), parse_signed(fields[34]),
        parse_signed(fields[35]), parse_signed(fields[36])};
    vector.base_units = parse_word(fields[37]);
    vector.item2_first = parse_word(fields[38]);
    vector.item2_second = parse_word(fields[39]);
    vector.item59d_first = parse_word(fields[40]);
    vector.item59d_second = parse_word(fields[41]);
    vector.item59d_third = parse_word(fields[42]);
    vector.set_position_result = parse_signed(fields[43]);
    vector.client_result = parse_signed(fields[44]);
    vector.field473140_result = parse_word(fields[45]);
    vector.field472840_result = parse_word(fields[46]);
    vector.show_result = parse_signed(fields[47]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("dialog resize vectors empty");
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string hex_signed(std::int32_t value) {
  return hex32(std::bit_cast<std::uint32_t>(value));
}

inline std::string hex_bytes(const char* text) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  if (text == nullptr) return "null";
  for (std::size_t index = 0; index < 1024U && text[index] != '\0'; ++index) {
    output << std::setw(2)
           << static_cast<unsigned>(static_cast<unsigned char>(text[index]));
  }
  return output.str();
}

namespace detail {

inline const Vector* active = nullptr;
inline std::string events;
inline int field41_calls = 0;
inline int item2_calls = 0;
inline int item59d_calls = 0;
inline int rectangle_calls = 0;
inline int client_in_parent_calls = 0;

inline void write32(std::uint8_t* destination, std::uint32_t value) {
  std::memcpy(destination, &value, sizeof(value));
}

inline std::uint32_t pointer_word(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::intptr_t __fastcall create_dialog(
    void* object, void*, std::uint32_t resource, void* parent) noexcept {
  events += "create=0c:" + hex32(resource) + ':' + hex32(
      pointer_word(parent)) + ';';
  write32(static_cast<std::uint8_t*>(object) + 4, active->created_first);
  return 0;
}

inline std::uint32_t __fastcall field41(const void*, void*) noexcept {
  const std::uint32_t values[] = {
      active->dialog_first, active->dialog_second, active->dialog_show};
  const auto result = field41_calls < 3 ? values[field41_calls]
                                        : active->dialog_show;
  events += "field41=" + hex32(result) + ';';
  ++field41_calls;
  return result;
}

inline std::uint32_t __fastcall field473140(const void*, void*) noexcept {
  events += "field473140=" + hex32(active->field473140_result) + ';';
  return active->field473140_result;
}

inline std::uint32_t __fastcall field472840(const void*, void*) noexcept {
  events += "field472840=" + hex32(active->field472840_result) + ';';
  return active->field472840_result;
}

inline std::uint32_t __stdcall base_units() noexcept {
  events += "base_units=" + hex32(active->base_units) + ';';
  return active->base_units;
}

inline void* __stdcall dialog_item(void*, std::int32_t identifier) noexcept {
  std::uint32_t result = 0;
  int call = 0;
  if (identifier == 2) {
    call = item2_calls++;
    result = call == 0 ? active->item2_first : active->item2_second;
  } else if (identifier == 0x59d) {
    call = item59d_calls++;
    const std::uint32_t values[] = {active->item59d_first,
                                    active->item59d_second,
                                    active->item59d_third};
    result = call < 3 ? values[call] : active->item59d_third;
  }
  events += "get_item=" + hex32(identifier) + ':' + hex32(result) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

inline std::int32_t __stdcall set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  events += "set_window_pos=" + hex32(pointer_word(window)) + ':' +
      hex32(pointer_word(insert_after)) + ':' + hex_signed(x) + ':' +
      hex_signed(y) + ':' + hex_signed(width) + ':' + hex_signed(height) +
      ':' + hex32(flags) + ':' + hex_signed(active->set_position_result) + ';';
  return active->set_position_result;
}

inline std::int32_t __stdcall get_window_rectangle(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  const auto& source = rectangle_calls++ == 0 ? active->dialog_rectangle
                                              : active->parent_rectangle;
  *rectangle = source;
  events += "get_window_rect=" + hex32(pointer_word(window)) + ':' +
      hex_signed(source.left) + ':' + hex_signed(source.top) + ':' +
      hex_signed(source.right) + ':' + hex_signed(source.bottom) + ';';
  return 1;
}

inline std::int32_t __stdcall get_client_rectangle(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  *rectangle = active->client_rectangle;
  events += "get_client_rect=" + hex32(pointer_word(window)) + ':' +
      hex_signed(rectangle->left) + ':' + hex_signed(rectangle->top) + ':' +
      hex_signed(rectangle->right) + ':' + hex_signed(rectangle->bottom) + ';';
  return active->client_result;
}

inline std::int32_t __cdecl get_client_rectangle_in_parent(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  const auto& source = client_in_parent_calls++ == 0
                           ? active->control_rectangle
                           : active->text_rectangle;
  *rectangle = source;
  events += "get_client_in_parent=" + hex32(pointer_word(window)) + ':' +
      hex_signed(source.left) + ':' + hex_signed(source.top) + ':' +
      hex_signed(source.right) + ':' + hex_signed(source.bottom) + ';';
  return active->client_result;
}

inline void __cdecl center_window(void* window, void* anchor) noexcept {
  events += "center=" + hex32(pointer_word(window)) + ':' +
            hex32(pointer_word(anchor)) + ';';
}

inline int __cdecl format_v(char* destination, const char* format,
                            va_list arguments) noexcept {
  const auto result = ::wvsprintfA(destination, format, arguments);
  events += "format=" + hex32(static_cast<std::uint32_t>(result)) + ':' +
            hex_bytes(destination) + ';';
  return result;
}

inline int __stdcall set_window_text(void* window, const char* text) noexcept {
  events += "set_text=" + hex32(pointer_word(window)) + ':' +
            hex_bytes(text) + ':' + hex_signed(active->set_text_result) + ';';
  return active->set_text_result;
}

inline void __cdecl format_window_text(void* window, const char* text, ...) noexcept {
  constexpr char kFixedHelpText[] =
      "\xC4\xBF\xC7\xB0\xCE\xAA\xD6\xB9\xB7\xA2\xCF\xD6\xB5\xC4"
      "\xB1\xA6\xCE\xEF\x20\x25\x32\x64\x20\x2F\x20\x25\x32\x64";
  const auto* const printable =
      reinterpret_cast<std::uintptr_t>(text) == 0x00486ec8U
          ? kFixedHelpText
          : text;
  va_list arguments;
  va_start(arguments, text);
  const auto first = va_arg(arguments, std::uint32_t);
  const auto second = va_arg(arguments, std::uint32_t);
  va_end(arguments);
  events += "format_window_text=" + hex32(pointer_word(window)) + ':' +
            hex32(pointer_word(text)) + ':' + hex32(first) + ':' +
            hex32(second) + ':' + hex_bytes(printable) + ';';
}

inline std::int32_t __stdcall show_window(void* window,
                                          std::int32_t command) noexcept {
  events += "show=" + hex32(pointer_word(window)) + ':' +
            hex_signed(command) + ':' + hex_signed(active->show_result) + ';';
  return active->show_result;
}

inline void* __stdcall main_game_window() noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active->main_window));
}

}  // namespace detail

inline std::uintptr_t argument_value(const Argument& argument) {
  return argument.is_string
             ? reinterpret_cast<std::uintptr_t>(argument.text.c_str())
             : static_cast<std::uintptr_t>(argument.word);
}

inline void install_dependencies() {
  auto& hooks = window_dialog_resize_dependencies();
  hooks.create_dialog = &detail::create_dialog;
  hooks.field_resize_help_dialog_slot_1 = &detail::field41;
  hooks.field_resize_help_dialog_slot_2 = &detail::field473140;
  hooks.field_resize_help_dialog_slot_3 = &detail::field472840;
  hooks.get_dialog_base_units = &detail::base_units;
  hooks.get_dialog_item = &detail::dialog_item;
  hooks.set_window_position = &detail::set_window_position;
  hooks.get_window_rectangle = &detail::get_window_rectangle;
  hooks.get_client_rectangle = &detail::get_client_rectangle;
  hooks.get_client_rectangle_in_parent =
      &detail::get_client_rectangle_in_parent;
  hooks.center_window = &detail::center_window;
  hooks.format_window_text = &detail::format_window_text;
  hooks.vformat = &detail::format_v;
  hooks.set_window_text = &detail::set_window_text;
  hooks.show_window = &detail::show_window;
  hooks.main_game_window = &detail::main_game_window;
}

inline void invoke_text(const Vector& vector) {
  const auto& args = vector.arguments;
  const auto a0 = args.size() > 0 ? argument_value(args[0]) : 0U;
  const auto a1 = args.size() > 1 ? argument_value(args[1]) : 0U;
  const auto a2 = args.size() > 2 ? argument_value(args[2]) : 0U;
  const auto a3 = args.size() > 3 ? argument_value(args[3]) : 0U;
  auto* const window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.window));
  switch (args.size()) {
    case 0: format_window_text(window, vector.format.c_str()); break;
    case 1:
      format_window_text(window, vector.format.c_str(), a0);
      break;
    case 2:
      format_window_text(window, vector.format.c_str(), a0, a1);
      break;
    case 3:
      format_window_text(window, vector.format.c_str(), a0, a1, a2);
      break;
    case 4:
      format_window_text(window, vector.format.c_str(), a0, a1, a2, a3);
      break;
    default: throw std::runtime_error("unsupported dialog argument count");
  }
}

inline std::string run(const Vector& vector) {
  detail::active = &vector;
  detail::events.clear();
  detail::field41_calls = 0;
  detail::item2_calls = 0;
  detail::item59d_calls = 0;
  detail::rectangle_calls = 0;
  detail::client_in_parent_calls = 0;
  install_dependencies();

  std::array<std::uint8_t, 0x80> receiver{};
  if (vector.operation == 0x00461DDCU) {
    invoke_text(vector);
  } else if (vector.operation == 0x00470E93U) {
    detail::write32(receiver.data() + 4, vector.parent);
    resize_help_dialog(receiver.data(), nullptr);
  } else {
    throw std::runtime_error("unknown dialog resize operation");
  }

  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (const auto byte : receiver) output << std::setw(2) << unsigned(byte);
  const auto memory = output.str();
  reset_window_dialog_resize_dependencies();
  detail::active = nullptr;
  return "name=" + vector.name + " memory=" + memory +
         " events=" + detail::events;
}

}  // namespace window_dialog_resize_test_support
