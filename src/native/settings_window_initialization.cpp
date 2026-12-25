#include <caocao/native/settings_window_initialization.hpp>

#include <caocao/native/action_detail_window_procedure.hpp>
#include <caocao/native/action_panel_refresh.hpp>
#include <caocao/native/action_window_procedures.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/rich_edit_navigation.hpp>
#include <caocao/native/settings_summary_window.hpp>
#include <caocao/native/settings_tab_switch.hpp>
#include <caocao/native/startup_heap.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <CommCtrl.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTextObject = 0x004B6CC8U;
constexpr std::uintptr_t kInitializationFlag = 0x004B6BBCU;
constexpr std::uintptr_t kTabWindows = 0x004B6BA8U;
constexpr std::uintptr_t kSelectedTab = 0x0048E9A8U;
constexpr std::uintptr_t kMainActionPanel = 0x004B6A90U;
constexpr std::uint32_t kExitCallback = 0x00479155U;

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

std::intptr_t __stdcall dispatch_action_detail_page(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return action_detail_window_procedure(
      window, message, static_cast<std::uint32_t>(wparam),
      static_cast<std::uint32_t>(lparam));
}

const std::array<void*, 5> kDialogProcedures = {
    reinterpret_cast<void*>(&dispatch_settings_summary_window),
    reinterpret_cast<void*>(&dispatch_action_detail_page),
    reinterpret_cast<void*>(&dispatch_action_panel_dialog),
    reinterpret_cast<void*>(&refresh_action_unit_window),
    reinterpret_cast<void*>(&refresh_action_terrain_window),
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
  return initialize_text_object(object);
}

std::int32_t __cdecl default_append_exit_callback(
    std::uint32_t callback) noexcept {
  return append_heap_vector_boolean(callback);
}

void __fastcall default_install_window_tracker(
    void* holder, void* unused_edx, void* window) noexcept {
  install_window_tracker(
      holder, unused_edx,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window)));
}

std::uint8_t* __cdecl default_copy_string(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  return copy_c_string(destination, source);
}

void __cdecl default_select_tab(std::int32_t tab) noexcept {
  select_settings_tab(tab);
}

void __fastcall default_refresh_panel(
    void* action_record, void* unused_edx, void* window) noexcept {
  refresh_action_panel_default_refresh_panel(action_record, unused_edx, window);
}

SettingsWindowInitializationState current_state = {
    reinterpret_cast<std::uint8_t*>(kInitializationFlag),
    reinterpret_cast<void*>(kTextObject),
    reinterpret_cast<void**>(kTabWindows),
    reinterpret_cast<std::uint32_t*>(kSelectedTab),
    reinterpret_cast<void**>(kMainActionPanel),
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
      reinterpret_cast<std::uint8_t*>(kInitializationFlag),
      reinterpret_cast<void*>(kTextObject),
      reinterpret_cast<void**>(kTabWindows),
      reinterpret_cast<std::uint32_t*>(kSelectedTab),
      reinterpret_cast<void**>(kMainActionPanel),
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

void __fastcall initialize_settings_window(
    void* action_record, void*, void* window) noexcept {
  auto& hooks = current_dependencies;
  auto& state = current_state;
  const auto diagnostic = readable_native_diagnostic_enabled();
  if (diagnostic) {
    std::fprintf(stderr, "settings-init: begin window=%p record=%p\n",
                 window, action_record);
  }

  const auto initial_flag = *state.initialization_flag;
  if ((initial_flag & 1U) == 0U) {
    *state.initialization_flag = static_cast<std::uint8_t>(initial_flag | 1U);
    (void)hooks.initialize_text_object(state.text_object);
    (void)hooks.append_exit_callback(kExitCallback);
  }
  if (diagnostic) std::fprintf(stderr, "settings-init: objects ready\n");

  auto* const settings_control = hooks.get_dlg_item(window, 0x405);
  if (diagnostic) {
    std::fprintf(stderr, "settings-init: tab-control=%p\n", settings_control);
  }
  hooks.install_window_tracker(state.text_object, nullptr, settings_control);
  const auto instance = hooks.get_window_long(window, -6);
  if (diagnostic) {
    std::fprintf(stderr, "settings-init: instance=%08x\n",
                 static_cast<unsigned int>(instance));
  }

  for (std::size_t index = 0; index < kTabNames.size(); ++index) {
    std::array<std::uint8_t, 16> tab_name{};
    if (diagnostic) {
      std::fprintf(stderr, "settings-init: copy page name index=%zu\n",
                   index);
    }
    (void)hooks.copy_string(
        tab_name.data(),
        reinterpret_cast<const std::uint8_t*>(kTabNames[index]));
    if (diagnostic) {
      std::fprintf(stderr, "settings-init: copied page name index=%zu\n",
                   index);
    }
    TCITEMA insertion_item{};
    insertion_item.mask = TCIF_TEXT;
    insertion_item.pszText = reinterpret_cast<LPSTR>(tab_name.data());
    if (diagnostic) {
      std::fprintf(stderr, "settings-init: insert tab index=%zu\n", index);
    }
    (void)hooks.send_dlg_item_message(
        window, 0x405, 0x1307U, index,
        reinterpret_cast<std::intptr_t>(&insertion_item));
    if (diagnostic) {
      std::fprintf(stderr, "settings-init: inserted tab index=%zu\n", index);
    }

    auto* const parent = hooks.get_dlg_item(window, 0x405);
    if (diagnostic) {
      std::fprintf(stderr, "settings-init: page parent index=%zu value=%p\n",
                   index, parent);
    }
    if (diagnostic) {
      std::fprintf(stderr,
                   "settings-init: create page index=%zu resource=%04x "
                   "parent=%p procedure=%p\n",
                   index, static_cast<unsigned int>(kResourceIdentifiers[index]),
                   parent, kDialogProcedures[index]);
    }
    if (index == 2U && !install_rich_edit_mouse_navigation_vtable() &&
        diagnostic) {
      std::fprintf(stderr, "settings-init: rich-edit vtable install failed");
      std::fputc(10, stderr);
      std::fflush(stderr);
    }
    auto* const created = hooks.create_dialog(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(instance)),
        reinterpret_cast<const void*>(
            static_cast<std::uintptr_t>(kResourceIdentifiers[index])),
        parent,
        kDialogProcedures[index], nullptr);
    state.tab_windows[index] = created;
    if (diagnostic) {
      std::fprintf(stderr,
                   "settings-init: created page index=%zu window=%p error=%lu\n",
                   index, created,
                   static_cast<unsigned long>(::GetLastError()));
    }
  }

  const auto selected = *state.selected_tab;
  if (diagnostic) {
    std::fprintf(stderr, "settings-init: select tab=%08x\n",
                 static_cast<unsigned int>(selected));
  }
  hooks.select_tab(static_cast<std::int32_t>(selected));
  (void)hooks.send_dlg_item_message(
      *state.main_action_panel, 0x405, 0x130CU, selected, 0);
  hooks.refresh_panel(action_record, nullptr, window);
  if (diagnostic) std::fprintf(stderr, "settings-init: complete\n");
}

}  // namespace caocao::native
