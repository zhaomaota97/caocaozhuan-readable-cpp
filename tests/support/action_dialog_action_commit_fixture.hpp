#pragma once

#include <caocao/native/action_dialog_action_commit.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_action_commit_test_support {

struct Vector {
  std::string name;
  std::uint32_t action{0};
  std::uint32_t lookup{0};
  std::uint32_t count{0};
  std::uint32_t remove{0};
  std::uint32_t word{0};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
  std::string events;
};

struct Output {
  std::string events;
  std::uint32_t state{0};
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
    std::string action;
    std::string lookup;
    std::string count;
    std::string remove;
    std::string word;
    fields >> vector.name >> action >> lookup >> count >> remove >> word;
    vector.action = parse_hex(action);
    vector.lookup = parse_hex(lookup);
    vector.count = parse_hex(count);
    vector.remove = parse_hex(remove);
    vector.word = parse_hex(word);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t offset32(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline std::uint8_t __fastcall lookup(
    void* controller, void*, std::uint32_t action) noexcept {
  context().events += "lookup=" + hex32(offset32(controller)) + ':' +
      hex32(action) + ';';
  return static_cast<std::uint8_t>(context().vector->lookup);
}

inline std::uint8_t __cdecl count() noexcept {
  context().events += "count;";
  return static_cast<std::uint8_t>(context().vector->count);
}

inline void __cdecl sound(std::int32_t value) noexcept {
  context().events += "sound=" + hex32(static_cast<std::uint32_t>(value)) + ';';
}

inline std::uint32_t __fastcall remove(
    void* receiver, void*, std::uint32_t action) noexcept {
  context().events += "remove=" + hex32(offset32(receiver)) + ':' +
      hex32(action) + ';';
  return context().vector->remove;
}

inline void __fastcall notify(
    void* receiver, void*, std::uint32_t action) noexcept {
  context().events += "notify=" + hex32(offset32(receiver)) + ':' +
      hex32(action) + ';';
}

inline void __fastcall overview(void* receiver, void*) noexcept {
  context().events += "overview=" + hex32(offset32(receiver)) + ';';
}

inline std::uint32_t __fastcall word(
    const void* controller, void*) noexcept {
  context().events += "word=" + hex32(offset32(controller)) + ';';
  return context().vector->word;
}

inline void __cdecl toggle(std::uint32_t action_index) noexcept {
  context().events += "toggle=" + hex32(action_index) + ';';
}

inline void __fastcall layout(void* secondary, void*) noexcept {
  context().events += "layout=" + hex32(offset32(secondary)) + ';';
}

inline caocao::native::ActionDialogActionCommitDependencies dependencies() {
  return {&lookup, &count, &sound, &remove, &notify, &overview,
          &word, &toggle, &layout};
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline Output run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x700> object;
  object.fill(0xa5U);
  const auto controller = reinterpret_cast<std::uintptr_t>(object.data() + 0x100U);
  const auto secondary = reinterpret_cast<std::uintptr_t>(object.data() + 0x500U);
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x20U) = controller;
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x24U) = secondary;

  auto& state = context();
  state.vector = &vector;
  state.receiver = object.data();
  state.events.clear();
  using namespace caocao::native;
  action_dialog_action_commit_dependencies() = dependencies();
  commit_action_dialog_action_46befb(object.data(), nullptr, vector.action);
  reset_action_dialog_action_commit_dependencies();
  return {state.events, fnv1a(object.data() + 0x100U,
                              object.size() - 0x100U)};
}

}  // namespace action_dialog_action_commit_test_support
