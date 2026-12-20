#include <caocao/native/rich_edit_message_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

namespace {

using namespace caocao::native;

void* sound_state = nullptr;
std::int32_t sound_value = -1;
const void* active_object = nullptr;
std::int32_t active_index = -1;
std::uint32_t choice = 0;
std::int32_t message_result = 0;
std::string events;

void check(bool condition) {
  if (!condition) std::exit(1);
}

std::string hex32(std::uint32_t value) {
  static constexpr char digits[] = "0123456789abcdef";
  std::string result(8, '0');
  for (int index = 7; index >= 0; --index) {
    result[static_cast<std::size_t>(index)] = digits[value & 0xFU];
    value >>= 4U;
  }
  return result;
}

std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

void __fastcall play_forced(
    void* state, void*, std::int32_t sound) noexcept {
  sound_state = state;
  sound_value = sound;
}

std::uint32_t __cdecl read_choice(
    const void* object, std::int32_t index) noexcept {
  active_object = object;
  active_index = index;
  return choice;
}

std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::int32_t lparam) noexcept {
  events = hex32(pointer_value(window)) + ':' + hex32(message) + ':' +
           hex32(wparam) + ':' +
           hex32(static_cast<std::uint32_t>(lparam));
  return message_result;
}

}  // namespace

int main() {
  auto& hooks = rich_edit_message_dependencies();
  hooks.play_forced_sound = &play_forced;
  hooks.read_choice = &read_choice;
  hooks.send_message = &send_message;

  update_fixed_rich_edit_bold_465392();
  check(pointer_value(sound_state) == 0x004B69B0U);
  check(sound_value == 0);

  alignas(4) std::uint8_t object[0x20]{};
  *reinterpret_cast<std::uint32_t*>(object + 0x10) = 0x61000000U;
  *reinterpret_cast<std::uint32_t*>(object + 0x18) = 0x62000000U;

  choice = 0;
  message_result = 0xFFFFFFF0;
  check(rich_edit_choice_bias_465453(object, nullptr, 7) == 6);
  check(active_object == object && active_index == 7);
  check(events == "61000000:00001011:00000000:00486c28");

  choice = 1;
  message_result = 4;
  check(rich_edit_choice_bias_465453(object, nullptr, -1) == 16);
  check(active_index == -1);
  check(events == "61000000:00001011:00000000:00486c38");

  choice = 2;
  message_result = -1;
  check(rich_edit_choice_bias_465453(object, nullptr, 0) == 11);
  check(events == "61000000:00001011:00000000:00486c44");

  choice = 3;
  events.clear();
  check(rich_edit_choice_bias_465453(object, nullptr, 0) == 0);
  check(events.empty());

  reset_rich_edit_message_dependencies();
  std::cout << "O\n";
  return 0;
}
