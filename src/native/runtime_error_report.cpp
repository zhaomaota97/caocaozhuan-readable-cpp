#include <caocao/native/runtime_error_report.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/owner_message_box.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kInvalidHandle = 0xffffffffU;
constexpr std::uint32_t kStandardErrorSelector = 0xfffffff4U;
constexpr std::uint32_t kMessageBoxType = 0x12010U;
constexpr std::size_t kRuntimeBufferSize = 0x1a8U;
constexpr std::size_t kMessageOffset = 0x14U;
constexpr std::size_t kProgramPathOffset = 0xb4U;
constexpr std::size_t kMaximumPath = 0x104U;
constexpr std::uintptr_t kNativeShutdownMode = 0x004BCCA0U;
constexpr std::uintptr_t kNativeDiagnosticMode = 0x0048F324U;

struct RuntimeErrorText {
  std::uint32_t identifier;
  const char* text;
};

constexpr std::array<RuntimeErrorText, 18> kRuntimeErrorTexts = {{
    {0x02U, "R6002|- floating point not loaded|"},
    {0x08U, "R6008|- not enough space for arguments|"},
    {0x09U, "R6009|- not enough space for environment|"},
    {0x0aU, "|abnormal program termination|"},
    {0x10U, "R6016|- not enough space for thread data|"},
    {0x11U, "R6017|- unexpected multithread lock error|"},
    {0x12U, "R6018|- unexpected heap error|"},
    {0x13U, "R6019|- unable to open console device|"},
    {0x18U, "R6024|- not enough space for _onexit/atexit table|"},
    {0x19U, "R6025|- pure virtual function call|"},
    {0x1aU, "R6026|- not enough space for stdio initialization|"},
    {0x1bU, "R6027|- not enough space for lowio initialization|"},
    {0x1cU, "R6028|- unable to initialize heap|"},
    {0x78U, "DOMAIN error|"},
    {0x79U, "SING error|"},
    {0x7aU, "TLOSS error|"},
    {0xfcU, "|"},
    {0xffU, "runtime error "},
}};

constexpr char kProgramUnknown[] = "<program name unknown>";
constexpr char kMessagePrefix[] = "Runtime Error!~~Program: ";
constexpr char kMessageSeparator[] = "~~";
constexpr char kMessageCaption[] = "Microsoft Visual C++ Runtime Library";
constexpr char kTruncationMarker[] = "...";

std::uint32_t shutdown_mode_storage = 0U;
std::uint32_t diagnostic_mode_storage = 2U;

std::uint32_t& runtime_mode_storage(
    std::uint32_t* configured, std::uint32_t* fallback,
    std::uintptr_t native_address) noexcept {
  if (configured == fallback && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(native_address);
  }
  return *configured;
}

std::uint32_t& shutdown_mode_value(
    std::uint32_t* configured) noexcept {
  return runtime_mode_storage(
      configured, &shutdown_mode_storage, kNativeShutdownMode);
}

std::uint32_t& diagnostic_mode_value(
    std::uint32_t* configured) noexcept {
  return runtime_mode_storage(
      configured, &diagnostic_mode_storage, kNativeDiagnosticMode);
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
  return show_owner_relative_message_box(text, caption, type);
}

const StartupIoHandle* default_standard_error_entry() noexcept {
  return startup_io_handle(2U);
}

const RuntimeErrorReportDependencies kDefaultDependencies = {
    &shutdown_mode_storage,
    &diagnostic_mode_storage,
    &default_get_standard_handle,
    &default_write_file,
    &default_get_module_file_name,
    &default_message_box,
    &default_standard_error_entry,
};

RuntimeErrorReportDependencies dependencies = kDefaultDependencies;

const RuntimeErrorText* find_runtime_error_text(
    std::uint32_t identifier) noexcept {
  for (const auto& entry : kRuntimeErrorTexts) {
    if (entry.identifier == identifier) return &entry;
  }
  return nullptr;
}

void append_error_text(char* output, std::size_t capacity,
                       std::size_t& offset, const char* source) noexcept {
  for (; *source != '\0' && offset + 1U < capacity; ++source) {
    if (*source == '|') {
      if (offset + 2U >= capacity) break;
      output[offset++] = '\r';
      output[offset++] = '\n';
    } else if (*source == '~') {
      output[offset++] = '\n';
    } else {
      output[offset++] = *source;
    }
  }
  output[offset] = '\0';
}

void append_bytes(char* output, std::size_t capacity, std::size_t& offset,
                  const char* source, std::size_t count) noexcept {
  if (offset + count > capacity) {
    count = offset < capacity ? capacity - offset : 0U;
  }
  std::memmove(output + offset, source, count);
  offset += count;
  if (offset < capacity) output[offset] = '\0';
}

void write_standard_error(const RuntimeErrorText& error) noexcept {
  auto& hooks = dependencies;
  auto* error_entry = hooks.standard_error_entry();
  std::uint32_t handle = error_entry != nullptr
      ? error_entry->handle
      : kInvalidHandle;
  if (handle == kInvalidHandle) {
    handle = hooks.get_standard_handle(kStandardErrorSelector);
  }
  std::array<char, 128> text{};
  std::size_t length = 0U;
  append_error_text(text.data(), text.size(), length, error.text);
  std::uint32_t written = 0U;
  (void)hooks.write_file(handle, text.data(),
                         static_cast<std::uint32_t>(length), &written, nullptr);
}

void show_standard_error(const RuntimeErrorText& error) noexcept {
  auto& hooks = dependencies;
  std::array<char, kRuntimeBufferSize> buffer{};
  auto* path = buffer.data() + kProgramPathOffset;

  const auto path_length = hooks.get_module_file_name(
      0U, path, static_cast<std::uint32_t>(kMaximumPath));
  if (path_length == 0U) {
    std::memcpy(path, kProgramUnknown, sizeof(kProgramUnknown));
  } else {
    const auto length = std::strlen(path);
    if (length + 1U > 0x3cU) {
      std::memcpy(path, kTruncationMarker, sizeof(kTruncationMarker) - 1U);
      path[0x3bU] = '\0';
    }
  }

  auto* message = buffer.data() + kMessageOffset;
  const auto capacity = buffer.size() - kMessageOffset;
  std::size_t offset = 0U;
  append_error_text(message, capacity, offset, kMessagePrefix);
  append_bytes(message, capacity, offset, path, std::strlen(path));
  append_error_text(message, capacity, offset, kMessageSeparator);
  append_error_text(message, capacity, offset, error.text);

  (void)hooks.message_box(message, kMessageCaption, kMessageBoxType);
}

}  // namespace

RuntimeErrorReportDependencies& runtime_error_report_dependencies() noexcept {
  return dependencies;
}

void reset_runtime_error_report_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    shutdown_mode_storage = 0U;
    diagnostic_mode_storage = 2U;
  }
  dependencies = kDefaultDependencies;
}

void __cdecl report_runtime_error(std::uint32_t identifier) noexcept {
  const auto* error = find_runtime_error_text(identifier);
  if (error == nullptr) return;

  auto& hooks = dependencies;
  const auto shutdown_mode = shutdown_mode_value(hooks.shutdown_mode);
  const auto diagnostic_mode = diagnostic_mode_value(hooks.diagnostic_mode);
  if (shutdown_mode == 1U ||
      (shutdown_mode == 0U && diagnostic_mode == 1U)) {
    write_standard_error(*error);
  } else if (identifier != 0xfcU) {
    show_standard_error(*error);
  }
}

}  // namespace caocao::native
