#include <caocao/native/action_text_render.hpp>

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Vector {
  std::string name;
  std::vector<char> text;
  std::uint32_t index = 0;
  std::uint32_t special_window = 0;
  std::uint32_t global_first = 0;
  std::uint32_t current_color = 0;
  std::uint32_t virtual_result = 0;
  std::uint32_t flags = 0;
  caocao::native::NativeTextRectangle rectangle{};
};

std::string events;
std::uint32_t global_first = 0;
std::uint32_t current_color = 0;
std::uint32_t virtual_result = 0;

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

std::string hex_bytes(const char* text) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  while (*text != '\0') {
    stream << std::setw(2)
           << static_cast<unsigned>(static_cast<unsigned char>(*text));
    ++text;
  }
  return stream.str();
}

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

std::vector<char> text_bytes(const std::string& text) {
  if ((text.size() & 1U) != 0U) throw std::runtime_error("bad text hex");
  std::vector<char> result;
  for (std::size_t index = 0; index < text.size(); index += 2) {
    result.push_back(static_cast<char>(number(text.substr(index, 2))));
  }
  result.push_back('\0');
  return result;
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open action-text vectors");
  std::string line;
  std::getline(stream, line);
  if (line !=
      "case\ttext_hex\tindex\tspecial_window\tglobal_first\t"
      "current_color\tvirtual_result\tflags\tleft\ttop\tright\tbottom") {
    throw std::runtime_error("bad action-text header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 12U) throw std::runtime_error("bad action-text row");
    Vector vector;
    vector.name = fields[0];
    vector.text = text_bytes(fields[1]);
    vector.index = number(fields[2]);
    vector.special_window = number(fields[3]);
    vector.global_first = number(fields[4]);
    vector.current_color = number(fields[5]);
    vector.virtual_result = number(fields[6]);
    vector.flags = number(fields[7]);
    vector.rectangle.left = static_cast<std::int32_t>(number(fields[8]));
    vector.rectangle.top = static_cast<std::int32_t>(number(fields[9]));
    vector.rectangle.right = static_cast<std::int32_t>(number(fields[10]));
    vector.rectangle.bottom = static_cast<std::int32_t>(number(fields[11]));
    vectors.push_back(vector);
  }
  return vectors;
}

std::uint32_t __fastcall global_mode_entry(
    const void* object, void*) noexcept {
  if (object == nullptr) std::abort();
  return global_first == 1U ? 1U : 0U;
}

std::uint32_t __stdcall get_text_color(void* device_context) noexcept {
  events += "get:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(device_context))) + '/';
  return current_color;
}

std::uint32_t __fastcall virtual_query(
    void* object, void*, std::uint32_t argument) noexcept {
  if (object == nullptr) std::abort();
  events += "virtual:" + hex32(argument) + ':' +
      hex32(virtual_result) + '/';
  return virtual_result;
}

std::int32_t __stdcall set_bk_mode(
    void* device_context, std::int32_t mode) noexcept {
  events += "bk:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + '/';
  return 2;
}

std::uint32_t __stdcall set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  events += "sc:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(color) + '/';
  return 0;
}

std::int32_t __stdcall draw_text(
    void* device_context, const char* text, std::int32_t count,
    caocao::native::NativeTextRectangle* rectangle,
    std::uint32_t flags, void* parameters) noexcept {
  events += "draw:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex_bytes(text) + ':' + hex32(static_cast<std::uint32_t>(count)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->left)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->top)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->right)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->bottom)) + ':' +
      hex32(flags) + ':' + (parameters != nullptr ? "1" : "0") + '/';
  return 1;
}

std::string run(const Vector& vector) {
  events.clear();
  global_first = vector.global_first;
  current_color = vector.current_color;
  virtual_result = vector.virtual_result;

  alignas(4) unsigned char owner[0x40]{};
  std::memcpy(owner + 0x3cU, &vector.special_window,
              sizeof(vector.special_window));
  alignas(4) unsigned char row[0x2c]{};
  const auto device_context = static_cast<std::uintptr_t>(0x12345678U);
  std::memcpy(row + 0x08U, &vector.index, sizeof(vector.index));
  std::memcpy(row + 0x18U, &device_context, sizeof(device_context));
  auto rectangle = vector.rectangle;
  caocao::native::draw_action_text_464d62(
      owner, nullptr, row, const_cast<char*>(vector.text.data()), &rectangle,
      vector.flags);
  return "name=" + vector.name + " events=" + events + " rect=" +
      hex32(static_cast<std::uint32_t>(rectangle.left)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle.top)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle.right)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle.bottom));
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  auto& text_hooks = caocao::native::action_text_render_dependencies();
  text_hooks.global_mode_is_one = &global_mode_entry;
  text_hooks.get_text_color = &get_text_color;
  text_hooks.virtual_query = &virtual_query;
  text_hooks.draw_text = &caocao::native::draw_native_text_47130c;

  const auto old_bk = caocao::native::get_set_bk_mode_entry();
  const auto old_get = caocao::native::get_get_text_color_entry();
  const auto old_set = caocao::native::get_set_text_color_entry();
  const auto old_draw = caocao::native::get_draw_text_ex_entry();
  caocao::native::set_set_bk_mode_entry(&set_bk_mode);
  caocao::native::set_get_text_color_entry(&get_text_color);
  caocao::native::set_set_text_color_entry(&set_text_color);
  caocao::native::set_draw_text_ex_entry(&draw_text);
  try {
    for (const auto& vector : load_vectors(argv[1])) {
      std::cout << run(vector) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  caocao::native::set_set_bk_mode_entry(old_bk);
  caocao::native::set_get_text_color_entry(old_get);
  caocao::native::set_set_text_color_entry(old_set);
  caocao::native::set_draw_text_ex_entry(old_draw);
  caocao::native::reset_action_text_render_dependencies();
  return 0;
}
