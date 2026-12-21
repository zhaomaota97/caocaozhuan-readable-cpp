#pragma once

#include <caocao/native/unit_detail_dialog.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace unit_detail_dialog_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t class_index;
  std::uint32_t selection_x;
  std::uint32_t selection_y;
  std::uint32_t band;
  std::uint32_t parent;
  std::uint32_t dialog_result;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string line;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::string name, operation, receiver, class_index, selection_x;
    std::string selection_y, band, parent, dialog_result;
    if (!(row >> name >> operation >> receiver >> class_index >> selection_x >>
          selection_y >> band >> parent >> dialog_result)) {
      continue;
    }
    result.push_back({
        name, parse_hex(operation), parse_hex(receiver),
        parse_hex(class_index), parse_hex(selection_x), parse_hex(selection_y),
        parse_hex(band), parse_hex(parent), parse_hex(dialog_result)});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    stream << std::setw(2) << static_cast<std::uint32_t>(bytes[index]);
  }
  return stream.str();
}

inline std::uint32_t value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

struct Context {
  const Vector* vector = nullptr;
  void* receiver = nullptr;
  void* entry = nullptr;
  std::string events;
};

inline Context& context() {
  static Context storage;
  return storage;
}

inline std::uint32_t normalized_entry(const void* entry) {
  return entry == context().entry ? context().vector->class_index
                                  : value(entry);
}

inline std::uint8_t __fastcall read_band(const void* entry) noexcept {
  context().events += "band:entry=" + hex32(normalized_entry(entry)) + ";";
  return static_cast<std::uint8_t>(context().vector->band);
}

inline std::intptr_t __fastcall open_dialog(
    void* receiver, void*, std::uint32_t resource, void* parent) noexcept {
  context().events += "open:object=" +
      hex32(receiver == context().receiver ? context().vector->receiver
                                           : value(receiver)) +
      ":resource=" + hex32(resource) + ":parent=" + hex32(value(parent)) + ";";
  return static_cast<std::intptr_t>(context().vector->dialog_result);
}

inline caocao::native::UnitDetailDialogDependencies test_dependencies() {
  return {&read_band, &open_dialog};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  alignas(8) std::array<std::uint8_t, 0x20> receiver_object{};
  current.receiver = receiver_object.data();
  current.entry = caocao::native::unit_detail_entry_table_46f034() +
      vector.class_index * 0x19U;

  using namespace caocao::native;
  set_game_window_handle_4b6a68(vector.parent);
  reset_unit_detail_dialog_dependencies();
  unit_detail_dialog_dependencies() = test_dependencies();
  initialize_unit_detail_dialog_46f034(
      receiver_object.data(), nullptr, vector.class_index, vector.selection_x,
      vector.selection_y);
  reset_unit_detail_dialog_dependencies();
  set_game_window_handle_4b6a68(0);

  const auto output = "name=" + vector.name + " state=" +
      hex_bytes(receiver_object.data() + 0x0cU, 8U) + " events=" +
      current.events;
  current.vector = nullptr;
  current.receiver = nullptr;
  current.entry = nullptr;
  return output;
}

}  // namespace unit_detail_dialog_test_support
