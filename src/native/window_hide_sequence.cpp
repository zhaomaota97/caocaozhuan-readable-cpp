#include <caocao/native/window_hide_sequence.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kWindowTable4b5fd0 = 0x004B5FD0U;
constexpr std::uint32_t kWindowCount = 0x15U;

void* default_window_handle(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      *reinterpret_cast<const std::uint32_t*>(
          kWindowTable4b5fd0 + index * sizeof(std::uint32_t))));
}

FixedWindowHideDependencies make_default_dependencies() noexcept {
  return {
      &default_window_handle,
      get_send_message_entry(),
      get_show_window_entry(),
      &select_surface_draw_base_47cae3,
  };
}

FixedWindowHideDependencies dependencies = make_default_dependencies();

}  // namespace

FixedWindowHideDependencies& fixed_window_hide_dependencies() noexcept {
  return dependencies;
}

void reset_fixed_window_hide_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

void __cdecl hide_fixed_window_sequence_4607ff() noexcept {
  auto& current = fixed_window_hide_dependencies();
  for (std::uint32_t index = 0; index < kWindowCount; ++index) {
    void* const window = current.window_handle(index);
    if (index == 2U) {
      (void)current.send_message(window, 0x111U, 0x9CBDU, 0);
    } else {
      (void)current.show_window(window, 0);
    }
  }
  current.select_surface(0);
}

}  // namespace caocao::native
