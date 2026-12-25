#include <caocao/native/process_startup.hpp>

#include <caocao/native/application_runtime.hpp>
#include <caocao/native/environment_argument_table.hpp>
#include <caocao/native/exception_filter.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/native_startup_initializers.hpp>
#include <caocao/native/runtime_message_exit.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/startup_command_line.hpp>
#include <caocao/native/startup_environment_strings.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/startup_io_handles.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kHeapInitializationMessage = 0x1cU;
constexpr std::uint32_t kCommandLineFailureResult = 0xffffffffU;
constexpr std::uint32_t kUseShowWindow = 1U;
constexpr std::uint32_t kDefaultShowCommand = 10U;

ProcessVersionSnapshot version_globals{};
char* command_line_global = nullptr;
#pragma warning(push)
#pragma warning(disable : 4996)
std::uint32_t __stdcall system_get_version() noexcept {
  return ::GetVersion();
}
#pragma warning(pop)

char* __stdcall system_get_command_line() noexcept {
  return ::GetCommandLineA();
}

void __stdcall system_get_startup_information(
    ProcessStartupInformation* information) noexcept {
  ::GetStartupInfoA(reinterpret_cast<STARTUPINFOA*>(information));
}

void* __stdcall system_get_module(const char* name) noexcept {
  return ::GetModuleHandleA(name);
}

void __cdecl invoke_default_startup_initializers() noexcept {
  auto table = make_native_startup_initializer_table();
  invoke_startup_initializers(table);
}

const ProcessStartupDependencies kDefaultDependencies = {
    &system_get_version,
    &system_get_command_line,
    &system_get_startup_information,
    &system_get_module,
    &initialize_startup_heap,
    &terminate_with_system_message,
    &initialize_startup_io_handles,
    &initialize_default_code_page,
    &convert_startup_environment_strings,
    &exit_dispatch_run_slot_1,
    &initialize_startup_command_line,
    &build_environment_argument_table,
    &invoke_default_startup_initializers,
    &font_attribute_test,
    &run_game_application,
    &exit_dispatch_run_slot_2,
};

ProcessStartupDependencies dependencies = kDefaultDependencies;

void cache_version(std::uint32_t version) noexcept {
  version_globals.minor_version = (version >> 8U) & 0xffU;
  version_globals.major_version = version & 0xffU;
  version_globals.combined_version =
      version_globals.major_version * 0x100U + version_globals.minor_version;
  version_globals.build_number = version >> 16U;
}

char* skip_program_name(char* command) noexcept {
  auto* cursor = command;
  if (*cursor == '"') {
    ++cursor;
    while (*cursor != '"' && *cursor != '\0') {
      if (dependencies.test_lead_byte(
              static_cast<std::uint8_t>(*cursor), 0U, 4U)) {
        ++cursor;
      }
      ++cursor;
    }
    if (*cursor == '"') ++cursor;
  } else {
    while (static_cast<std::uint8_t>(*cursor) > 0x20U) ++cursor;
  }

  while (*cursor != '\0' &&
         static_cast<std::uint8_t>(*cursor) <= 0x20U) {
    ++cursor;
  }
  return cursor;
}

std::uint32_t run_process_startup_body() noexcept {
  auto& hooks = dependencies;
  cache_version(hooks.get_windows_version());

  if (hooks.initialize_heap() == 0U) {
    hooks.report_runtime_message(kHeapInitializationMessage);
  }
  hooks.initialize_io_handles();
  hooks.initialize_code_page();

  command_line_global = hooks.get_command_line();
  if (command_line_global != nullptr) {
    set_startup_command_line(command_line_global);
  }
  char* const environment = hooks.convert_environment_strings();
  set_environment_string_block(environment);

  if (environment == nullptr || command_line_global == nullptr) {
    (void)hooks.exit_with_status(kCommandLineFailureResult);
  }

  hooks.initialize_command_line();
  hooks.build_environment_table();
  hooks.initialize_application();

  char* const command_tail = skip_program_name(command_line_global);
  ProcessStartupInformation information;
  information.flags = 0U;
  hooks.get_startup_information(&information);
  const std::uint32_t show_command = (information.flags & kUseShowWindow) != 0U
      ? static_cast<std::uint32_t>(information.show_window)
      : kDefaultShowCommand;

  void* const module = hooks.get_module(nullptr);
  set_program_instance_handle(static_cast<std::uintptr_t>(
      reinterpret_cast<std::uintptr_t>(module)));
  const auto application_result = hooks.run_application(
      module, 0U, static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(command_tail)), show_command);
  return hooks.exit_with_status(application_result);
}

}  // namespace

ProcessStartupDependencies& process_startup_dependencies() noexcept {
  return dependencies;
}

void reset_process_startup_dependencies() noexcept {
  version_globals = {};
  command_line_global = nullptr;
  dependencies = kDefaultDependencies;
}

ProcessVersionSnapshot process_version_snapshot() noexcept {
  return version_globals;
}

char* process_command_line() noexcept {
  return command_line_global;
}

std::uint32_t __cdecl run_process_startup() noexcept {
  __try {
    return run_process_startup_body();
  } __except (filter_structured_exception(
      GetExceptionCode(), GetExceptionInformation())) {
    return dependencies.exit_after_exception(GetExceptionCode());
  }
}

}  // namespace caocao::native
