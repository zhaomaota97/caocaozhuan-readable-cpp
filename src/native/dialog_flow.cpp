#include <caocao/native/dialog_flow.hpp>

#include <caocao/native/action_data_loading.hpp>
#include <caocao/native/action_dialog_lifecycle.hpp>
#include <caocao/native/cd_audio_state.hpp>
#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/configuration_window_procedure.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/native_message_dialog.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/save_dialog.hpp>
#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kContainerObject = 0x004aab68U;
constexpr std::uintptr_t kClearBytes = 0x004a1128U;
constexpr std::uintptr_t kActionRecord = 0x004b0770U;
constexpr std::uintptr_t kLoadedDataBuffer = 0x00496f60U;
constexpr std::uintptr_t kWindowState = 0x004b69b8U;
constexpr std::uintptr_t kSelectionError = 0x0048b608U;
constexpr std::uintptr_t kNativeDialogStatus = 0x0048B4C8U;
constexpr std::uintptr_t kNativeSelectedOption = 0x0049773CU;
constexpr std::uintptr_t kNativeSaveMarker = 0x00497740U;
constexpr std::uintptr_t kNativeEndMarker = 0x0048BAD8U;
constexpr std::uintptr_t kNativeContainerResult = 0x00496F60U;

int report_dialog_exception(PEXCEPTION_POINTERS exception) noexcept;

std::uint32_t __fastcall default_container_extent(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(
      object, offset, first_index, count);
}

void default_initialize_modules() noexcept {
  load_action_tables();
}

void __fastcall default_initialize_window(
    void* receiver, void*, std::uint32_t track) noexcept {
  select_cd_track(receiver, nullptr, track, 1U);
}

std::uint32_t default_check_selection() noexcept {
  std::uint32_t result = 0U;
  __try {
    result = initialize_action_dialog_main() ? 1U : 0U;
  } __except (report_dialog_exception(GetExceptionInformation())) {
    result = 0U;
  }
  return result;
}

void default_show_error(const char* message) noexcept {
  show_native_error_message(message);
}

void default_open_kankyou() noexcept {
  if (readable_runtime_trace_enabled() ||
      readable_native_diagnostic_enabled()) {
    std::fprintf(stderr, "dialog-flow open-kankyou begin\n");
    std::fflush(stderr);
  }
  const auto result = open_kankyou_dialog();
  if (readable_runtime_trace_enabled() ||
      readable_native_diagnostic_enabled()) {
    std::fprintf(stderr, "dialog-flow open-kankyou end result=%p\n",
                 reinterpret_cast<void*>(result));
    std::fflush(stderr);
  }
}

DialogFlowDependencies current_dependencies = {
    &default_container_extent,
    &fill_u32,
    &default_initialize_modules,
    &initialize_action_record,
    &default_initialize_window,
    &choose_load_state_with_status,
    &default_open_kankyou,
    &default_check_selection,
    &default_show_error,
    &hide_auxiliary_windows,
    &reset_game_status,
};

DialogFlowState current_state;

int report_dialog_exception(PEXCEPTION_POINTERS exception) noexcept {
  if (readable_native_diagnostic_enabled() && exception != nullptr &&
      exception->ExceptionRecord != nullptr) {
    const auto* const record = exception->ExceptionRecord;
    std::fprintf(stderr,
                 "dialog-flow exception code=%08lx address=%p "
                 "flags=%08lx\n",
                 static_cast<unsigned long>(record->ExceptionCode),
                 record->ExceptionAddress,
                 static_cast<unsigned long>(record->ExceptionFlags));
    if (exception->ContextRecord != nullptr) {
      std::fprintf(stderr, "dialog-flow exception eip=%p esp=%p ebp=%p\n",
                   reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                       exception->ContextRecord->Eip)),
                   reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                       exception->ContextRecord->Esp)),
                   reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                       exception->ContextRecord->Ebp)));
    }
    std::fflush(stderr);
  }
  (void)exception;
  return EXCEPTION_EXECUTE_HANDLER;
}

std::intptr_t __stdcall readable_selection_window_procedure(
    void* parent, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  __try {
    return selection_window_procedure(parent, message, wparam, lparam);
  } __except (report_dialog_exception(GetExceptionInformation())) {
    return FALSE;
  }
}

}  // namespace

DialogFlowDependencies& dialog_flow_dependencies() noexcept {
  return current_dependencies;
}

void reset_dialog_flow_dependencies() noexcept {
  current_dependencies = {
      &default_container_extent,
      &fill_u32,
      &default_initialize_modules,
      &initialize_action_record,
      &default_initialize_window,
      &choose_load_state_with_status,
      &default_open_kankyou,
      &default_check_selection,
      &default_show_error,
      &hide_auxiliary_windows,
      &reset_game_status,
  };
}

DialogFlowState& dialog_flow_state() noexcept {
  return current_state;
}

std::int32_t& dialog_flow_status() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::int32_t*>(kNativeDialogStatus);
  }
  return current_state.status_run_start_dialog_flow;
}

std::uint32_t& dialog_flow_selected_option() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeSelectedOption);
  }
  return current_state.selected_option;
}

std::uint32_t& dialog_flow_save_marker() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeSaveMarker);
  }
  return current_state.save_marker;
}

std::uint32_t& dialog_flow_end_marker() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeEndMarker);
  }
  return current_state.end_marker;
}

std::uint32_t& dialog_flow_container_result() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeContainerResult);
  }
  return current_state.container_result;
}

void choose_load_state_with_status() noexcept {
  (void)load_state_dialog();
}

void* start_dialog_window_procedure() noexcept {
  return reinterpret_cast<void*>(&readable_selection_window_procedure);
}

std::int32_t __cdecl run_start_dialog_flow() noexcept {
  const auto& dependencies = current_dependencies;

  dialog_flow_status() = 0xff;
  dialog_flow_container_result() = dependencies.container_extent(
      reinterpret_cast<void*>(kContainerObject), nullptr, 0, 0, 4);
  if (native_image_is_mapped()) {
    *reinterpret_cast<std::uint32_t*>(kLoadedDataBuffer) =
        dialog_flow_container_result();
  }
  dependencies.fill_bytes(
      reinterpret_cast<std::uint8_t*>(kClearBytes), 0x16, 0);
  dependencies.initialize_modules();
  dependencies.initialize_action_record(
      reinterpret_cast<void*>(kActionRecord));
  dependencies.initialize_window(
      reinterpret_cast<void*>(kWindowState), nullptr, 0x12);

  for (;;) {
    if (readable_runtime_trace_enabled() ||
        readable_native_diagnostic_enabled()) {
      std::fprintf(stderr,
                   "dialog-flow start-menu begin selected=%lu status=%08x\n",
                   static_cast<unsigned long>(dialog_flow_selected_option()),
                   static_cast<unsigned int>(dialog_flow_status()));
      std::fflush(stderr);
    }
    const auto entry = dialog_box_param_a_entry();
    if (entry != nullptr) {
      (void)entry(
          dialog_instance(), reinterpret_cast<const char*>(0xc1U),
          dialog_parent(),
          reinterpret_cast<void*>(0x0041c069U), 0);
    }
    if (readable_runtime_trace_enabled() ||
        readable_native_diagnostic_enabled()) {
      std::fprintf(stderr,
                   "dialog-flow start-menu end selected=%lu status=%08x\n",
                   static_cast<unsigned long>(dialog_flow_selected_option()),
                   static_cast<unsigned int>(dialog_flow_status()));
      std::fflush(stderr);
    }

    switch (dialog_flow_selected_option()) {
      case 0:
        dialog_flow_status() = 0;
        break;
      case 1:
        dependencies.choose_new_game();
        break;
      case 2:
        dependencies.open_kankyou();
        break;
      case 3:
        return 0xffff;
      default:
        break;
    }
    if (dialog_flow_status() != 0xff) break;
  }

  if (dependencies.check_selection() == 0) {
    dependencies.show_error(reinterpret_cast<const char*>(kSelectionError));
    dependencies.hide_windows();
    return 0xffff;
  }

  dependencies.reset_status();
  dialog_flow_end_marker() = 0xffff;
  if (readable_runtime_trace_enabled() ||
      readable_native_diagnostic_enabled()) {
    std::fprintf(stderr,
                 "dialog-flow start-menu return status=%08x selected=%lu\n",
                 static_cast<unsigned int>(dialog_flow_status()),
                 static_cast<unsigned long>(dialog_flow_selected_option()));
    std::fflush(stderr);
  }
  return dialog_flow_status();
}

}  // namespace caocao::native
