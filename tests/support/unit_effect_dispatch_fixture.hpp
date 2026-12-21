#pragma once

#include <caocao/native/unit_effect_dispatch.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace unit_effect_dispatch_test_support {

struct Vector {
  std::string name;
  std::uint32_t unit_index{};
  std::uint32_t mode{};
  std::uint32_t comparison{};
  std::uint32_t attribute{};
  std::uint16_t coordinates{};
  std::uint64_t origin{};
  std::uint32_t load_result{};
  std::uint8_t append_result{};
  std::uint32_t action{};
};

struct Context {
  const Vector* vector{};
  std::string trace;
  std::array<std::uint8_t, 0x24> record{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::uint64_t parse_u64(const std::string& value) {
  return static_cast<std::uint64_t>(std::stoull(value, nullptr, 16));
}

inline std::string hex(std::uint32_t value, int width) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(width) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open unit effect vectors");
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::istringstream row(line);
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 10U) {
      throw std::runtime_error("bad unit effect vector");
    }
    Vector value;
    value.name = fields[0];
    value.unit_index = parse_u32(fields[1]);
    value.mode = parse_u32(fields[2]);
    value.comparison = parse_u32(fields[3]);
    value.attribute = parse_u32(fields[4]);
    value.coordinates = static_cast<std::uint16_t>(parse_u32(fields[5]));
    value.origin = parse_u64(fields[6]);
    value.load_result = parse_u32(fields[7]);
    value.append_result = static_cast<std::uint8_t>(parse_u32(fields[8]));
    value.action = parse_u32(fields[9]);
    vectors.push_back(value);
  }
  return vectors;
}

inline const std::uint8_t* __cdecl record_for_unit(
    std::uint32_t unit_index) noexcept {
  context().trace += "record=" + hex(unit_index & 0xffU, 2) + ';';
  return context().record.data();
}

inline const std::uint8_t* __fastcall record_coordinates(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  context().trace += "coordinates;";
  return static_cast<const std::uint8_t*>(record) + 6U;
}

inline void __cdecl configure_camera(
    std::uint32_t x, std::uint32_t y) noexcept {
  context().trace += "camera=" + hex(x, 2) + ':' + hex(y, 2) + ';';
}

inline std::uint64_t __cdecl tile_origin(
    std::uint16_t coordinates) noexcept {
  context().trace += "origin=" + hex(coordinates, 4) + ';';
  return context().vector->origin;
}

inline std::uint8_t __fastcall attack(
    const void*, void*) noexcept {
  context().trace += "attr0;";
  return static_cast<std::uint8_t>(context().vector->attribute);
}

inline std::uint8_t __fastcall defense(
    const void*, void*) noexcept {
  context().trace += "attr1;";
  return static_cast<std::uint8_t>(context().vector->attribute);
}

inline std::uint8_t __fastcall spirit(
    const void*, void*) noexcept {
  context().trace += "attr2;";
  return static_cast<std::uint8_t>(context().vector->attribute);
}

inline std::uint8_t __fastcall burst(
    const void*, void*) noexcept {
  context().trace += "attr3;";
  return static_cast<std::uint8_t>(context().vector->attribute);
}

inline std::uint8_t __fastcall morale(
    const void*, void*) noexcept {
  context().trace += "attr4;";
  return static_cast<std::uint8_t>(context().vector->attribute);
}

inline std::uint8_t __fastcall movement(
    const void*, void*) noexcept {
  context().trace += "attr5;";
  return static_cast<std::uint8_t>(context().vector->attribute);
}

inline std::uintptr_t __fastcall lookup(
    void*, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  context().trace += "lookup=" + hex(offset, 8) + ':' + hex(first, 8) +
      ':' + hex(count, 8) + ';';
  return 0x22220000U;
}

inline std::uint32_t __cdecl load_resource(
    void*, const char* path, std::uint32_t index, std::uint32_t output,
    std::uint32_t limit) noexcept {
  auto& current = context();
  current.trace += "load=004917b0:" + std::string(path) + ':' +
      hex(index, 2) + ':' + hex(output, 8) + ':' + hex(limit, 8) + ':' +
      hex(current.vector->load_result, 8) + ';';
  return current.vector->load_result;
}

inline std::uint8_t __cdecl add_record(
    void*, std::uint32_t unit_index) noexcept {
  auto& current = context();
  current.trace += "add=004917b0:" + hex(unit_index, 8) + ':' +
      hex(current.vector->append_result, 2) + ';';
  return current.vector->append_result;
}

inline void __cdecl present_scene(
    void*, std::uint32_t render_context,
    std::uint32_t finalize_presentation) noexcept {
  context().trace += "present=004917b0:" + hex(render_context, 8) + ':' +
      hex(finalize_presentation, 8) + ';';
}

inline void __cdecl destroy_scene(void*) noexcept {
  context().trace += "destroy=004917b0;";
}

inline std::uint32_t __fastcall action_index(
    const void*, void*) noexcept {
  context().trace += "action;";
  return context().vector->action;
}

inline void __cdecl toggle_action(std::uint32_t action) noexcept {
  context().trace += "toggle=" + hex(action, 8) + ';';
}

inline const caocao::native::UnitEffectDependencies dependencies = {
    &record_for_unit,
    &record_coordinates,
    &configure_camera,
    &tile_origin,
    &attack,
    &defense,
    &spirit,
    &burst,
    &morale,
    &movement,
    &lookup,
    &load_resource,
    &add_record,
    &present_scene,
    &destroy_scene,
    &action_index,
    &toggle_action,
};

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.record.fill(0);
  std::memcpy(current.record.data() + 6U, &vector.coordinates,
              sizeof(vector.coordinates));

  caocao::native::unit_effect_dependencies() = dependencies;
  caocao::native::dispatch_unit_effect_43e69f(
      vector.unit_index, vector.mode, vector.comparison);
  caocao::native::reset_unit_effect_dependencies();
  return "name=" + vector.name + " trace=" + current.trace;
}

}  // namespace unit_effect_dispatch_test_support
