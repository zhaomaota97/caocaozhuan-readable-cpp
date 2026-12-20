#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_control_helpers.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <vector>

namespace {

struct Trace {
  std::vector<std::array<std::uintptr_t, 4>> messages;
  std::vector<std::uintptr_t> destroyed;
  std::vector<std::array<std::uintptr_t, 2>> ended;
  std::intptr_t message_result = 0;
};

Trace trace;

void expect(bool condition) {
  if (!condition) std::exit(1);
}

std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  trace.messages.push_back({
      reinterpret_cast<std::uintptr_t>(window), message, wparam,
      static_cast<std::uintptr_t>(lparam)});
  return trace.message_result;
}

void __fastcall destroy_object(void* object) noexcept {
  trace.destroyed.push_back(reinterpret_cast<std::uintptr_t>(object));
}

std::intptr_t __stdcall end_dialog(
    void* window, std::intptr_t result) noexcept {
  trace.ended.push_back({
      reinterpret_cast<std::uintptr_t>(window),
      static_cast<std::uintptr_t>(result)});
  return 1;
}

void store_pointer(void* object, std::size_t offset,
                   std::uintptr_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset,
              &value, sizeof(value));
}

}  // namespace

int main() {
  using namespace caocao::native;
  const auto previous_send = get_send_message_entry();
  const auto previous_destroy =
      native_object_lifecycle_dependencies().destroy_vtable_object_475830;
  const auto previous_end = window_control_dependencies().end_dialog;
  set_send_message_entry(&send_message);
  native_object_lifecycle_dependencies().destroy_vtable_object_475830 =
      &destroy_object;
  window_control_dependencies().end_dialog = &end_dialog;

  alignas(4) std::array<std::uint8_t, 0x40> object{};
  constexpr std::uintptr_t window_10 = 0x00610000U;
  constexpr std::uintptr_t window_04 = 0x00620000U;
  store_pointer(object.data(), 0x10U, window_10);
  store_pointer(object.data(), 0x04U, window_04);

  trace = {};
  trace.message_result = 1;
  expect(query_window_session_end_41b8af(
      reinterpret_cast<void*>(window_10)));
  expect(trace.messages == std::vector<std::array<std::uintptr_t, 4>>{{
      window_10, 0x00f0U, 0U, 0U}});

  trace = {};
  trace.message_result = 0;
  expect(!query_window_session_end_41b8af(
      reinterpret_cast<void*>(window_10)));
  trace.message_result = -1;
  expect(!query_window_session_end_41b8af(
      reinterpret_cast<void*>(window_10)));

  for (const std::int32_t ending : {0, 1, -1, 0x10000}) {
    trace = {};
    set_window_session_end_41b8cf(
        reinterpret_cast<void*>(window_10), ending);
    expect(trace.messages.size() == 1U);
    expect(trace.messages[0] == std::array<std::uintptr_t, 4>{
        window_10, 0x00f1U,
        ending != 0 ? std::uintptr_t{1} : std::uintptr_t{0}, 0U});
  }

  trace = {};
  destroy_window_control_subobject_41c290(object.data());
  expect(trace.destroyed == std::vector<std::uintptr_t>{
      reinterpret_cast<std::uintptr_t>(object.data()) + 0x0cU});
  expect(trace.messages.empty());

  for (const std::intptr_t message_result :
       {std::intptr_t{0}, std::intptr_t{-1}, std::intptr_t{0x12345678}}) {
    trace = {};
    trace.message_result = message_result;
    expect(notify_window_control_1004_41c3c0(object.data()) == message_result);
    expect(trace.messages == std::vector<std::array<std::uintptr_t, 4>>{{
        window_10, 0x1004U, 0U, 0U}});
  }

  trace = {};
  notify_window_control_101d_41c430(
      object.data(), nullptr, 0x1234abcdU);
  expect(trace.messages == std::vector<std::array<std::uintptr_t, 4>>{{
      window_10, 0x101dU, 0x1234abcdU, 0U}});

  trace = {};
  close_window_control_dialog_41c4b0(object.data());
  expect(trace.ended == std::vector<std::array<std::uintptr_t, 2>>{{window_04,
      static_cast<std::uintptr_t>(static_cast<std::intptr_t>(-1))}});
  expect(trace.messages.empty());

  reset_window_control_dependencies();
  window_control_dependencies().end_dialog = previous_end;
  native_object_lifecycle_dependencies().destroy_vtable_object_475830 =
      previous_destroy;
  set_send_message_entry(previous_send);
  std::cout << "O\n";
  return 0;
}
