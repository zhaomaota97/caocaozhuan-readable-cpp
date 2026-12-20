#include <caocao/native/dialog_value_sync.hpp>

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

namespace {
using namespace caocao::native;
std::string events;
std::uint32_t current_integer = 7;
std::int32_t translated = 1;
const char* current_text = "same";
void check(bool condition) {
  if (!condition) {
    std::cerr << "check failed; events=" << events << '\n';
    std::exit(1);
  }
}

std::uint32_t __stdcall get_integer(
    void*, std::int32_t, std::int32_t* flag, std::int32_t) noexcept {
  events += "g";
  *flag = translated;
  return current_integer;
}
std::int32_t __stdcall set_integer(
    void*, std::int32_t, std::uint32_t, std::int32_t) noexcept {
  events += "s";
  return 1;
}
std::int32_t __stdcall get_text(
    void*, char* output, std::int32_t) noexcept {
  events += "x";
  const auto length = static_cast<std::int32_t>(std::strlen(current_text));
  std::memcpy(output, current_text, static_cast<std::size_t>(length) + 1);
  return length;
}
std::int32_t __stdcall set_text(void*, const char*) noexcept {
  events += "t";
  return 1;
}
void* __stdcall get_capture() noexcept {
  events += "c";
  return reinterpret_cast<void*>(0x61000000U);
}
std::int32_t __stdcall release_capture() noexcept {
  events += "r";
  return 1;
}

std::uint32_t load(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, 4);
  return value;
}

}  // namespace

int main() {
  auto& hooks = dialog_value_sync_dependencies();
  hooks.get_dialog_item_int = &get_integer;
  hooks.set_dialog_item_int = &set_integer;
  hooks.get_window_text = &get_text;
  hooks.set_window_text = &set_text;
  hooks.get_capture = &get_capture;
  hooks.release_capture = &release_capture;

  check(sync_dialog_uint_468e1a(nullptr, 1, 7, 0) == 1);
  check(events == "g");
  events.clear();
  translated = 0;
  check(sync_dialog_uint_468e1a(nullptr, 1, 7, 0) == 1);
  check(events == "gs");

  events.clear();
  const auto* text = reinterpret_cast<const std::uint8_t*>("same");
  check(sync_window_text_468e67(nullptr, text) == 1);
  check(events == "x");
  events.clear();
  current_text = "diff";
  check(sync_window_text_468e67(nullptr, text) == 1);
  check(events == "xt");

  alignas(4) std::uint8_t object[0x30]{};
  *reinterpret_cast<std::uint32_t*>(object + 4) = 0x61000000U;
  *reinterpret_cast<std::uint32_t*>(object + 0x2c) = 0xffffffffU;
  events.clear();
  increment_and_release_capture_46a72e(object);
  check(events == "cr");
  check(load(object, 0x2c) == 0U);

  reset_dialog_value_sync_dependencies();
  std::cout << "O\n";
  return 0;
}
