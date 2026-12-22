#include <caocao/native/dialog_stack.hpp>

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/text_window_lifecycle.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

void* __fastcall default_construct_text_window(
    void* receiver, void*) noexcept {
  return construct_text_window_default_construct_text_window(receiver, nullptr);
}

std::intptr_t __fastcall default_open_dialog(
    void* receiver, void*, void* parent, std::uint32_t index,
    std::uint32_t value_28, std::uint32_t value_29) noexcept {
  return open_dialog_default_open_dialog(
      receiver, nullptr, parent, index, value_28, value_29);
}

std::uint32_t __fastcall default_destroy_text_window(
    void* receiver, void*) noexcept {
  return destroy_text_window(receiver, nullptr);
}

constexpr DialogStackDependencies kDefaultDependencies = {
    &default_construct_text_window,
    &default_open_dialog,
    &default_destroy_text_window,
};

DialogStackDependencies dependencies = kDefaultDependencies;

}  // namespace

DialogStackDependencies& dialog_stack_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_stack_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl open_row_dialog(
    void* parent, std::uint32_t index, std::uint32_t value_28,
    std::uint32_t value_29) noexcept {
  auto& hooks = dialog_stack_dependencies();
  alignas(8) std::array<std::uint8_t, 0x40> receiver{};
  (void)hooks.construct_text_window(receiver.data(), nullptr);
  (void)hooks.open_dialog(
      receiver.data(), nullptr, parent, index, value_28, value_29);
  (void)hooks.destroy_text_window(receiver.data(), nullptr);
}

}  // namespace caocao::native
