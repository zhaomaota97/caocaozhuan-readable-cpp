#include <caocao/native/action_text_render.hpp>

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>

namespace {

int checks = 0;
std::string events;
std::uint32_t global_mode = 0;
std::uint32_t current_color = 0;
std::uint32_t virtual_result = 0;

void expect(bool condition) {
  ++checks;
  if (!condition) {
    std::cerr << "failure " << checks << " events=" << events << '\n';
    std::exit(checks);
  }
}

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << value;
  return stream.str();
}

std::uint32_t __fastcall global_mode_entry(
    const void* object, void*) noexcept {
  expect(object == reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(0x00492e20U)));
  events += "global/" + std::to_string(global_mode) + '/';
  return global_mode;
}

std::uint32_t __stdcall get_text_color(void* device_context) noexcept {
  expect(device_context == reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x12345678U)));
  events += "get/";
  return current_color;
}

std::uint32_t __fastcall virtual_query(
    void* object, void*, std::uint32_t argument) noexcept {
  expect(object != nullptr);
  expect(argument == 0x55667788U);
  events += "virtual/" + std::to_string(virtual_result) + '/';
  return virtual_result;
}

void __cdecl draw_text(
    void* device_context, const char* text, std::int32_t count,
    caocao::native::NativeTextRectangle* rectangle,
    std::uint32_t flags, std::uint32_t text_color,
    std::uint32_t shadow_color, void*) noexcept {
  expect(device_context == reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x12345678U)));
  expect(std::string(text) == "A1");
  expect(count == -1);
  expect(flags == 0x8024U);
  expect(rectangle->left == 1 && rectangle->top == 2 &&
         rectangle->right == 3 && rectangle->bottom == 4);
  events += "draw/" + hex32(text_color) + '/' + hex32(shadow_color) + '/';
}

void reset_case(std::uint32_t mode, std::uint32_t color,
                std::uint32_t query_result) {
  events.clear();
  global_mode = mode;
  current_color = color;
  virtual_result = query_result;
}

void run_case(void* owner) {
  alignas(4) unsigned char row[0x2c]{};
  const auto index = static_cast<std::uint32_t>(0x55667788U);
  const auto device_context = static_cast<std::uintptr_t>(0x12345678U);
  const auto left = static_cast<std::int32_t>(1);
  const auto top = static_cast<std::int32_t>(2);
  const auto right = static_cast<std::int32_t>(3);
  const auto bottom = static_cast<std::int32_t>(4);
  std::memcpy(row + 0x08U, &index, sizeof(index));
  std::memcpy(row + 0x18U, &device_context, sizeof(device_context));
  char text[] = "A1";
  caocao::native::NativeTextRectangle rectangle{left, top, right, bottom};
  caocao::native::draw_action_text_464d62(
      owner, nullptr, row, text, &rectangle, 0x8024U);
}

}  // namespace

int main() {
  auto& hooks = caocao::native::action_text_render_dependencies();
  hooks.global_mode_is_one = &global_mode_entry;
  hooks.get_text_color = &get_text_color;
  hooks.virtual_query = &virtual_query;
  hooks.draw_text = &draw_text;

  alignas(4) unsigned char owner[0x40]{};
  const auto special_window = static_cast<std::uint32_t>(0x01000015U);
  std::memcpy(owner + 0x3cU, &special_window, sizeof(special_window));

  reset_case(1, 0x00ffffffU, 1);
  run_case(owner);
  expect(events ==
         "get/global/1/draw/ffffff/ffffffff/");

  reset_case(1, 0x00112233U, 1);
  run_case(owner);
  expect(events ==
         "get/global/1/draw/112233/1000013/");

  reset_case(0, 0x00112233U, 1);
  run_case(owner);
  expect(events ==
         "get/global/0/virtual/1/draw/112233/ffffffff/");

  reset_case(0, 0x00112233U, 0);
  run_case(owner);
  expect(events ==
         "get/global/0/virtual/0/draw/112233/1000013/");

  reset_case(0, 0x00ffffffU, 0);
  run_case(owner);
  expect(events ==
         "get/global/0/virtual/0/draw/ffffff/ffffffff/");

  const auto normal_window = static_cast<std::uint32_t>(0x01000014U);
  std::memcpy(owner + 0x3cU, &normal_window, sizeof(normal_window));
  reset_case(0, 0x00445566U, 0);
  run_case(owner);
  expect(events ==
         "get/global/0/virtual/0/draw/445566/ffffff/");

  caocao::native::reset_action_text_render_dependencies();
  return 0;
}
