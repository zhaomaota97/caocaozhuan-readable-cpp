#pragma once

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/startup_ui_callbacks.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace startup_ui_callbacks_test_support {

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::string text;
  std::int32_t code = 0;
  std::uint32_t message = 0;
  std::int32_t mouse_x = 0;
  std::uint32_t continue_flag = 0;
  std::uintptr_t overlay = 0;
  std::uintptr_t hook = 0;
  std::uint16_t device = 0;
  std::uintptr_t window = 0;
  std::int32_t next_result = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
  std::uint32_t lookups = 0;
};

inline std::array<std::array<std::uint8_t, 16>, 0x200> record_names{};
inline bool record_names_initialized = false;

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline void initialize_record_names() {
  if (record_names_initialized) return;
  for (std::uint32_t index = 0; index < record_names.size(); ++index) {
    std::ostringstream name;
    name << "record" << std::setfill('0') << std::setw(3) << index;
    const auto value = name.str();
    for (std::size_t position = 0; position < value.size(); ++position) {
      record_names[index][position] = static_cast<std::uint8_t>(value[position]);
    }
  }
  record_names_initialized = true;
}

inline const std::uint8_t* record_name(std::uint32_t index) noexcept {
  context().trace += "record:" + hex32(index) + ";";
  return record_names[index].data();
}

inline std::int32_t __cdecl compare_strings(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return caocao::native::compare_zero_strings_47fcc3(left, right);
}

inline std::uint32_t __stdcall record_mci(
    std::uint32_t device, std::uint32_t message, std::uintptr_t flags,
    void* parameters) noexcept {
  const auto* words = static_cast<const std::uint32_t*>(parameters);
  context().trace += "mci:" + hex32(device) + ":" + hex32(message) + ":" +
                     hex32(static_cast<std::uint32_t>(flags)) + ":" +
                     hex32(words[0]) + ":" + hex32(words[1]) + ":" +
                     hex32(words[2]) + ";";
  return 0;
}

inline std::int32_t __stdcall record_next_hook(
    void* hook, std::int32_t code, std::uintptr_t wparam,
    void*) noexcept {
  context().trace += "next:" + hex32(static_cast<std::uint32_t>(
                                      reinterpret_cast<std::uintptr_t>(hook))) +
                     ":" + hex32(static_cast<std::uint32_t>(code)) + ":" +
                     hex32(static_cast<std::uint32_t>(wparam)) + ";";
  return context().vector->next_result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open startup UI vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("startup UI vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 12U) {
      throw std::runtime_error("malformed startup UI vector row");
    }
    Vector vector;
    vector.name = fields[0];
    vector.function = parse_hex(fields[1]);
    vector.text = fields[2];
    vector.code = static_cast<std::int32_t>(parse_hex(fields[3]));
    vector.message = parse_hex(fields[4]);
    vector.mouse_x = static_cast<std::int32_t>(parse_hex(fields[5]));
    vector.continue_flag = parse_hex(fields[6]);
    vector.overlay = parse_hex(fields[7]);
    vector.hook = parse_hex(fields[8]);
    vector.device = static_cast<std::uint16_t>(parse_hex(fields[9]));
    vector.window = parse_hex(fields[10]);
    vector.next_result = static_cast<std::int32_t>(parse_hex(fields[11]));
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  initialize_record_names();
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.lookups = 0;
  reset_startup_ui_callback_dependencies();
  auto& dependencies = startup_ui_callback_dependencies();
  dependencies.action_record_name_41ef20 = &record_name;
  dependencies.compare_zero_strings_47fcc3 = &compare_strings;
  dependencies.send_mci_command = &record_mci;
  dependencies.call_next_hook_ex = &record_next_hook;
  set_game_window_handle_4b6a68(vector.window);
  set_avi_continue_flag_497a94(vector.continue_flag);
  set_avi_completion_flag_497a90(0U);
  set_avi_overlay_window_497a9c(vector.overlay);
  set_avi_hook_handle_497a98(vector.hook);
  set_avi_mci_device_497ae0(vector.device);

  std::uint32_t result = 0;
  if (vector.function == 0x0041EEC0U) {
    result = find_action_record_by_name_41eec0(
        reinterpret_cast<const std::uint8_t*>(vector.text.c_str()));
  } else if (vector.function == 0x0041EFBEU) {
    NativeMouseHookInfo info{};
    info.x = vector.mouse_x;
    info.message = vector.message;
    info.window = static_cast<std::uintptr_t>(vector.window);
    result = static_cast<std::uint32_t>(avi_mouse_hook_41efbe(
        vector.code, vector.code, &info));
  } else {
    throw std::runtime_error("unknown startup UI function");
  }

  return "name=" + vector.name + " result=" + hex32(result) +
         " completion=" + hex32(avi_completion_flag_497a90()) +
         " trace=" + current.trace;
}

}  // namespace startup_ui_callbacks_test_support
