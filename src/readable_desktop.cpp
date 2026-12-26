#include <caocao/native/audio_output.hpp>
#include <caocao/native/autodll_autosave_configuration.hpp>
#include <caocao/native/draw_state_wrappers.hpp>
#include <caocao/native/sequence_runtime.hpp>
#include <caocao/native/sequence_command_dispatch.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/status_list_initialization.hpp>
#include <caocao/native/window_control_helpers.hpp>
#include <caocao/native/settings_dialog.hpp>
#include <caocao/native/settings_mode_button_draw.hpp>
#include <caocao/native/rich_edit_navigation.hpp>
#include <caocao/native/item_card_text_metric.hpp>
#include <caocao/native/action_dialog_commands.hpp>
#include <caocao/native/action_dialog_predicates.hpp>
#include <caocao/native/action_class_row_render.hpp>
#include <caocao/native/action_resource_grid.hpp>
#include <caocao/native/dialog_owner_selection.hpp>
#include <caocao/native/unit_record_comparison.hpp>
#include <caocao/native/action_dialog_runtime.hpp>
#include <caocao/native/action_dialog_command_finish.hpp>
#include <caocao/native/action_dialog_setup.hpp>
#include <caocao/native/action_dialog_header_initialization.hpp>
#include <caocao/native/action_record_delta_display.hpp>
#include <caocao/native/action_dialog_record_insert.hpp>
#include <caocao/native/action_record_refresh.hpp>
#include <caocao/native/action_record_removal.hpp>
#include <caocao/native/action_record_availability.hpp>
#include <caocao/native/action_dialog_detail.hpp>
#include <caocao/native/action_dialog_action_selection.hpp>
#include <caocao/native/action_dialog_selection_dispatch.hpp>
#include <caocao/native/action_dialog_entry_helpers.hpp>
#include <caocao/native/action_dialog_record_refresh.hpp>
#include <caocao/native/action_dialog_selection_commit.hpp>
#include <caocao/native/action_dialog_selection_visuals.hpp>
#include <caocao/native/action_dialog_action_commit.hpp>
#include <caocao/native/action_dialog_width_query.hpp>
#include <caocao/native/action_dialog_class_list.hpp>
#include <caocao/native/action_dialog_class_row_render.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/text_dialog_confirmation.hpp>
#include <caocao/native/wrapper_helpers.hpp>
#include <caocao/native/list_control_runtime.hpp>
#include <caocao/native/list_control_procedures.hpp>
#include <caocao/native/list_control_grade.hpp>
#include <caocao/native/window_teardown_chain.hpp>
#include <caocao/native/list_control_initialization.hpp>
#include <caocao/native/dialog_control_actions.hpp>
#include <caocao/native/dialog_window_positioning.hpp>
#include <caocao/native/quantity_dialog_input.hpp>
#include <caocao/native/quantity_dialog_control_setup.hpp>
#include <caocao/native/dialog_owner_forwarding.hpp>
#include <caocao/native/dialog_drag_actions.hpp>
#include <caocao/native/window_placement.hpp>
#include <caocao/native/dialog_message_forwarders.hpp>
#include <caocao/native/rich_edit_mode_switch.hpp>
#include <caocao/native/rich_edit_dual_panel.hpp>
#include <caocao/native/rich_edit_embedded_modal.hpp>
#include <caocao/native/rich_edit_choice_dialog.hpp>
#include <caocao/native/rich_edit_modal_initialization.hpp>
#include <caocao/native/rich_edit_modal_layout.hpp>
#include <caocao/native/unit_info_preview.hpp>
#include <caocao/native/window_item_layout.hpp>
#include <caocao/native/window_message_dispatch.hpp>
#include <caocao/native/window_scroll_layout.hpp>
#include <caocao/native/window_dialog_resize.hpp>
#include <caocao/native/action_dialog_predicates.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_panel_message.hpp>
#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/action_equipment_panel.hpp>
#include <caocao/native/action_row_render.hpp>
#include <caocao/native/battle_status_action_list.hpp>
#include <caocao/native/battle_status_row_render.hpp>
#include <caocao/native/character_glyph.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/process_startup.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/rich_edit_message_helpers.hpp>
#include <caocao/native/rich_edit_navigation.hpp>
#include <caocao/native/selected_action_dialog.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/settings_sort.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/startup_command_line.hpp>
#include <caocao/native/window_child_handlers.hpp>
#include <caocao/native/window_item_layout.hpp>
#include <caocao/native/window_paint_methods.hpp>
#include <caocao/native/window_placement.hpp>
#include <caocao/native/window_transition.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdio>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

HMODULE native_resource_module = nullptr;
std::array<char, MAX_PATH> native_module_path{};
std::array<char, 0x8000> native_command_line{};
bool trace_enabled = false;
bool native_diagnostic_enabled = false;

bool replace_native_pointer(
    std::uintptr_t address, std::uintptr_t expected,
    std::uintptr_t replacement) noexcept {
  SYSTEM_INFO system_information{};
  ::GetSystemInfo(&system_information);
  const auto page_size = system_information.dwPageSize;
  const auto page = address & ~(static_cast<std::uintptr_t>(page_size) - 1U);
  DWORD previous_protection = 0;
  if (!::VirtualProtect(reinterpret_cast<void*>(page), page_size,
                        PAGE_READWRITE, &previous_protection)) {
    return false;
  }
  auto* const slot = reinterpret_cast<std::uintptr_t*>(address);
  const bool matched = *slot == expected;
  if (matched) *slot = replacement;
  const bool restored = ::VirtualProtect(
      reinterpret_cast<void*>(page), page_size, previous_protection,
      &previous_protection) != FALSE;
  if (matched) {
    (void)::FlushInstructionCache(
        ::GetCurrentProcess(), reinterpret_cast<void*>(page), page_size);
  }
  return matched && restored;
}

std::uint32_t __fastcall route_toolbar_window_message_vtable(
    void* object, void*, std::int32_t message, void* device_context,
    std::uint32_t parameter) noexcept {
  return caocao::native::handle_toolbar_window_message(
      object, message, device_context, parameter);
}

std::uint32_t __fastcall route_window_transition_message_vtable(
    void* object, void*, std::int32_t message, void* device_context,
    std::uint32_t parameter) noexcept {
  return caocao::native::handle_window_message(
      object, message, device_context, parameter);
}

std::uint32_t __fastcall route_nonnegative_vtable(
    void*, void*, std::uint32_t value) noexcept {
  return caocao::native::nonnegative(value);
}

void __fastcall route_dispatch_vtable_38_vtable(
    void* object, void*, std::uint32_t argument) noexcept {
  caocao::native::dispatch_vtable_38(object, argument);
}

void __fastcall route_empty_thiscall_u32_vtable(
    const void* object, void*, std::uint32_t argument) noexcept {
  caocao::native::empty_thiscall_invoke_slot_1(object, argument);
}

void __fastcall route_dispatch_vtable_04_args3_vtable(
    void* object, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  caocao::native::dispatch_vtable_04_args3(
      object, first, second, third);
}

void __fastcall route_empty_noarg_vtable(void*, void*) noexcept {}

std::uint32_t __fastcall route_constant_one_vtable(void*, void*) noexcept {
  return caocao::native::constant_invoke_slot_1(nullptr);
}

std::uint32_t __fastcall route_constant_five_vtable(void*, void*) noexcept {
  return caocao::native::constant_invoke_slot_2(nullptr);
}

std::uint32_t __fastcall route_list_view_name_vtable(void*, void*) noexcept {
  return caocao::native::constant_pointer_main_slot_1(nullptr);
}

std::uint32_t __fastcall route_tab_ctrl_name_vtable(void*, void*) noexcept {
  return caocao::native::constant_pointer_main_slot_2(nullptr);
}

std::uint32_t __fastcall route_cancel_dialog_name_vtable(
    void*, void*) noexcept {
  return caocao::native::constant_pointer_main_slot_3(nullptr);
}

std::uint32_t __fastcall route_subclass_window_name_vtable(
    void*, void*) noexcept {
  return caocao::native::constant_pointer_invoke_slot_2(nullptr);
}

std::uint32_t __fastcall route_header_control_name_vtable(
    void*, void*) noexcept {
  return caocao::native::constant_pointer_invoke_slot_3(nullptr);
}

std::uint32_t __fastcall route_constant_pointer_main_slot_4_vtable(
    void*, void*) noexcept {
  return caocao::native::constant_pointer_main_slot_4(nullptr);
}

std::uint32_t __fastcall route_constant_pointer_invoke_slot_4_vtable(
    void*, void*) noexcept {
  return caocao::native::constant_pointer_invoke_slot_4(nullptr);
}

void __fastcall route_empty_object_destructor_vtable(void*, void*) noexcept {
  caocao::native::empty_thiscall_trivial_object_destructor(nullptr);
}

void __fastcall route_empty_noop_vtable(void*, void*) noexcept {
  caocao::native::empty_thiscall_invoke_slot_4(nullptr);
}

std::uint32_t __fastcall route_ignored_finalize_message_vtable(
    void*, void*) noexcept {
  return caocao::native::ignored_return_finalize_dialog_message(
      nullptr, 0U, 0U, 0U);
}

std::int32_t __fastcall route_compare_settings_records_vtable(
    void*, void*, const void* left, const void* right,
    std::uint32_t mode) noexcept {
  return caocao::native::compare_settings_action_records(
      left, right, mode);
}

std::int32_t __fastcall route_compare_unit_records_vtable(
    void*, void*, const std::uint8_t* left,
    const std::uint8_t* right, std::int32_t mode) noexcept {
  return caocao::native::compare_unit_records(left, right, mode);
}

std::uint32_t __fastcall route_initialize_fields_main_vtable(
    void* object, void*) noexcept {
  return caocao::native::initialize_fields_main(object);
}

std::uint32_t __fastcall route_dispatch_sequence_command_vtable(
    void* object, void*) noexcept {
  return caocao::native::dispatch_sequence_command(object);
}

std::uint32_t __fastcall route_indexed_positive_or_tail_vtable(
    void* object, void*, std::uint32_t index) noexcept {
  return caocao::native::indexed_positive_or_tail(object, index);
}

std::int32_t __fastcall route_compare_via_vtable_54_vtable(
    void* object, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t selector) noexcept {
  return caocao::native::compare_via_vtable_54(
      object, first, second, selector);
}

std::uint32_t __fastcall route_forward_nested_message_slot_1_vtable(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return caocao::native::forward_nested_message_main_slot_1(
      object, message, wparam, lparam);
}

std::uint32_t __fastcall route_forward_nested_message_slot_2_vtable(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return caocao::native::forward_nested_message_main_slot_2(
      object, message, wparam, lparam);
}

std::uint32_t __fastcall route_forward_nested_message_slot_3_vtable(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return caocao::native::forward_nested_message_main_slot_3(
      object, message, wparam, lparam);
}

class DesktopFloatingWindowPreparationHost final
    : public caocao::native::FloatingWindowPreparationHost {
 public:
  std::uint32_t parent_window(std::uint32_t window) noexcept override {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        ::GetParent(reinterpret_cast<HWND>(
            static_cast<std::uintptr_t>(window)))));
  }

  void enable_window(std::uint32_t window,
                     std::int32_t enable) noexcept override {
    (void)::EnableWindow(
        reinterpret_cast<HWND>(static_cast<std::uintptr_t>(window)),
        enable != 0 ? TRUE : FALSE);
  }

  void attach_embedded_window(
      void* embedded_object, std::uint32_t window,
      std::uint32_t parent) noexcept override {
    caocao::native::select_dialog_owner(
        embedded_object, nullptr,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(parent)));
  }

  std::uint32_t load_cursor(
      std::uint32_t instance, std::uint32_t resource) noexcept override {
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        ::LoadCursorA(
            reinterpret_cast<HINSTANCE>(
                static_cast<std::uintptr_t>(instance)),
            MAKEINTRESOURCEA(static_cast<WORD>(resource)))));
  }

  void set_cursor(std::uint32_t cursor) noexcept override {
    (void)::SetCursor(reinterpret_cast<HCURSOR>(
        static_cast<std::uintptr_t>(cursor)));
  }
};

class DesktopFloatingWindowHost final
    : public caocao::native::FloatingWindowHost {
 public:
  void update_char_bold() noexcept override {
    caocao::native::rich_edit_mode_dependencies().update_char_bold();
  }

  void prepare_window(void* object) noexcept override {
    caocao::native::prepare_floating_window(preparation_host_, object);
  }

  bool cursor_position(
      caocao::native::Point32& point) noexcept override {
    POINT native_point{};
    const bool succeeded = ::GetCursorPos(&native_point) != FALSE;
    point.x = native_point.x;
    point.y = native_point.y;
    return succeeded;
  }

  bool window_rectangle(
      std::uint32_t window,
      caocao::native::Rect32& rectangle) noexcept override {
    RECT native_rectangle{};
    const bool succeeded = ::GetWindowRect(
        reinterpret_cast<HWND>(static_cast<std::uintptr_t>(window)),
        &native_rectangle) != FALSE;
    rectangle.left = native_rectangle.left;
    rectangle.top = native_rectangle.top;
    rectangle.right = native_rectangle.right;
    rectangle.bottom = native_rectangle.bottom;
    return succeeded;
  }

  std::int32_t system_metric(std::uint32_t index) noexcept override {
    return ::GetSystemMetrics(static_cast<int>(index));
  }

  std::int32_t multiply_divide(
      std::int32_t number, std::int32_t numerator,
      std::int32_t denominator) noexcept override {
    return caocao::native::mul_div(number, numerator, denominator);
  }

  bool set_window_position(
      std::uint32_t window, std::int32_t x, std::int32_t y,
      std::int32_t width, std::int32_t height,
      std::uint32_t flags) noexcept override {
    return ::SetWindowPos(
        reinterpret_cast<HWND>(static_cast<std::uintptr_t>(window)),
        nullptr, x, y, width, height, flags) != FALSE;
  }

 private:
  DesktopFloatingWindowPreparationHost preparation_host_{};
};

void __fastcall route_prepare_floating_window_vtable(
    void* object, void*) noexcept {
  static DesktopFloatingWindowPreparationHost host;
  caocao::native::prepare_floating_window(host, object);
}

void __fastcall route_place_floating_window_vtable(
    void* object, void*) noexcept {
  static DesktopFloatingWindowHost host;
  caocao::native::place_floating_window(host, object);
}

void install_action_window_vtables() noexcept {
  struct Entry {
    std::uintptr_t native;
    std::uintptr_t readable;
  };
  const Entry entries[] = {
      {0x00463691U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::route_action_window_message)},
      {0x004629DFU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::forward_child_window_message)},
      {0x00462A0CU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::paint_attached_child_window)},
      {0x0047B400U,
       reinterpret_cast<std::uintptr_t>(
           &route_constant_pointer_invoke_slot_4_vtable)},
  };
  // Two action-window subobject tables share the same four-slot base. Keep
  // each slot on the recovered implementation instead of re-entering PE code.
  constexpr std::uintptr_t kTables[] = {
      0x00487658U, 0x00487668U, 0x004876F0U};
  for (const auto table : kTables) {
    for (std::size_t index = 0; index < std::size(entries); ++index) {
      (void)replace_native_pointer(
          table + index * sizeof(std::uintptr_t), entries[index].native,
          entries[index].readable);
    }
  }
  const Entry child_entries[] = {
      {0x00462F3DU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::handle_child_window_message)},
      {0x004629DFU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::forward_child_window_message)},
      {0x00462A0CU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::paint_attached_child_window)},
      {0x0047B340U,
       reinterpret_cast<std::uintptr_t>(
           &route_constant_pointer_main_slot_4_vtable)},
  };
  for (std::size_t index = 0; index < std::size(child_entries); ++index) {
    (void)replace_native_pointer(
        0x004876D0U + index * sizeof(std::uintptr_t),
        child_entries[index].native, child_entries[index].readable);
  }

  // Every tracked child window ultimately dispatches through selected virtual
  // slots. The native image stores these pointers in several object vtables,
  // not only in the action-window tables above. Replace all of them so creating
  // a tab page cannot re-enter protected PE code.
  constexpr std::uintptr_t kVtableBegin = 0x00486000U;
  constexpr std::uintptr_t kVtableEnd = 0x0048A800U;
  const Entry tracked_window_entries[] = {
      {0x00462987U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::forward_window_message_vtable)},
      {0x004629DFU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::forward_child_window_message)},
      {0x00462A0CU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::paint_attached_child_window)},
      {0x00463442U,
       reinterpret_cast<std::uintptr_t>(
           &route_toolbar_window_message_vtable)},
      {0x004658C0U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::refresh_action_equipment_object)},
      {0x00465053U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::dispatch_action_panel_input)},
      {0x004632B1U,
       reinterpret_cast<std::uintptr_t>(
           &route_window_transition_message_vtable)},
      {0x004651F7U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::paint_action_panel)},
      {0x004644A6U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::handle_action_panel_cursor)},
      {0x00464599U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::draw_action_panel_item)},
      {0x00464A97U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::dispatch_action_panel_message)},
      {0x00465A40U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::refresh_battle_status_action_list)},
      {0x004655E5U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::render_battle_status_row)},
      {0x00465839U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::open_selected_action_dialog)},
      {0x00465453U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::rich_edit_choice_bias)},
      {0x00464E1FU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::update_action_panel_item)},
      {0x00464F8EU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::select_action_panel_current_item)},
      {0x00464FEFU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::reset_action_panel_state)},
      {0x00464E90U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::handle_action_panel_pointer)},
      {0x00465225U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::validate_action_panel_capture)},
      {0x004652B9U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::relay_action_panel_pointer)},
      {0x004653A9U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::compare_action_state_values)},
      {0x00472DC0U,
       reinterpret_cast<std::uintptr_t>(&route_nonnegative_vtable)},
      {0x0040E240U,
       reinterpret_cast<std::uintptr_t>(&route_empty_noarg_vtable)},
      {0x00472B60U,
       reinterpret_cast<std::uintptr_t>(&route_dispatch_vtable_38_vtable)},
      {0x00479DA1U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::get_settings_sort_spacing)},
      {0x00479F91U,
       reinterpret_cast<std::uintptr_t>(
           &route_compare_settings_records_vtable)},
      {0x0047A3CCU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::initialize_action_panel_content)},
      {0x0047A64FU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::render_action_row)},
      {0x0047ADE4U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::select_action_at_index)},
      {0x004806E4U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::draw_character_glyph)},
      {0x00418C20U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::configuration_constant_zero)},
      {0x0047026DU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::dispatch_item_mouse_message)},
      {0x00470493U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::refresh_item_details)},
      {0x004705D4U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::draw_receiver_border)},
      {0x004705FAU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::draw_parent_relative_border)},
      {0x0040E340U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::draw_state_default_draw_state)},
      {0x00410273U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::load_sequence_record)},
      {0x004109EFU,
       reinterpret_cast<std::uintptr_t>(
           &route_dispatch_sequence_command_vtable)},
      {0x00418C00U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::read_first_packed_word)},
      {0x0041A518U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::initialize_status_list)},
      {0x0041C430U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::notify_window_control_101d)},
      {0x0041C4B0U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::close_window_control_dialog)},
      {0x0045BC23U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::dispatch_settings_mode_command)},
      {0x0045BD05U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::draw_settings_mode_button)},
      {0x00463811U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::dispatch_rich_edit_mouse_message)},
      {0x00463A66U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::draw_rich_edit_control_line)},
      {0x00466EAFU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::measure_item_card_text_width)},
      {0x00467146U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::action_record_is_selectable)},
      {0x004671A5U,
       reinterpret_cast<std::uintptr_t>(
           &route_compare_unit_records_vtable)},
      {0x004676EFU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::refresh_action_dialog_image_list)},
      {0x00467E57U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::finish_action_dialog_with_three_commands)},
      {0x00467F2EU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::initialize_class_action_dialog_records)},
      {0x00468028U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::finish_action_dialog_with_four_commands)},
      {0x0046823AU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::initialize_action_dialog_header)},
      {0x004683EFU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::display_selected_action_record_delta)},
      {0x00468448U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::locate_action_record_slot)},
      {0x0046871CU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::refresh_action_record_condition_values)},
      {0x0046878AU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::initialize_action_dialog_record_order)},
      {0x00468834U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::submit_action_record)},
      {0x00468877U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::action_record_is_affordable)},
      {0x00468B3EU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::finish_action_dialog_with_five_commands)},
      {0x00468BD1U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::refresh_selected_action_record)},
      {0x00468C09U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::action_record_is_available)},
      {0x0046A6AEU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::draw_action_dialog_detail)},
      {0x0046A89EU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::commit_action_dialog_action_selection)},
      {0x0046B32AU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::reset_action_dialog_records)},
      {0x0046B3DAU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::dispatch_action_dialog_selection)},
      {0x0046B41FU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::action_dialog_modified_entry_available)},
      {0x0046B5E0U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::reset_action_dialog_commands)},
      {0x0046B671U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::dispatch_action_dialog_quantity)},
      {0x0046B742U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::action_dialog_entry_available)},
      {0x0046BA91U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::insert_action_dialog_record)},
      {0x0046BB6FU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::refresh_action_dialog_records)},
      {0x0046BBE0U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::finish_action_dialog_setup)},
      {0x0046BC8DU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::commit_action_dialog_selection)},
      {0x0046BDACU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::draw_action_dialog_selection)},
      {0x0046BE3BU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::update_action_dialog_selection)},
      {0x0046BEFBU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::commit_action_dialog_action)},
      {0x0046C4B9U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::query_action_dialog_width)},
      {0x0046C53BU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::initialize_action_dialog_class_list)},
      {0x0046C7A0U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::render_action_dialog_class_row)},
      {0x0046CB68U,
       reinterpret_cast<std::uintptr_t>(
           &route_compare_via_vtable_54_vtable)},
      {0x0046CBC9U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::release_list_control_image_list)},
      {0x0046CC12U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::list_control_table_value)},
      {0x0046CC75U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::format_list_control_grade)},
      {0x0046CD5EU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::list_control_table_byte)},
      {0x0046CD90U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::format_list_control_value)},
      {0x0046D207U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::release_tracked_handle)},
      {0x0046D749U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::initialize_list_control)},
      {0x0046D96FU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::hide_reparent_list_control)},
      {0x0046DB13U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::handle_secondary_dialog_message)},
      {0x0046DB60U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::position_dialog_over_parent)},
      {0x0046DD05U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::close_secondary_dialog)},
      {0x0046DE9CU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::handle_quantity_dialog_message)},
      {0x0046DFA0U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::initialize_quantity_dialog_controls)},
      {0x0046E32EU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::confirm_quantity_dialog)},
      {0x0046E3C8U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::handle_dialog_owner_message)},
      {0x0046E81FU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::handle_dialog_drag_message)},
      {0x0046E982U,
       reinterpret_cast<std::uintptr_t>(
           &route_prepare_floating_window_vtable)},
      {0x0046E9DBU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::destroy_window_chain)},
      {0x0046EA8EU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::initialize_nested_dialog_run_slot_1)},
      {0x0046EACCU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::paint_list_control)},
      {0x0046EB6BU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::initialize_nested_dialog_run_slot_2)},
      {0x0046EBC7U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::handle_rich_edit_message)},
      {0x0046EC96U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::initialize_dual_panel_dialog)},
      {0x0046EEE5U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::initialize_embedded_rich_edit_modal)},
      {0x0046F0ACU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::handle_embedded_choice_dialog_message)},
      {0x0046F161U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::initialize_rich_edit_modal)},
      {0x0046F2E7U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::forward_dialog_message)},
      {0x0046F335U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::layout_rich_edit_modal)},
      {0x0046F9BAU,
       reinterpret_cast<std::uintptr_t>(
           &route_place_floating_window_vtable)},
      {0x0046FA85U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::refresh_unit_info_preview)},
      {0x00470036U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::detach_window_pair)},
      {0x00470103U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::refresh_item_product_panel)},
      {0x0047018CU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::paint_item_state)},
      {0x00470686U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::dispatch_window_message)},
      {0x0047072DU,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::rebuild_item_list)},
      {0x004708F1U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::align_item_rectangle)},
      {0x00470B00U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::layout_scroll_items)},
      {0x00470DF3U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::dispatch_scroll_action)},
      {0x00470E93U,
       reinterpret_cast<std::uintptr_t>(
           &caocao::native::resize_help_dialog)},
       {0x0040E230U,
        reinterpret_cast<std::uintptr_t>(
            &route_list_view_name_vtable)},
       {0x0040E2B0U,
        reinterpret_cast<std::uintptr_t>(
            &route_tab_ctrl_name_vtable)},
       {0x0040E2C0U,
        reinterpret_cast<std::uintptr_t>(
            &route_dispatch_vtable_04_args3_vtable)},
       {0x0040E2F0U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::end_dialog_ff)},
       {0x0040E310U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::draw_state_run_slot_1)},
       {0x0040E370U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::draw_state_run_slot_2)},
       {0x0040E3D0U,
        reinterpret_cast<std::uintptr_t>(
            &route_constant_one_vtable)},
       {0x0040E450U,
        reinterpret_cast<std::uintptr_t>(
            &route_cancel_dialog_name_vtable)},
       {0x0041023CU,
        reinterpret_cast<std::uintptr_t>(
            &route_initialize_fields_main_vtable)},
       {0x00410598U,
        reinterpret_cast<std::uintptr_t>(
            &route_constant_five_vtable)},
       {0x0041AA4DU,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::render_action_resource_grid)},
       {0x0041AC86U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::confirm_text_dialog)},
       {0x0041C460U,
        reinterpret_cast<std::uintptr_t>(
            &route_indexed_positive_or_tail_vtable)},
       {0x0042B510U,
        reinterpret_cast<std::uintptr_t>(
            &route_empty_object_destructor_vtable)},
       {0x0045BCD0U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::forward_run_slot_3)},
       {0x0045BCEAU,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::forward_run_slot_4)},
       {0x004654E1U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::refresh_combat_status_columns)},
       {0x004659F9U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::can_use_action)},
       {0x00466340U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::close_available_action_dialog)},
       {0x00466388U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::refresh_action_reach)},
       {0x004670B5U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::color_action_draw_item)},
       {0x00467721U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::draw_action_dialog_image)},
       {0x0046776AU,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::render_action_class_row)},
       {0x00467EF5U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::close_action_dialog_by_identity)},
       {0x0046D42FU,
        reinterpret_cast<std::uintptr_t>(
            &route_empty_noop_vtable)},
       {0x0046EA3DU,
        reinterpret_cast<std::uintptr_t>(
            &route_forward_nested_message_slot_1_vtable)},
       {0x0046EB1AU,
        reinterpret_cast<std::uintptr_t>(
            &route_forward_nested_message_slot_2_vtable)},
       {0x0046EE94U,
        reinterpret_cast<std::uintptr_t>(
            &route_forward_nested_message_slot_3_vtable)},
       {0x00472860U,
        reinterpret_cast<std::uintptr_t>(
            &route_subclass_window_name_vtable)},
       {0x00472870U,
        reinterpret_cast<std::uintptr_t>(
            &route_header_control_name_vtable)},
       {0x00472E70U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::end_dialog_zero)},
       {0x004758B0U,
        reinterpret_cast<std::uintptr_t>(
            &caocao::native::end_dialog_two)},
      {0x004758A0U,
       reinterpret_cast<std::uintptr_t>(
           &route_ignored_finalize_message_vtable)},
  };
  for (auto address = kVtableBegin; address < kVtableEnd;
       address += sizeof(std::uintptr_t)) {
    const auto current = *reinterpret_cast<const std::uintptr_t*>(address);
    for (const auto& entry : tracked_window_entries) {
      if (current == entry.native) {
        (void)replace_native_pointer(
            address, entry.native, entry.readable);
        break;
      }
    }
  }
}

void publish_native_module_path() noexcept {
  char module_path[MAX_PATH]{};
  const DWORD length = ::GetModuleFileNameA(
      native_resource_module, module_path,
      static_cast<DWORD>(sizeof(module_path)));
  DWORD selected_length = length;
  if (selected_length == 0U || selected_length >= sizeof(module_path)) {
    const std::size_t fallback_length =
        std::strlen(native_module_path.data());
    if (fallback_length == 0U ||
        fallback_length >= sizeof(module_path)) {
      native_command_line.fill('\0');
      return;
    }
    std::memcpy(module_path, native_module_path.data(), fallback_length);
    module_path[fallback_length] = '\0';
    selected_length = static_cast<DWORD>(fallback_length);
  }
  if (selected_length == 0U) {
    native_command_line.fill('\0');
    return;
  }
  bool quote = false;
  for (DWORD index = 0; index < selected_length; ++index) {
    const char character = module_path[index];
    if (character == 0x20 || character == '\t') quote = true;
  }
  std::size_t cursor = 0;
  if (quote && cursor + 1U < native_command_line.size()) {
    native_command_line[cursor++] = static_cast<char>(0x22);
  }
  for (DWORD index = 0; index < selected_length &&
                        cursor + 1U < native_command_line.size(); ++index) {
    native_command_line[cursor++] = module_path[index];
  }
  if (quote && cursor + 1U < native_command_line.size()) {
    native_command_line[cursor++] = static_cast<char>(0x22);
  }
  native_command_line[cursor] = '\0';
}

void* __stdcall readable_get_module(const char* name) noexcept {
  if (name == nullptr && native_resource_module != nullptr) {
    return native_resource_module;
  }
  return ::GetModuleHandleA(name);
}

char* __stdcall readable_get_command_line() noexcept {
  return native_command_line.data();
}

std::uint32_t __stdcall readable_get_module_file_name(
    void* module, char* path, std::uint32_t capacity) noexcept {
  HMODULE selected = static_cast<HMODULE>(module);
  if ((selected == nullptr || selected == native_resource_module) &&
      native_module_path.front() != '\0') {
    const std::size_t length = std::strlen(native_module_path.data());
    if (capacity != 0U) {
      const std::size_t copied =
          length < static_cast<std::size_t>(capacity - 1U)
              ? length : static_cast<std::size_t>(capacity - 1U);
      std::memcpy(path, native_module_path.data(), copied);
      path[copied] = '\0';
    }
    return static_cast<std::uint32_t>(length);
  }
  if (selected == nullptr && native_resource_module != nullptr) {
    selected = native_resource_module;
  }
  return ::GetModuleFileNameA(selected, path, capacity);
}

}  // namespace

extern "C" __declspec(dllexport) void __cdecl GhidraSetNativeImageBase(
    void* base) noexcept {
  const bool mapped = base != nullptr;
  caocao::native::set_native_image_mapped(mapped);
  if (mapped) install_action_window_vtables();
}

extern "C" __declspec(dllexport) void __cdecl GhidraConfigureAutoDll(
    const char* native_directory) noexcept {
  if (native_directory == nullptr || *native_directory == '\0') return;
  char configuration_path[1024]{};
  const int written = std::snprintf(
      configuration_path, sizeof(configuration_path), "%s\\AutoDLL.ini",
      native_directory);
  if (written > 0 && static_cast<std::size_t>(written) <
                         sizeof(configuration_path)) {
    caocao::native::load_autodll_autosave_configuration_file(
        configuration_path);
  }
}

extern "C" __declspec(dllexport) void __cdecl GhidraSetNativeResourceModule(
    HMODULE module) noexcept {
  native_resource_module = module;
  publish_native_module_path();
}

extern "C" __declspec(dllexport) void __cdecl GhidraSetNativeModulePath(
    const char* module_path) noexcept {
  if (module_path == nullptr || *module_path == '\0') {
    native_module_path.fill('\0');
  } else {
    std::strncpy(native_module_path.data(), module_path,
                 native_module_path.size() - 1U);
    native_module_path.back() = '\0';
  }
  publish_native_module_path();
}

extern "C" __declspec(dllexport) void __cdecl GhidraSetNativeCommandLine(
    const char* command_line) noexcept {
  if (command_line == nullptr || *command_line == '\0') {
    publish_native_module_path();
    return;
  }
  std::strncpy(native_command_line.data(), command_line,
               native_command_line.size() - 1U);
  native_command_line.back() = '\0';
}

extern "C" __declspec(dllexport) void __cdecl GhidraSetNativeTrace(
    int enabled) noexcept {
  trace_enabled = enabled != 0;
  caocao::native::set_readable_runtime_trace(trace_enabled);
  char diagnostic[8]{};
  native_diagnostic_enabled = ::GetEnvironmentVariableA(
      "CAOCAO_NATIVE_DIAGNOSTIC", diagnostic,
      static_cast<DWORD>(sizeof(diagnostic))) != 0U;
  caocao::native::set_readable_native_diagnostic(
      native_diagnostic_enabled);
}

extern "C" __declspec(dllexport) void __cdecl GhidraSetAudioMuted(
    int muted) noexcept {
  caocao::native::set_audio_output_muted(muted != 0);
}

extern "C" __declspec(dllexport) void __cdecl crt_program_entry() {
  auto& dependencies = caocao::native::process_startup_dependencies();
  dependencies.get_module = &readable_get_module;
  dependencies.get_command_line = &readable_get_command_line;
  caocao::native::reset_startup_command_line_dependencies();
  caocao::native::startup_command_line_dependencies().get_module_file_name =
      &readable_get_module_file_name;
  caocao::native::install_readable_runtime_dependencies();
  if (trace_enabled) std::fprintf(stderr, "readable-host startup begin\n");
  const auto result = caocao::native::run_process_startup();
  if (trace_enabled) {
    std::fprintf(stderr, "readable-host startup complete result=%08lx muted=%d\n",
                 static_cast<unsigned long>(result),
                 caocao::native::is_audio_output_muted() ? 1 : 0);
  }
}
