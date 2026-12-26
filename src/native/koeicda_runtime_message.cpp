#include <caocao/native/koeicda_runtime_message.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/koeicda_message_box.hpp>
#include <caocao/native/koeicda_runtime.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstring>
#include <string>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kStandardErrorSelector = 0xfffffff4U;
constexpr std::uint32_t kMessageBoxType = 0x12010U;
constexpr std::uint32_t kMaximumPath = 0x104U;
constexpr std::size_t kPathTruncationThreshold = 0x3cU;
constexpr std::uintptr_t kNativeShutdownModePreferredAddress = 0x10008914U;
constexpr std::uintptr_t kNativeDiagnosticModePreferredAddress = 0x10008918U;
constexpr char kProgramUnknown[] = "<program name unknown>";
constexpr char kMessagePrefix[] = "Runtime Error!\n\nProgram: ";
constexpr char kMessageSeparator[] = "\n\n";
constexpr char kMessageCaption[] = "Microsoft Visual C++ Runtime Library";
constexpr char kTruncationMarker[] = "...";

struct RuntimeMessage {
  std::uint32_t identifier;
  const char* text;
};

constexpr std::array<RuntimeMessage, 19> kRuntimeMessages = {{
    {0x02U, "R6002\r\n- floating point not loaded\r\n"},
    {0x08U, "R6008\r\n- not enough space for arguments\r\n"},
    {0x09U, "R6009\r\n- not enough space for environment\r\n"},
    {0x0aU,
     "\r\nThis application has requested the Runtime to terminate it in an "
     "unusual way.\nPlease contact the application's support team for more "
     "information.\r\n"},
    {0x10U, "R6016\r\n- not enough space for thread data\r\n"},
    {0x11U, "R6017\r\n- unexpected multithread lock error\r\n"},
    {0x12U, "R6018\r\n- unexpected heap error\r\n"},
    {0x13U, "R6019\r\n- unable to open console device\r\n"},
    {0x18U, "R6024\r\n- not enough space for _onexit/atexit table\r\n"},
    {0x19U, "R6025\r\n- pure virtual function call\r\n"},
    {0x1aU, "R6026\r\n- not enough space for stdio initialization\r\n"},
    {0x1bU, "R6027\r\n- not enough space for lowio initialization\r\n"},
    {0x1cU, "R6028\r\n- unable to initialize heap\r\n"},
    {0x1dU,
     "R6029\r\n- This application cannot run using the active version of the "
     "Microsoft .NET Runtime\nPlease contact the application's support team "
     "for more information.\r\n"},
    {0x78U, "DOMAIN error\r\n"},
    {0x79U, "SING error\r\n"},
    {0x7aU, "TLOSS error\r\n"},
    {0xfcU, "\r\n"},
    {0xffU, "runtime error "},
}};

std::uint32_t shutdown_mode_storage = 0U;
std::uint32_t diagnostic_mode_storage = 0U;

std::uint32_t& shutdown_mode_value(std::uint32_t* configured) noexcept {
  if (configured == &shutdown_mode_storage && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(kNativeShutdownModePreferredAddress));
  }
  return *configured;
}

std::uint32_t& diagnostic_mode_value(std::uint32_t* configured) noexcept {
  if (configured == &diagnostic_mode_storage && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(kNativeDiagnosticModePreferredAddress));
  }
  return *configured;
}

std::uint32_t __stdcall default_get_standard_handle(
    std::uint32_t selector) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      ::GetStdHandle(static_cast<DWORD>(selector))));
}

std::int32_t __stdcall default_write_file(
    std::uint32_t handle, const char* bytes, std::uint32_t count,
    std::uint32_t* written, void* overlapped) noexcept {
  DWORD native_written = 0U;
  const auto result = ::WriteFile(
      reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(handle)), bytes,
      count, &native_written, static_cast<LPOVERLAPPED>(overlapped));
  if (written != nullptr) *written = native_written;
  return result;
}

std::uint32_t __stdcall default_get_module_file_name(
    std::uint32_t module, char* path, std::uint32_t capacity) noexcept {
  return ::GetModuleFileNameA(
      reinterpret_cast<HMODULE>(static_cast<std::uintptr_t>(module)), path,
      capacity);
}

std::int32_t __cdecl default_message_box(
    const char* text, const char* caption, std::uint32_t type) noexcept {
  const auto& state = koeicda_runtime_dependencies().heap_state;
  return show_koeicda_crt_message_box(
      text, caption, type, state.type, state.version);
}

const KoeicdaRuntimeMessageDependencies kDefaultDependencies = {
    &shutdown_mode_storage,
    &diagnostic_mode_storage,
    &default_get_standard_handle,
    &default_write_file,
    &default_get_module_file_name,
    &default_message_box,
};

KoeicdaRuntimeMessageDependencies dependencies = kDefaultDependencies;

const RuntimeMessage* find_message(std::uint32_t identifier) noexcept {
  for (const auto& message : kRuntimeMessages) {
    if (message.identifier == identifier) return &message;
  }
  return nullptr;
}

void write_diagnostic(const RuntimeMessage& message) noexcept {
  auto& hooks = dependencies;
  const auto handle = hooks.get_standard_handle(kStandardErrorSelector);
  const auto length = static_cast<std::uint32_t>(std::strlen(message.text));
  std::uint32_t written = 0U;
  (void)hooks.write_file(
      handle, message.text, length, &written, nullptr);
}

void show_diagnostic(const RuntimeMessage& message) noexcept {
  auto& hooks = dependencies;
  std::array<char, kMaximumPath> path{};
  const auto path_length = hooks.get_module_file_name(
      0U, path.data(), static_cast<std::uint32_t>(path.size()));
  std::size_t path_start = 0U;
  if (path_length == 0U) {
    std::memcpy(path.data(), kProgramUnknown, sizeof(kProgramUnknown));
  } else {
    const auto length = std::strlen(path.data());
    if (length + 1U > kPathTruncationThreshold) {
      path_start = length - (kPathTruncationThreshold - 1U);
      std::memcpy(path.data() + path_start, kTruncationMarker,
                  sizeof(kTruncationMarker) - 1U);
    }
  }

  std::string text;
  const auto* displayed_path = path.data() + path_start;
  text.reserve(std::strlen(kMessagePrefix) + std::strlen(displayed_path) +
               std::strlen(kMessageSeparator) + std::strlen(message.text));
  text.append(kMessagePrefix);
  text.append(displayed_path);
  text.append(kMessageSeparator);
  text.append(message.text);
  (void)hooks.message_box(text.c_str(), kMessageCaption, kMessageBoxType);
}

}  // namespace

KoeicdaRuntimeMessageDependencies&
koeicda_runtime_message_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_runtime_message_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    shutdown_mode_storage = 0U;
    diagnostic_mode_storage = 0U;
  }
  dependencies = kDefaultDependencies;
}

void __cdecl write_koeicda_runtime_message(
    std::uint32_t identifier) noexcept {
  const auto* message = find_message(identifier);
  if (message == nullptr) return;

  auto& hooks = dependencies;
  const auto shutdown_mode = shutdown_mode_value(hooks.shutdown_mode);
  const auto diagnostic_mode = diagnostic_mode_value(hooks.diagnostic_mode);
  if (shutdown_mode == 1U ||
      (shutdown_mode == 0U && diagnostic_mode == 1U)) {
    write_diagnostic(*message);
  } else if (identifier != 0xfcU) {
    show_diagnostic(*message);
  }
}

}  // namespace caocao::native
