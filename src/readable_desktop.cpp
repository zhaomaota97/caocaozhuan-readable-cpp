#include <caocao/native/audio_output.hpp>
#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/process_startup.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/startup_command_line.hpp>
#include <caocao/native/window_child_handlers.hpp>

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
           &caocao::native::constant_pointer_invoke_slot_4)},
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
           &caocao::native::constant_pointer_main_slot_4)},
  };
  for (std::size_t index = 0; index < std::size(child_entries); ++index) {
    (void)replace_native_pointer(
        0x004876D0U + index * sizeof(std::uintptr_t),
        child_entries[index].native, child_entries[index].readable);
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
