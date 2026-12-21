#pragma once

#include <caocao/native/action_image_refresh.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_movement_image_test_support {

struct Vector {
  std::string name;
  std::uint8_t unit_class{};
  std::uint8_t initial_bits{};
  std::uint8_t icon{};
};

struct Context {
  const Vector* vector{};
  std::string trace;
  void* object{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex(std::uint32_t value, int width) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(width) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::istringstream row(line);
    std::string field;
    while (std::getline(row, field, '\x09')) fields.push_back(field);
    if (fields.size() != 4U) return {};
    vectors.push_back(Vector{
        fields[0],
        static_cast<std::uint8_t>(parse_u32(fields[1])),
        static_cast<std::uint8_t>(parse_u32(fields[2])),
        static_cast<std::uint8_t>(parse_u32(fields[3])),
    });
  }
  return vectors;
}

inline std::uint32_t __fastcall state(
    const void* object, void*, std::uint32_t mask) noexcept {
  const auto value = static_cast<std::uint32_t>(
      (static_cast<const std::uint8_t*>(object)[0x0d] & mask) == mask);
  context().trace += "state=" + hex(mask, 2) + ':' + hex(value, 8) + ';';
  return value;
}

inline std::uint32_t __fastcall container_at(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  const auto receiver = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object));
  context().trace += "container=" + hex(receiver, 8) + ':' +
      hex(offset, 8) + ':' + hex(first_index, 8) + ':' + hex(count, 8) + ';';
  return receiver == 0x004ae4c8U ? 0x22000000U : 0x21000000U + offset;
}

inline std::uint32_t __fastcall probe(void* object) noexcept {
  const auto receiver = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object));
  context().trace += "probe=" + hex(receiver, 8) + ';';
  return receiver == 0x004ae4c8U ? 0x22000000U : 0x23000000U;
}

inline void __cdecl reverse_rows(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept {
  context().trace += "reverse=" + hex(width, 8) + ':' +
      hex(static_cast<std::uint32_t>(rows), 8) + ':' +
      hex(static_cast<std::uint32_t>(source), 8) + ':' +
      hex(static_cast<std::uint32_t>(destination), 8) + ';';
}

inline void __cdecl copy(
    void* destination, const void* source, std::uint32_t size) noexcept {
  const auto destination_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(destination));
  const auto source_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(source));
  context().trace += "copy=" + hex(destination_address, 8) + ':' +
      hex(source_address, 8) + ':' + hex(size, 8) + ';';
}

inline void __fastcall clear_bits(
    void* object, void*, std::uint32_t bits) noexcept {
  context().trace += "clear=" + hex(bits, 8) + ';';
  auto& value = static_cast<std::uint8_t*>(object)[0x0d];
  value = static_cast<std::uint8_t>(value & ~static_cast<std::uint8_t>(bits));
}

inline void __fastcall set_bits(
    void* object, void*, std::uint32_t bits) noexcept {
  context().trace += "set=" + hex(bits, 8) + ';';
  auto& value = static_cast<std::uint8_t*>(object)[0x0d];
  value = static_cast<std::uint8_t>(value | static_cast<std::uint8_t>(bits));
}

inline std::uint8_t __fastcall record_icon(
    const void*, void*, std::uint32_t unit_class) noexcept {
  context().trace += "icon=" + hex(unit_class, 2) + ':' +
      hex(context().vector->icon, 2) + ';';
  return context().vector->icon;
}

inline void __fastcall reset_resource(void*, void*) noexcept {
  context().trace += "reset;";
}

inline bool __fastcall open_resource(
    void*, void*, const char*) noexcept {
  context().trace += "open=UNIT_MOV.E5;";
  return true;
}

inline std::uint32_t __fastcall decode_resource(
    void*, void*, std::int32_t index, void* output) noexcept {
  context().trace += "decode=" + hex(static_cast<std::uint32_t>(index), 8) +
      ':' + hex(static_cast<std::uint32_t>(
                    reinterpret_cast<std::uintptr_t>(output)), 8) + ';';
  return 0x6300U;
}

inline std::uint32_t __fastcall close_resource(void*, void*) noexcept {
  context().trace += "close;";
  return 1;
}

inline std::uint32_t __fastcall destroy_resource(void*, void*) noexcept {
  context().trace += "destroy;";
  return 1;
}

inline std::string run(const Vector& vector) {
  context() = Context{&vector, {}, nullptr};
  std::array<std::uint8_t, 16> object{};
  object[4] = vector.unit_class;
  object[0x0d] = vector.initial_bits;
  context().object = object.data();
  auto& deps = caocao::native::action_image_refresh_dependencies();
  deps.state = &state;
  deps.container_at = &container_at;
  deps.probe = &probe;
  deps.reverse_rows = &reverse_rows;
  deps.copy = &copy;
  deps.clear_bits = &clear_bits;
  deps.set_bits = &set_bits;
  deps.record_icon = &record_icon;
  deps.reset_resource = &reset_resource;
  deps.open_resource = &open_resource;
  deps.decode_resource = &decode_resource;
  deps.close_resource = &close_resource;
  deps.destroy_resource = &destroy_resource;
  deps.movement_resource = "UNIT_MOV.E5";
  caocao::native::prepare_action_movement_image_43fe2c(
      object.data(), nullptr);
  std::string row = "name=" + vector.name;
  row.append(" trace=");
  row.append(context().trace);
  row.append("fieldD=");
  row.append(hex(object[0x0d], 2));
  return row;
}

}  // namespace action_movement_image_test_support
