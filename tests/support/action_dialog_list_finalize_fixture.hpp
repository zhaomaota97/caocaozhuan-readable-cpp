#pragma once

#include <caocao/native/action_dialog_list_finalize.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_list_finalize_test_support {

struct Vector {
  std::string name;
  std::uint32_t parent{0};
  std::uint32_t second{0};
  std::uint32_t item{0};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (row.size() != 0U && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string parent;
    std::string second;
    std::string item;
    fields >> vector.name >> parent >> second >> item;
    vector.parent = parse_hex(parent);
    vector.second = parse_hex(second);
    vector.item = parse_hex(item);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t offset32(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline std::uint32_t pointer32(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void __fastcall attach_list(
    void* subobject, void*, void* parent) noexcept {
  context().events += "attachlist=" + hex32(offset32(subobject)) + ':' +
      hex32(pointer32(parent)) + ';';
}

inline void* __stdcall get_item(void* parent, std::int32_t id) noexcept {
  context().events += "get=" + hex32(pointer32(parent)) + ':' + hex32(id) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->item));
}

inline void __fastcall attach_item(
    void* subobject, void*, void* item) noexcept {
  context().events += "attachitem=" + hex32(offset32(subobject)) + ':' +
      hex32(pointer32(item)) + ';';
}

inline void __fastcall primary(void* this_field, void*) noexcept {
  context().events += "primary=" + hex32(offset32(this_field)) + ';';
}

inline void __fastcall prepare_secondary(
    void* subobject, void*, void* parent) noexcept {
  context().events += "prepare=" + hex32(offset32(subobject)) + ':' +
      hex32(pointer32(parent)) + ';';
}

inline void __fastcall finish_secondary(void* subobject, void*) noexcept {
  context().events += "finish=" + hex32(offset32(subobject)) + ';';
}

inline void __cdecl attach_windows(void* first, void* second) noexcept {
  context().events += "attach=" + hex32(pointer32(first)) + ':' +
      hex32(pointer32(second)) + ';';
}

inline caocao::native::ActionDialogListFinalizeDependencies dependencies() {
  return {&attach_list, &get_item, &attach_item, &primary,
          &prepare_secondary, &finish_secondary, &attach_windows};
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x700> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uint32_t*>(object.data()) = vector.parent;
  *reinterpret_cast<std::uint32_t*>(object.data() + 4U) = vector.second;
  *reinterpret_cast<std::uint32_t*>(object.data() + 8U) = 0x71000000U;
  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.events.clear();
  using namespace caocao::native;
  action_dialog_list_finalize_dependencies() = dependencies();
  finalize_action_dialog_list_46c43a(object.data(), nullptr);
  reset_action_dialog_list_finalize_dependencies();
  return current.events;
}

}  // namespace action_dialog_list_finalize_test_support
