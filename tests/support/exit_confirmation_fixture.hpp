#pragma once

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/fixed_dialog.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace exit_confirmation_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t parent = 0;
  std::uint32_t field_10 = 0;
  std::uint32_t field_14 = 0;
  std::uint32_t field_0c = 0;
  std::uint32_t game_window = 0;
  std::intptr_t dialog_result = 0;
};

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open exit confirmation vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto tab = line.find('\t', start);
      fields.push_back(line.substr(start, tab == std::string::npos
                                              ? std::string::npos
                                              : tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (fields.size() != 8U) {
      throw std::runtime_error("malformed exit confirmation vector");
    }
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2]),
        parse_word(fields[3]), parse_word(fields[4]), parse_word(fields[5]),
        parse_word(fields[6]), static_cast<std::intptr_t>(parse_word(fields[7])),
    });
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

namespace detail {

const Vector* active = nullptr;
std::string events;

inline std::intptr_t __stdcall dialog_box(
    void* instance, const char* template_name, void* parent,
    void* procedure, std::intptr_t parameter) noexcept {
  const auto* object = reinterpret_cast<const std::uint32_t*>(parameter);
  events = "object=";
  for (std::size_t index = 0; index < 6; ++index) {
    if (index != 0) events += ':';
    events += hex32(object[index]);
  }
  events += " instance=" + hex32(static_cast<std::uint32_t>(
                 reinterpret_cast<std::uintptr_t>(instance))) +
            " template=" + hex32(static_cast<std::uint32_t>(
                 reinterpret_cast<std::uintptr_t>(template_name))) +
            " parent=" + hex32(static_cast<std::uint32_t>(
                 reinterpret_cast<std::uintptr_t>(parent))) +
            " procedure=" + hex32(static_cast<std::uint32_t>(
                 reinterpret_cast<std::uintptr_t>(procedure))) + ';';
  return active->dialog_result;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  detail::active = &vector;
  detail::events.clear();
  set_game_window_handle_4b6a68(vector.game_window);
  set_dialog_instance(reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      0x40000000U)));
  set_dialog_box_param_a_entry(&detail::dialog_box);
  std::uint32_t result = 0;
  if (vector.operation == 0x00474B0FU) {
    result = confirm_fixed_dialog_474b0f(
                  reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                      vector.parent)),
                  vector.field_10, vector.field_14, vector.field_0c)
                 ? 1U
                 : 0U;
  } else if (vector.operation == 0x00474AF0U) {
    result = show_exit_confirmation_474af0(
                 vector.field_10, vector.field_14, vector.field_0c)
                 ? 1U
                 : 0U;
  } else {
    set_dialog_box_param_a_entry(nullptr);
    set_dialog_instance(nullptr);
    throw std::runtime_error("unknown exit confirmation operation");
  }
  set_dialog_box_param_a_entry(nullptr);
  set_dialog_instance(nullptr);
  set_game_window_handle_4b6a68(0);
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + detail::events;
}

}  // namespace exit_confirmation_test_support
