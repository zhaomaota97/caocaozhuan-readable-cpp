#pragma once

#include <caocao/native/dialog_format_render.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_format_render_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t kind;
  std::vector<std::uint8_t> format;
  std::uint32_t arguments[4];
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& value) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index + 1 < value.size(); index += 2) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(value.substr(index, 2), nullptr, 16)));
  }
  if (result.empty()) result.push_back(0);
  return result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string line;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::string name, operation, receiver, kind, format, a0, a1, a2, a3;
    if (!(row >> name >> operation >> receiver >> kind >> format >> a0 >>
          a1 >> a2 >> a3)) {
      continue;
    }
    result.push_back({
        name, parse_hex(operation), parse_hex(receiver), parse_hex(kind),
        parse_bytes(format),
        {parse_hex(a0), parse_hex(a1), parse_hex(a2), parse_hex(a3)}});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  while (*bytes != 0U) {
    stream << std::setw(2) << static_cast<std::uint32_t>(*bytes);
    ++bytes;
  }
  return stream.str();
}

inline std::uint32_t value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

struct Context {
  const Vector* vector = nullptr;
  void* receiver = nullptr;
  std::string events;
};

inline Context& context() {
  static Context storage;
  return storage;
}

inline void __fastcall render(
    void* receiver, void*, const std::uint8_t* text) noexcept {
  context().events += "render:object=" + hex32(
      receiver == static_cast<std::uint8_t*>(context().receiver) + 0x0cU
          ? context().vector->receiver : value(receiver));
  context().events += ":text=" + hex_bytes(text) + ";";
}

inline caocao::native::DialogFormatRenderDependencies test_dependencies() {
  return {&render};
}

inline void call_formatter(const Vector& vector, const char* format) {
  using namespace caocao::native;
  switch (vector.kind) {
    case 0U:
    case 6U:
      format_dialog_fragment_46dcbb(context().receiver, format);
      break;
    case 1U:
      format_dialog_fragment_46dcbb(
          context().receiver, format,
          static_cast<std::int32_t>(vector.arguments[0]));
      break;
    case 2U:
    case 3U:
      format_dialog_fragment_46dcbb(
          context().receiver, format, vector.arguments[0]);
      break;
    case 4U:
      format_dialog_fragment_46dcbb(context().receiver, format, "sample");
      break;
    case 5U:
      format_dialog_fragment_46dcbb(
          context().receiver, format,
          static_cast<std::int32_t>(vector.arguments[0]),
          vector.arguments[1], "X");
      break;
    default:
      break;
  }
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  std::uint8_t receiver_storage[4]{};
  current.receiver = receiver_storage;

  using namespace caocao::native;
  reset_dialog_format_render_dependencies();
  dialog_format_render_dependencies() = test_dependencies();
  const auto* format = reinterpret_cast<const char*>(vector.format.data());
  call_formatter(vector, format);
  reset_dialog_format_render_dependencies();
  current.vector = nullptr;
  current.receiver = nullptr;
  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace dialog_format_render_test_support
