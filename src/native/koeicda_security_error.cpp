#include <caocao/native/koeicda_security_error.hpp>

#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_message_box.hpp>
#include <caocao/native/koeicda_runtime.hpp>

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

constexpr std::uint32_t kMessageBoxType = 0x12010U;
constexpr std::uint32_t kExitCode = 3U;
constexpr std::size_t kMaximumPath = 0x104U;
constexpr std::size_t kPathTruncationLimit = 0x3cU;
constexpr std::size_t kDisplayedTailLength = 0x31U;
constexpr std::size_t kMessageCapacity = 0x400U;

constexpr char kBufferOverrunHeading[] = "Buffer overrun detected!";
constexpr char kBufferOverrunBody[] =
    "A buffer overrun has been detected which has corrupted the program's\n"
    "internal state.  The program cannot safely continue execution and must\n"
    "now be terminated.\n";
constexpr char kUnknownHeading[] = "Unknown security failure detected!";
constexpr char kUnknownBody[] =
    "A security error of unknown cause has been detected which has\n"
    "corrupted the program's internal state.  The program cannot safely\n"
    "continue execution and must now be terminated.\n";
constexpr char kProgramUnknown[] = "<program name unknown>";
constexpr char kMessageSeparator[] = "\n\n";
constexpr char kProgramPrefix[] = "Program: ";
constexpr char kMessageCaption[] = "Microsoft Visual C++ Runtime Library";
constexpr char kTruncationMarker[] = "...";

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

void __cdecl default_exit_process(std::uint32_t code) noexcept {
  exit_with_code(static_cast<int>(code));
}

const SecurityErrorDependencies kDefaultDependencies = {
    nullptr,
    &default_get_module_file_name,
    &default_message_box,
    &default_exit_process,
};

SecurityErrorDependencies dependencies = kDefaultDependencies;

void copy_string(char* destination, const char* source) noexcept {
  while ((*destination++ = *source++) != '\0') {
  }
}

char* end_of_string(char* text) noexcept {
  while (*text != '\0') ++text;
  return text;
}

void append_string(char* destination, const char* source) noexcept {
  copy_string(end_of_string(destination), source);
}

}  // namespace

SecurityErrorDependencies& security_error_dependencies() noexcept {
  return dependencies;
}

void reset_security_error_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl handle_security_error(
    std::uint32_t code, std::uint32_t argument) noexcept {
  auto& hooks = dependencies;
  if (hooks.handler != nullptr) {
    hooks.handler(code, argument);
    hooks.exit_process(kExitCode);
    return;
  }

  const bool buffer_overrun = code == 1U;
  const char* const heading =
      buffer_overrun ? kBufferOverrunHeading : kUnknownHeading;
  const char* const body =
      buffer_overrun ? kBufferOverrunBody : kUnknownBody;

  std::array<char, kMaximumPath> path{};
  const auto path_length = hooks.get_module_file_name(
      0U, path.data(), static_cast<std::uint32_t>(path.size()));
  if (path_length == 0U) copy_string(path.data(), kProgramUnknown);

  char* display_path = path.data();
  const auto length = std::strlen(display_path);
  if (length + 0x0bU > kPathTruncationLimit) {
    display_path = path.data() + length - kDisplayedTailLength;
    std::memcpy(display_path, kTruncationMarker,
                sizeof(kTruncationMarker) - 1U);
  }

  std::array<char, kMessageCapacity> message{};
  copy_string(message.data(), heading);
  append_string(message.data(), kMessageSeparator);
  append_string(message.data(), kProgramPrefix);
  append_string(message.data(), display_path);
  append_string(message.data(), kMessageSeparator);
  append_string(message.data(), body);
  (void)hooks.message_box(
      message.data(), kMessageCaption, kMessageBoxType);
  hooks.exit_process(kExitCode);
}

}  // namespace caocao::native
