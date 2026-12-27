#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace {

void* captured_control = nullptr;
std::uint32_t release_count = 0;
std::uint32_t finalize_count = 0;
std::uint32_t sort_message_count = 0;
std::uint32_t sort_message = 0;
std::uintptr_t sort_callback = 0;
std::array<std::uint32_t, 3> sort_context{};
std::uint32_t compare_calls = 0;
std::uint32_t compare_first = 0;
std::uint32_t compare_second = 0;
std::uint32_t compare_third = 0;

void* __stdcall get_capture() noexcept {
  return captured_control;
}

std::int32_t __stdcall release_capture() noexcept {
  ++release_count;
  return 1;
}

std::uint32_t virtual_10(void*) noexcept {
  return 0xffffffffU;
}

void virtual_40(void*) noexcept {
  ++finalize_count;
}

std::intptr_t __stdcall capture_sort_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  ++sort_message_count;
  sort_message = message;
  sort_callback = static_cast<std::uintptr_t>(lparam);
  const auto* const context = reinterpret_cast<const std::uint32_t*>(wparam);
  std::memcpy(sort_context.data(), context, sizeof(sort_context));
  return 0;
}

std::uint32_t __fastcall compare_method(
    void*, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  ++compare_calls;
  compare_first = first;
  compare_second = second;
  compare_third = third;
  return 0x17U;
}

}  // namespace

int main() {
  using namespace caocao::native;

  std::array<std::uint8_t, 0x60> object{};
  std::array<std::uint8_t, 0x54> vtable{};
  captured_control = reinterpret_cast<void*>(0x11223344U);
  auto* const vtable_pointer = vtable.data();
  std::memcpy(object.data(), &vtable_pointer, sizeof(vtable_pointer));
  std::memcpy(object.data() + 0x10U, &captured_control,
              sizeof(captured_control));
  const auto method = reinterpret_cast<std::uintptr_t>(
      &validate_action_panel_capture);
  std::memcpy(vtable.data() + 0x4cU, &method, sizeof(method));
  const auto compare = reinterpret_cast<std::uintptr_t>(&compare_method);
  std::memcpy(vtable.data() + 0x1cU, &compare, sizeof(compare));

  reset_action_panel_runtime_dependencies();
  auto& dependencies = action_panel_runtime_dependencies();
  dependencies.get_capture = &get_capture;
  dependencies.release_capture = &release_capture;
  dependencies.virtual_10 = &virtual_10;
  dependencies.virtual_40 = &virtual_40;

#if defined(_M_IX86)
  // Native 0x00465225 is entered through vtable slot +0x4C with three stack
  // arguments and returns with `ret 0Ch`. Calling through the raw helper
  // catches any readable signature that cleans a different number of bytes.
  const auto result = dispatch_vtable_u32x3_return_at(
      object.data(), 0x4cU, 0x01020304U, 0x05060708U, 0x090a0b0cU);
#else
  const auto result = validate_action_panel_capture(
      object.data(), nullptr, 0x01020304U, 0x05060708U, 0x090a0b0cU);
#endif

  void* const control = reinterpret_cast<void*>(0x55667788U);
  std::uint32_t item_values[] = {0x11223344U};
  std::uint32_t previous_item = 2U;
  std::memcpy(object.data(), &vtable_pointer, sizeof(vtable_pointer));
  std::memcpy(object.data() + 0x10U, &control, sizeof(control));
  auto* const item_values_pointer = item_values;
  std::memcpy(object.data() + 0x18U, &item_values_pointer,
              sizeof(item_values_pointer));
  std::memcpy(object.data() + 0x1cU, &previous_item, sizeof(previous_item));

  reset_action_panel_runtime_dependencies();
  dependencies.send_message = &capture_sort_message;
  update_action_panel_item(object.data(), nullptr, 0);

  bool callback_result = false;
#if defined(_M_IX86)
  const auto callback = reinterpret_cast<std::int32_t (__stdcall*)(
      std::uint32_t, std::uint32_t, const std::uint32_t*)>(sort_callback);
#else
  const auto callback = reinterpret_cast<std::int32_t (*)(
      std::uint32_t, std::uint32_t, const std::uint32_t*)>(sort_callback);
#endif
  const auto sort_reverse = sort_context[1];
  sort_context[1] = 1U;
  const auto callback_value = callback(0x01020304U, 0x05060708U,
                                       sort_context.data());
  callback_result = callback_value == static_cast<std::int32_t>(0U - 0x17U);

  reset_action_panel_runtime_dependencies();
  const bool sort_ok =
      result == 0U && release_count == 1U && finalize_count == 1U &&
      sort_message_count == 1U && sort_message == 0x1030U &&
      sort_callback != 0x0046cfc3U &&
      sort_context[0] ==
          static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
              object.data())) &&
      sort_reverse == 0U && sort_context[2] == item_values[0] &&
      compare_calls == 1U && compare_first == 0x01020304U &&
      compare_second == 0x05060708U && compare_third == item_values[0] &&
      callback_result;
  return sort_ok ? 0 : 1;
}
