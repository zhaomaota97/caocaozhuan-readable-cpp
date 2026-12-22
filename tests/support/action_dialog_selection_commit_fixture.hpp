#pragma once

#include <caocao/native/action_dialog_selection_commit.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_selection_commit_test_support {

struct Vector {
  std::string name;
  std::int32_t index{0};
  std::uint32_t primary_count{0};
  std::uint32_t secondary_count{0};
  std::uint32_t validation{0};
  std::uint32_t source{0};
  std::uint32_t action{0};
  std::array<std::uint8_t, 7> tail{};
  std::uint32_t virtual_result{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::uint8_t* selected{nullptr};
  std::string events;
};

struct Output {
  std::string events;
  std::array<std::uint8_t, 8> record{};
  std::uint32_t state{0};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(2)
         << (value & 0xffU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::string record_hex(const std::uint8_t* record) {
  std::string result;
  for (std::size_t index = 0; index < 8U; ++index) {
    result += hex8(record[index]);
  }
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto tab = line.find('\t', start);
      fields.push_back(line.substr(start, tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (fields.size() != 15U) return {};
    Vector vector;
    vector.name = fields[0];
    vector.index = static_cast<std::int32_t>(parse_hex(fields[1]));
    vector.primary_count = parse_hex(fields[2]);
    vector.secondary_count = parse_hex(fields[3]);
    vector.validation = parse_hex(fields[4]);
    vector.source = parse_hex(fields[5]);
    vector.action = parse_hex(fields[6]);
    for (std::size_t index = 0; index < vector.tail.size(); ++index) {
      vector.tail[index] = static_cast<std::uint8_t>(
          parse_hex(fields[7U + index]));
    }
    vector.virtual_result = parse_hex(fields[14]);
    result.push_back(vector);
  }
  return result;
}

inline void append(const std::string& text) {
  context().events += text + ';';
}

inline void* __fastcall select(
    void*, void*, std::int32_t index) noexcept {
  append("select:" + hex32(static_cast<std::uint32_t>(index)));
  return context().selected;
}

inline std::uint32_t __fastcall field(const void*, void*) noexcept {
  append("field");
  return context().vector->source;
}

inline std::uint32_t __fastcall validate(
    const void* source, void*, std::uint32_t action) noexcept {
  append("validate:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(source))) + ':' + hex8(action));
  return context().vector->validation;
}

inline void __fastcall fill(void* object, void*, std::uint32_t index) noexcept {
  append("fill:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' + hex8(index));
}

inline void __fastcall sound(
    void* state, void*, std::int32_t sound_index,
    std::int32_t restart) noexcept {
  append("sound:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(state))) + ':' +
      hex32(static_cast<std::uint32_t>(sound_index)) + ':' +
      hex32(static_cast<std::uint32_t>(restart)));
}

inline void __fastcall begin_update(void*, void*) noexcept {
  append("begin");
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t,
    std::intptr_t) noexcept {
  append("send:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(message));
  return context().vector->primary_count;
}

inline std::intptr_t __fastcall count(void*, void*) noexcept {
  append("count");
  return context().vector->secondary_count;
}

inline std::uint32_t __fastcall commit(
    void*, void*, const std::uint8_t* record) noexcept {
  append("commit:" + record_hex(record));
  return 1U;
}

inline bool __fastcall delete_item(
    void*, void*, std::uint32_t value) noexcept {
  append("delete:" + hex32(value));
  return true;
}

inline void __fastcall end_update(void*, void*) noexcept {
  append("end");
}

inline void __fastcall layout(void*, void*) noexcept {
  append("layout");
}

inline std::uint32_t __fastcall virtual_10(void*, void*) noexcept {
  append("virtual10");
  return context().vector->virtual_result;
}

inline void __fastcall virtual_30(
    void*, void*, std::uint32_t value) noexcept {
  append("virtual30:" + hex32(value));
}

inline caocao::native::ActionDialogSelectionCommitDependencies dependencies() {
  return {&select, &field, &validate, &fill, &sound, &begin_update,
          &send_message, &count, &commit, &delete_item, &end_update,
          &layout, &virtual_10, &virtual_30};
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline Output run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x700> receiver;
  receiver.fill(0xa5U);
  const std::uint32_t window = 0x52000010U;
  const std::uint32_t controller = 0x73000050U;
  std::memcpy(receiver.data() + 0x10, &window, sizeof(window));
  std::memcpy(receiver.data() + 0x50, &controller, sizeof(controller));

  std::array<std::uint8_t, 8> selected;
  selected.fill(0xa5U);
  selected[0] = static_cast<std::uint8_t>(vector.action);
  std::copy(vector.tail.begin(), vector.tail.end(), selected.begin() + 1);

  auto& state = context();
  state.vector = &vector;
  state.selected = selected.data();
  state.events.clear();
  using namespace caocao::native;
  action_dialog_selection_commit_dependencies() = dependencies();
  commit_action_dialog_selection_46bc8d(
      receiver.data(), nullptr, vector.index);
  reset_action_dialog_selection_commit_dependencies();
  return {state.events, selected,
          fnv1a(receiver.data() + 4, receiver.size() - 4)};
}

}  // namespace action_dialog_selection_commit_test_support
