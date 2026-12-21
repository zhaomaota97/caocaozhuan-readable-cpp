#include <caocao/native/settings_window_initialization.hpp>

#include <caocao/native/action_panel_refresh.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/settings_tab_switch.hpp>
#include <caocao/native/startup_heap.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTextObject4b6cc8 = 0x004B6CC8U;
constexpr std::uintptr_t kInitializationFlag4b6bbc = 0x004B6BBCU;
constexpr std::uintptr_t kTabWindows4b6ba8 = 0x004B6BA8U;
constexpr std::uintptr_t kSelectedTab48e9a8 = 0x0048E9A8U;
constexpr std::uintptr_t kMainActionPanel4b6a90 = 0x004B6A90U;
constexpr std::uint32_t kExitCallback479155 = 0x00479155U;

constexpr std::array<const char*, 5> kTabNames = {
    "\xC4\xDC\xC1\xA6",
    "\xD7\xB0\xB1\xB8",
    "\xB2\xDF\xC2\xD4",
    "\xCE\xE4\xBD\xAB\xC1\xD0\xB4\xAB",
    "\xB2\xBF\xB6\xD3\xCC\xD8\xD0\xD4",
};

constexpr std::array<std::uint16_t, 5> kResourceIdentifiers = {
    0x00B2U,
    0x00B3U,
    0x00C8U,
    0x00CDU,
    0x011CU,
};

constexpr std::array<std::uintptr_t, 5> kDialogProcedures = {
    0x00476ADFU,
    0x00477794U,
    0x00478641U,
    0x00478553U,
    0x004782E6U,
};

void* __stdcall default_get_dlg_item(void* window,
                                     std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(window), identifier);
}

std::intptr_t __stdcall default_send_dlg_item_message(
    void* window, std::int32_t identifier, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept {
  return ::SendDlgItemMessageA(
      static_cast<HWND>(window), identifier, message,
      static_cast<WPARAM>(wparam), static_cast<LPARAM>(lparam));
}

std::int32_t __stdcall default_get_window_long(
    void* window, std::int32_t index) noexcept {
  return static_cast<std::int32_t>(
      ::GetWindowLongA(static_cast<HWND>(window), index));
}

void* __stdcall default_create_dialog(
    void* instance, const void* resource, void* parent, void* procedure,
    void* parameter) noexcept {
  return ::CreateDialogParamA(
      static_cast<HINSTANCE>(instance), static_cast<LPCSTR>(resource),
      static_cast<HWND>(parent), static_cast<DLGPROC>(procedure),
      static_cast<LPARAM>(reinterpret_cast<std::uintptr_t>(parameter)));
}

void* __cdecl default_initialize_text_object(void* object) noexcept {
  return initialize_text_object_40e290(object);
}

std::int32_t __cdecl default_append_exit_callback(
    std::uint32_t callback) noexcept {
  return append_heap_vector_boolean_481100(callback);
}

void __fastcall default_install_window_tracker(
    void* holder, void* unused_edx, void* window) noexcept {
  install_window_tracker_46280a(
      holder, unused_edx,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window)));
}

std::uint8_t* __cdecl default_copy_string(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  return copy_c_string_481190(destination, source);
}

void __cdecl default_select_tab(std::int32_t tab) noexcept {
  select_settings_tab_4790da(tab);
}

void __fastcall default_refresh_panel(
    void* action_record, void* unused_edx, void* window) noexcept {
  refresh_action_panel_478688(action_record, unused_edx, window);
}

SettingsWindowInitializationState current_state = {
    reinterpret_cast<std::uint8_t*>(kInitializationFlag4b6bbc),
    reinterpret_cast<void*>(kTextObject4b6cc8),
    reinterpret_cast<void**>(kTabWindows4b6ba8),
    reinterpret_cast<std::uint32_t*>(kSelectedTab48e9a8),
    reinterpret_cast<void**>(kMainActionPanel4b6a90),
};

SettingsWindowInitializationDependencies current_dependencies = {
    &default_get_dlg_item,
    &default_send_dlg_item_message,
    &default_get_window_long,
    &default_create_dialog,
    &default_initialize_text_object,
    &default_append_exit_callback,
    &default_install_window_tracker,
    &default_copy_string,
    &default_select_tab,
    &default_refresh_panel,
};

}  // namespace

SettingsWindowInitializationState&
settings_window_initialization_state() noexcept {
  return current_state;
}

SettingsWindowInitializationDependencies&
settings_window_initialization_dependencies() noexcept {
  return current_dependencies;
}

void reset_settings_window_initialization_state() noexcept {
  current_state = {
      reinterpret_cast<std::uint8_t*>(kInitializationFlag4b6bbc),
      reinterpret_cast<void*>(kTextObject4b6cc8),
      reinterpret_cast<void**>(kTabWindows4b6ba8),
      reinterpret_cast<std::uint32_t*>(kSelectedTab48e9a8),
      reinterpret_cast<void**>(kMainActionPanel4b6a90),
  };
}

void reset_settings_window_initialization_dependencies() noexcept {
  current_dependencies = {
      &default_get_dlg_item,
      &default_send_dlg_item_message,
      &default_get_window_long,
      &default_create_dialog,
      &default_initialize_text_object,
      &default_append_exit_callback,
      &default_install_window_tracker,
      &default_copy_string,
      &default_select_tab,
      &default_refresh_panel,
  };
}

void __fastcall initialize_settings_window_478f7b(
    void* action_record, void*, void* window) noexcept {
  auto& hooks = current_dependencies;
  auto& state = current_state;

  const auto initial_flag = *state.initialization_flag;
  if ((initial_flag & 1U) == 0U) {
    *state.initialization_flag = static_cast<std::uint8_t>(initial_flag | 1U);
    (void)hooks.initialize_text_object(state.text_object);
    (void)hooks.append_exit_callback(kExitCallback479155);
  }

  auto* const settings_control = hooks.get_dlg_item(window, 0x405);
  hooks.install_window_tracker(state.text_object, nullptr, settings_control);
  const auto instance = hooks.get_window_long(window, -6);

  std::uint32_t insertion_flag = 1U;
  for (std::size_t index = 0; index < kTabNames.size(); ++index) {
    std::array<std::uint8_t, 16> tab_name{};
    (void)hooks.copy_string(
        tab_name.data(),
        reinterpret_cast<const std::uint8_t*>(kTabNames[index]));
    (void)hooks.send_dlg_item_message(
        window, 0x405, 0x1307U, index,
        reinterpret_cast<std::intptr_t>(&insertion_flag));

    auto* const parent = hooks.get_dlg_item(window, 0x405);
    auto* const created = hooks.create_dialog(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(instance)),
        reinterpret_cast<const void*>(
            static_cast<std::uintptr_t>(kResourceIdentifiers[index])),
        parent,
        reinterpret_cast<void*>(kDialogProcedures[index]), nullptr);
    state.tab_windows[index] = created;
  }

  const auto selected = *state.selected_tab;
  hooks.select_tab(static_cast<std::int32_t>(selected));
  (void)hooks.send_dlg_item_message(
      *state.main_action_panel, 0x405, 0x130CU, selected, 0);
  hooks.refresh_panel(action_record, nullptr, window);
}

}  // namespace caocao::native
