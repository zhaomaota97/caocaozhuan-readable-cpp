#include <caocao/native/game_globals.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

using namespace caocao::native;

constexpr std::uintptr_t kGameWindow = 0x44444444U;
constexpr std::uintptr_t kSizeWindow = 0x55555555U;
constexpr std::uintptr_t kMenu = 0x11223344U;
constexpr std::uintptr_t kSubMenuOne = 0x22334455U;
constexpr std::uintptr_t kSubMenuTwo = 0x33445566U;
constexpr std::uintptr_t kOtherSubMenu = 0x44556677U;
constexpr std::uintptr_t kLoadedMenu = 0x55667788U;
constexpr std::uintptr_t kProgramInstance = 0x66666666U;

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint32_t parameter;
  std::uint32_t menu_state;
  std::int32_t menu_count;
  std::uint8_t global_mode;
  std::uint32_t zero_word;
  std::uint8_t state_seed;
};

std::vector<std::string> events;
std::uint32_t active_menu_state = 0U;
std::int32_t active_menu_count = 0;

std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 0));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (std::size_t index = 0U; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

void event(const std::string& value) {
  events.push_back(value);
}

Vector parse_vector(const std::string& line) {
  std::array<std::string, 8> fields{};
  std::size_t start = 0U;
  for (std::size_t index = 0U; index < fields.size(); ++index) {
    const auto end = line.find('\t', start);
    fields[index] = line.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    start = end == std::string::npos ? line.size() : end + 1U;
  }
  return {fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
          parse_hex(fields[3]), static_cast<std::int32_t>(parse_hex(fields[4])),
          static_cast<std::uint8_t>(parse_hex(fields[5])), parse_hex(fields[6]),
          static_cast<std::uint8_t>(parse_hex(fields[7]))};
}

void* __stdcall get_menu(void* window) noexcept {
  event("get_menu:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))));
  return reinterpret_cast<void*>(kMenu);
}

void* __stdcall load_menu(void* instance, const char* name) noexcept {
  event("load_menu:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(instance))) + ":" + hex32(
          static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(name))));
  return reinterpret_cast<void*>(kLoadedMenu);
}

std::int32_t __stdcall set_menu(void* window, void* menu) noexcept {
  event("set_menu:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":" + hex32(
          static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(menu))));
  return 0;
}

std::int32_t __stdcall destroy_menu(void* menu) noexcept {
  event("destroy_menu:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(menu))));
  return 0;
}

std::uint32_t __stdcall check_menu_item(
    void* menu, std::uint32_t item, std::uint32_t flags) noexcept {
  event("check_menu_item:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(menu))) + ":" + hex32(item) + ":" +
        hex32(flags));
  return 0;
}

std::uint32_t __stdcall get_menu_state(
    void* menu, std::uint32_t item, std::uint32_t flags) noexcept {
  event("get_menu_state:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(menu))) + ":" + hex32(item) + ":" +
        hex32(flags));
  return active_menu_state;
}

std::int32_t __stdcall get_menu_item_count(void* menu) noexcept {
  event("get_menu_item_count:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(menu))));
  return active_menu_count;
}

std::int32_t __stdcall enable_menu_item(
    void* menu, std::uint32_t item, std::uint32_t flags) noexcept {
  event("enable_menu_item:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(menu))) + ":" + hex32(item) + ":" +
        hex32(flags));
  return 0;
}

void* __stdcall get_sub_menu(void* menu, std::int32_t position) noexcept {
  event("get_sub_menu:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(menu))) + ":" + hex32(position));
  if (position == 1) return reinterpret_cast<void*>(kSubMenuOne);
  if (position == 2) return reinterpret_cast<void*>(kSubMenuTwo);
  return reinterpret_cast<void*>(kOtherSubMenu);
}

std::int32_t __stdcall draw_menu_bar(void* window) noexcept {
  event("draw_menu_bar:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))));
  return 0;
}

std::int32_t __stdcall update_window(void* window) noexcept {
  event("update_window:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))));
  return 0;
}

std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  event("send_message:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":" + hex32(message) +
        ":" + hex32(static_cast<std::uint32_t>(w_param)) + ":" +
        hex32(static_cast<std::uint32_t>(l_param)));
  return 0;
}

std::string run_vector(const Vector& vector) {
  events.clear();
  active_menu_state = vector.menu_state;
  active_menu_count = vector.menu_count;
  write_global_byte_4ac63c_40b900(vector.global_mode);
  set_game_window_handle_4b6a68(kGameWindow);
  set_program_instance_handle_4b6a60(kProgramInstance);
  auto layout = window_layout_snapshot();
  layout.game_window_4b6a68 = static_cast<std::uint32_t>(kGameWindow);
  layout.size_window_4b6a8c = static_cast<std::uint32_t>(kSizeWindow);
  set_window_layout_state(layout);

  auto& state = fixed_zero_state_496f38();
  for (std::size_t index = 0U; index < state.size(); ++index) {
    state[index] = static_cast<std::uint8_t>(vector.state_seed + index);
  }
  std::memcpy(state.data(), &vector.zero_word, sizeof(vector.zero_word));

  MenuStateDependencies dependencies{
      &get_menu, &load_menu, &set_menu, &destroy_menu, &check_menu_item,
      &get_menu_state, &get_menu_item_count, &enable_menu_item, &get_sub_menu,
      &draw_menu_bar, &update_window, &send_message};
  set_menu_state_dependencies(dependencies);

  if (vector.function == 0x00475B17U) {
    send_game_window_commands_475b17(vector.parameter);
  } else if (vector.function == 0x00475967U) {
    rebuild_game_menu_475967();
  } else if (vector.function == 0x00475CEAU) {
    clear_menu_check_marks_475cea(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.parameter)),
        static_cast<std::uint32_t>(vector.menu_count));
  } else if (vector.function == 0x004759BCU) {
    enable_game_menu_4759bc(vector.parameter);
  } else if (vector.function == 0x00426B35U) {
    update_checked_game_menu_state_426b35(vector.parameter);
  } else if (vector.function == 0x00426BA3U) {
    write_global_word_4b0772(
        static_cast<std::uint16_t>(vector.parameter));
    update_selected_game_menu_state_426ba3();
  } else if (vector.function == 0x0042979EU) {
    write_global_word_4b0772(
        static_cast<std::uint16_t>(vector.parameter));
    update_selected_game_menu_state_42979e();
  } else {
    return "unsupported";
  }

  std::ostringstream trace;
  for (std::size_t index = 0U; index < events.size(); ++index) {
    if (index != 0U) trace << ',';
    trace << events[index];
  }
  return "case=" + vector.name + " state=" + hex_bytes(state.data(), state.size()) +
         " trace=" + trace.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty()) std::cout << run_vector(parse_vector(line)) << '\n';
  }
  reset_menu_state_dependencies();
  return 0;
}
