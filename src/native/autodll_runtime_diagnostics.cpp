#include <caocao/native/autodll_runtime_diagnostics.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_crt_startup.hpp>
#include <caocao/native/autodll_thread_record.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdio>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kMessageBoxType = 0x12010U;
constexpr std::uint32_t kSecurityExitCode = 3U;
constexpr std::uint32_t kStandardErrorSelector = 0xfffffff4U;
constexpr std::size_t kMaximumPath = 0x104U;
constexpr std::size_t kRuntimePathLimit = 0x3cU;
constexpr std::size_t kSecurityPathLimit = 0x3cU;
constexpr std::size_t kRuntimeDisplayedTail = 0x3bU;
constexpr std::size_t kSecurityDisplayedTail = 0x31U;
constexpr std::size_t kRuntimeMessageCapacity = 0x1000U;
constexpr std::uint32_t kFloatingPointSelector = 8U;

constexpr std::uintptr_t kNativeShutdownModePreferredAddress = 0x1000A12CU;
constexpr std::uintptr_t kNativeDiagnosticModePreferredAddress = 0x1000A130U;
constexpr std::uintptr_t kNativeHeapTypePreferredAddress = 0x1000A138U;
constexpr std::uintptr_t kNativeRuntimeVersionPreferredAddress = 0x1000A144U;
constexpr std::uintptr_t kNativeCachedMessageBoxPreferredAddress = 0x1000A45CU;
constexpr std::uintptr_t kNativeCachedGetActiveWindowPreferredAddress = 0x1000A460U;
constexpr std::uintptr_t kNativeCachedGetLastActivePopupPreferredAddress = 0x1000A464U;
constexpr std::uintptr_t kNativeCachedGetWindowStationPreferredAddress = 0x1000A468U;
constexpr std::uintptr_t kNativeCachedGetUserObjectInformationPreferredAddress = 0x1000A46CU;
constexpr std::uintptr_t kNativeSecurityHandlerPreferredAddress = 0x1000A4ECU;
constexpr std::uintptr_t kNativeRegisteredRecordCountPreferredAddress = 0x10009124U;
constexpr std::uintptr_t kNativeFloatingClearFirstPreferredAddress = 0x10009118U;
constexpr std::uintptr_t kNativeFloatingClearCountPreferredAddress = 0x1000911CU;
constexpr char kRuntimeCaption[] = "Microsoft Visual C++ Runtime Library";
constexpr char kRuntimePrefix[] = "Runtime Error!\n\nProgram: ";
constexpr char kRuntimeSeparator[] = "\n\n";
constexpr char kProgramUnknown[] = "<program name unknown>";
constexpr char kTruncationMarker[] = "...";
constexpr char kBufferOverrunHeading[] = "Buffer overrun detected!";
constexpr char kBufferOverrunBody[] =
    "A buffer overrun has been detected which has corrupted the program's\n"
    "internal state.  The program cannot safely continue execution and must\n"
    "now be terminated.\n";
constexpr char kUnknownSecurityHeading[] =
    "Unknown security failure detected!";
constexpr char kUnknownSecurityBody[] =
    "A security error of unknown cause has been detected which has\n"
    "corrupted the program's internal state.  The program cannot safely\n"
    "continue execution and must now be terminated.\n";
constexpr char kSecurityProgramPrefix[] = "Program: ";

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

AutoDllRuntimeDiagnosticsState default_state = {
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 10U, 3U, 7U,
};

bool uses_native_state(AutoDllRuntimeDiagnosticsState* state) noexcept {
  return state == &default_state && native_image_is_mapped();
}

template <typename T>
T& state_value(AutoDllRuntimeDiagnosticsState* state,
               T AutoDllRuntimeDiagnosticsState::*member,
               std::uintptr_t native_address) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<T*>(native_address)
             : state->*member;
}

std::uint32_t& shutdown_mode_value(
    AutoDllRuntimeDiagnosticsState* state) noexcept {
  return state_value(&*state, &AutoDllRuntimeDiagnosticsState::shutdown_mode,
                     autodll_native_address(kNativeShutdownModePreferredAddress));
}

std::uint32_t& diagnostic_mode_value(
    AutoDllRuntimeDiagnosticsState* state) noexcept {
  return state_value(&*state, &AutoDllRuntimeDiagnosticsState::diagnostic_mode,
                     autodll_native_address(kNativeDiagnosticModePreferredAddress));
}

std::uint32_t& heap_type_value(
    AutoDllRuntimeDiagnosticsState* state) noexcept {
  if (state == &default_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<std::uint32_t*>(
          autodll_native_address(kNativeHeapTypePreferredAddress));
    }
    return autodll_platform_type_fallback();
  }
  return state->heap_type;
}

std::uint32_t& runtime_version_value(
    AutoDllRuntimeDiagnosticsState* state) noexcept {
  if (state == &default_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<std::uint32_t*>(
          autodll_native_address(kNativeRuntimeVersionPreferredAddress));
    }
    return autodll_runtime_version_fallback();
  }
  return state->runtime_version;
}

std::uintptr_t& cached_message_box_value(
    AutoDllRuntimeDiagnosticsState* state) noexcept {
  return state_value(
      &*state, &AutoDllRuntimeDiagnosticsState::cached_message_box,
      autodll_native_address(kNativeCachedMessageBoxPreferredAddress));
}

std::uintptr_t& cached_get_active_window_value(
    AutoDllRuntimeDiagnosticsState* state) noexcept {
  return state_value(
      &*state, &AutoDllRuntimeDiagnosticsState::cached_get_active_window,
      autodll_native_address(kNativeCachedGetActiveWindowPreferredAddress));
}

std::uintptr_t& cached_get_last_active_popup_value(
    AutoDllRuntimeDiagnosticsState* state) noexcept {
  return state_value(
      &*state,
      &AutoDllRuntimeDiagnosticsState::cached_get_last_active_popup,
      autodll_native_address(kNativeCachedGetLastActivePopupPreferredAddress));
}

std::uintptr_t& cached_get_window_station_value(
    AutoDllRuntimeDiagnosticsState* state) noexcept {
  return state_value(
      &*state,
      &AutoDllRuntimeDiagnosticsState::cached_get_process_window_station,
      autodll_native_address(kNativeCachedGetWindowStationPreferredAddress));
}

std::uintptr_t& cached_get_user_object_information_value(
    AutoDllRuntimeDiagnosticsState* state) noexcept {
  return state_value(
      &*state,
      &AutoDllRuntimeDiagnosticsState::cached_get_user_object_information,
      autodll_native_address(kNativeCachedGetUserObjectInformationPreferredAddress));
}

std::uintptr_t& security_handler_value(
    AutoDllRuntimeDiagnosticsState* state) noexcept {
  return state_value(&*state,
                     &AutoDllRuntimeDiagnosticsState::security_handler,
                     autodll_native_address(kNativeSecurityHandlerPreferredAddress));
}

std::uint32_t& registered_record_count_value(
    AutoDllRuntimeDiagnosticsState* state) noexcept {
  return state_value(
      &*state, &AutoDllRuntimeDiagnosticsState::registered_record_count,
      autodll_native_address(kNativeRegisteredRecordCountPreferredAddress));
}

std::uint32_t& floating_clear_first_value(
    AutoDllRuntimeDiagnosticsState* state) noexcept {
  return state_value(&*state,
                     &AutoDllRuntimeDiagnosticsState::floating_clear_first,
                     autodll_native_address(kNativeFloatingClearFirstPreferredAddress));
}

std::uint32_t& floating_clear_count_value(
    AutoDllRuntimeDiagnosticsState* state) noexcept {
  return state_value(&*state,
                     &AutoDllRuntimeDiagnosticsState::floating_clear_count,
                     autodll_native_address(kNativeFloatingClearCountPreferredAddress));
}

std::uintptr_t __stdcall system_load_library(const char* path) noexcept {
  return reinterpret_cast<std::uintptr_t>(::LoadLibraryA(path));
}

std::uintptr_t __stdcall system_get_proc_address(
    std::uintptr_t module, const char* name) noexcept {
  return reinterpret_cast<std::uintptr_t>(::GetProcAddress(
      reinterpret_cast<HMODULE>(module), name));
}

std::uintptr_t __stdcall dispatch_get_active_window(
    std::uintptr_t function) noexcept {
  using Entry = std::uintptr_t(__stdcall*)() noexcept;
  return reinterpret_cast<Entry>(function)();
}

std::uintptr_t __stdcall dispatch_get_last_active_popup(
    std::uintptr_t function, std::uintptr_t owner) noexcept {
  using Entry = std::uintptr_t(__stdcall*)(std::uintptr_t) noexcept;
  return reinterpret_cast<Entry>(function)(owner);
}

std::uintptr_t __stdcall dispatch_get_process_window_station(
    std::uintptr_t function) noexcept {
  using Entry = std::uintptr_t(__stdcall*)() noexcept;
  return reinterpret_cast<Entry>(function)();
}

int __stdcall dispatch_get_user_object_information(
    std::uintptr_t function, std::uintptr_t object, int information_class,
    void* information, std::uint32_t length,
    std::uint32_t* needed) noexcept {
  using Entry = int(__stdcall*)(std::uintptr_t, int, void*, std::uint32_t,
                                std::uint32_t*) noexcept;
  return reinterpret_cast<Entry>(function)(
      object, information_class, information, length, needed);
}

std::int32_t __stdcall dispatch_message_box(
    std::uintptr_t function, std::uintptr_t owner, const char* text,
    const char* caption, std::uint32_t type) noexcept {
  using Entry = std::int32_t(__stdcall*)(
      std::uintptr_t, const char*, const char*, std::uint32_t) noexcept;
  return reinterpret_cast<Entry>(function)(owner, text, caption, type);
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
  return show_autodll_crt_message_box(text, caption, type);
}

void __cdecl default_exit_process(std::uint32_t code) noexcept {
  ::ExitProcess(code);
}

AutoDllRuntimeThreadRecord* __cdecl default_get_thread_record() noexcept {
  auto* const record = get_or_create_autodll_thread_record();
  return reinterpret_cast<AutoDllRuntimeThreadRecord*>(record);
}

std::int32_t __stdcall default_unhandled_exception_filter(
    void* exception_pointers) noexcept {
  return ::UnhandledExceptionFilter(
      static_cast<LPEXCEPTION_POINTERS>(exception_pointers));
}

const AutoDllRuntimeDiagnosticsDependencies kDefaultDependencies = {
    &default_state,
    &system_load_library,
    &system_get_proc_address,
    &dispatch_get_active_window,
    &dispatch_get_last_active_popup,
    &dispatch_get_process_window_station,
    &dispatch_get_user_object_information,
    &dispatch_message_box,
    &default_get_standard_handle,
    &default_write_file,
    &default_get_module_file_name,
    &default_message_box,
    &default_exit_process,
    &default_get_thread_record,
    &default_unhandled_exception_filter,
};

AutoDllRuntimeDiagnosticsDependencies dependencies = kDefaultDependencies;

struct UserObjectFlags {
  std::int32_t inherit;
  std::int32_t reserved;
  std::uint32_t flags;
};

static_assert(sizeof(UserObjectFlags) == 0x0cU);

const RuntimeMessage* find_runtime_message(
    std::uint32_t identifier) noexcept {
  for (const auto& message : kRuntimeMessages) {
    if (message.identifier == identifier) return &message;
  }
  return nullptr;
}

char* copy_string(char* destination, const char* source) noexcept {
  char* const result = destination;
  while ((*destination++ = *source++) != '\0') {
  }
  return result;
}

char* append_string(char* destination, const char* source) noexcept {
  char* const result = destination;
  while (*destination != '\0') ++destination;
  copy_string(destination, source);
  return result;
}

void write_runtime_diagnostic(const RuntimeMessage& message) noexcept {
  auto& hooks = dependencies;
  const auto handle = hooks.get_standard_handle(kStandardErrorSelector);
  const auto length = static_cast<std::uint32_t>(std::strlen(message.text));
  std::uint32_t written = 0U;
  (void)hooks.write_file(handle, message.text, length, &written, nullptr);
}

void show_runtime_diagnostic(const RuntimeMessage& message) noexcept {
  auto& hooks = dependencies;
  std::array<char, kMaximumPath> path{};
  const auto path_length = hooks.get_module_file_name(
      0U, path.data(), static_cast<std::uint32_t>(path.size()));
  if (path_length == 0U) copy_string(path.data(), kProgramUnknown);

  char* displayed_path = path.data();
  const auto length = std::strlen(displayed_path);
  if (length + 1U > kRuntimePathLimit) {
    displayed_path = path.data() + length - kRuntimeDisplayedTail;
    std::memcpy(displayed_path, kTruncationMarker,
                sizeof(kTruncationMarker) - 1U);
  }

  std::array<char, kRuntimeMessageCapacity> text{};
  (void)std::snprintf(
      text.data(), text.size(), "%s%s%s%s", kRuntimePrefix, displayed_path,
      kRuntimeSeparator, message.text);
  (void)show_autodll_crt_message_box(
      text.data(), kRuntimeCaption, kMessageBoxType);
}

void invoke_one_argument_handler(
    std::uintptr_t handler, std::uint32_t selector) noexcept {
  using Handler = std::uint32_t(__cdecl*)(std::uint32_t);
  (void)reinterpret_cast<Handler>(handler)(selector);
}

void invoke_context_handler(
    std::uintptr_t handler, std::uint32_t selector,
    std::uint32_t exception_value) noexcept {
  using Handler = std::uint32_t(__cdecl*)(std::uint32_t, std::uint32_t);
  (void)reinterpret_cast<Handler>(handler)(selector, exception_value);
}

std::uint32_t map_floating_point_code(
    std::uint32_t exception_code, std::uint32_t current) noexcept {
  switch (exception_code) {
    case 0xc000008eU: return 0x83U;
    case 0xc0000090U: return 0x81U;
    case 0xc0000091U: return 0x84U;
    case 0xc0000093U: return 0x85U;
    case 0xc000008dU: return 0x82U;
    case 0xc000008fU: return 0x86U;
    case 0xc0000092U: return 0x8aU;
    default: return current;
  }
}

void clear_floating_point_payloads(
    AutoDllExceptionRecord* records) noexcept {
  auto& state = *dependencies.state;
  const auto first = floating_clear_first_value(&state);
  const auto end = first + floating_clear_count_value(&state);
  if (static_cast<std::int32_t>(first) >= static_cast<std::int32_t>(end)) {
    return;
  }
  for (std::uint32_t index = first; index != end; ++index) {
    records[index].payload = 0U;
  }
}

}  // namespace

AutoDllRuntimeDiagnosticsDependencies&
autodll_runtime_diagnostics_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_runtime_diagnostics_dependencies() noexcept {
  default_state = {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
                   10U, 3U, 7U};
  dependencies = kDefaultDependencies;
}

std::uint32_t& autodll_shutdown_mode_fallback() noexcept {
  return default_state.shutdown_mode;
}

std::uint32_t& autodll_diagnostic_mode_fallback() noexcept {
  return default_state.diagnostic_mode;
}

std::int32_t __cdecl show_autodll_crt_message_box(
    const char* text, const char* caption, std::uint32_t type) noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;

  if (cached_message_box_value(&state) == 0U) {
    const auto module = hooks.load_library("user32.dll");
    if (module == 0U) return 0;
    cached_message_box_value(&state) =
        hooks.get_proc_address(module, "MessageBoxA");
    if (cached_message_box_value(&state) == 0U) return 0;
    cached_get_active_window_value(&state) =
        hooks.get_proc_address(module, "GetActiveWindow");
    cached_get_last_active_popup_value(&state) =
        hooks.get_proc_address(module, "GetLastActivePopup");
    if (heap_type_value(&state) == 2U) {
      cached_get_user_object_information_value(&state) =
          hooks.get_proc_address(module, "GetUserObjectInformationA");
      if (cached_get_user_object_information_value(&state) != 0U) {
        cached_get_window_station_value(&state) =
            hooks.get_proc_address(module, "GetProcessWindowStation");
      }
    }
  }

  std::uintptr_t owner = 0U;
  bool use_owner = true;
  if (cached_get_user_object_information_value(&state) != 0U) {
    const auto station = hooks.get_process_window_station(
        cached_get_window_station_value(&state));
    if (station != 0U) {
      UserObjectFlags flags{0, 0, 0};
      std::uint32_t needed = 0U;
      use_owner = hooks.get_user_object_information(
                      cached_get_user_object_information_value(&state),
                      station, 1,
                      &flags, sizeof(flags), &needed) != 0 &&
                  (flags.flags & 1U) != 0U;
    } else {
      use_owner = false;
    }
  }

  if (use_owner) {
    if (cached_get_active_window_value(&state) != 0U) {
      owner = hooks.get_active_window(
          cached_get_active_window_value(&state));
      if (owner != 0U &&
          cached_get_last_active_popup_value(&state) != 0U) {
        owner = hooks.get_last_active_popup(
            cached_get_last_active_popup_value(&state), owner);
      }
    }
  } else {
    type |= runtime_version_value(&state) < 4U ? 0x00040000U : 0x00200000U;
  }

  return hooks.message_box_dispatch(
      cached_message_box_value(&state), owner, text, caption, type);
}

void __cdecl write_autodll_runtime_message(
    std::uint32_t identifier) noexcept {
  const auto* message = find_runtime_message(identifier);
  if (message == nullptr) return;

  auto& state = *dependencies.state;
  if (shutdown_mode_value(&state) == 1U ||
      (shutdown_mode_value(&state) == 0U &&
       diagnostic_mode_value(&state) == 1U)) {
    write_runtime_diagnostic(*message);
  } else if (identifier != 0xfcU) {
    show_runtime_diagnostic(*message);
  }
}

void __cdecl handle_autodll_security_error(
    std::uint32_t code, std::uint32_t argument) noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  if (security_handler_value(&state) != 0U) {
    using Handler = void(__cdecl*)(std::uint32_t, std::uint32_t);
    reinterpret_cast<Handler>(security_handler_value(&state))(
        code, argument);
    hooks.exit_process(kSecurityExitCode);
    return;
  }

  const bool buffer_overrun = code == 1U;
  const char* const heading =
      buffer_overrun ? kBufferOverrunHeading : kUnknownSecurityHeading;
  const char* const body =
      buffer_overrun ? kBufferOverrunBody : kUnknownSecurityBody;

  std::array<char, kMaximumPath> path{};
  const auto path_length = hooks.get_module_file_name(
      0U, path.data(), static_cast<std::uint32_t>(path.size()));
  if (path_length == 0U) copy_string(path.data(), kProgramUnknown);

  char* displayed_path = path.data();
  const auto length = std::strlen(displayed_path);
  if (length + 0x0bU > kSecurityPathLimit) {
    displayed_path = path.data() + length - kSecurityDisplayedTail;
    std::memcpy(displayed_path, kTruncationMarker,
                sizeof(kTruncationMarker) - 1U);
  }

  std::array<char, 0x400> text{};
  copy_string(text.data(), heading);
  append_string(text.data(), kRuntimeSeparator);
  append_string(text.data(), kSecurityProgramPrefix);
  append_string(text.data(), displayed_path);
  append_string(text.data(), kRuntimeSeparator);
  append_string(text.data(), body);
  (void)show_autodll_crt_message_box(
      text.data(), kRuntimeCaption, kMessageBoxType);
  hooks.exit_process(kSecurityExitCode);
}

std::int32_t __cdecl filter_autodll_structured_exception(
    std::uint32_t exception_code, void* exception_pointers) noexcept {
  auto& hooks = dependencies;
  auto* const thread = hooks.get_thread_record();
  auto* const records = thread->records;
  auto* cursor = records;
  const auto* const end =
      records + registered_record_count_value(hooks.state);

  do {
    if (cursor->primary == exception_code) break;
    ++cursor;
  } while (cursor < end);

  if (cursor >= end || cursor->primary != exception_code) cursor = nullptr;
  if (cursor == nullptr || cursor->payload == 0U) {
    return hooks.unhandled_exception_filter(exception_pointers);
  }

  if (cursor->payload == 5U) {
    cursor->payload = 0U;
    return 1;
  }
  if (cursor->payload == 1U) return -1;

  const auto saved_context = thread->exception_pointers;
  thread->exception_pointers = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(exception_pointers));

  const auto handler = cursor->payload;
  if (cursor->secondary == kFloatingPointSelector) {
    clear_floating_point_payloads(records);
    const auto saved_selector = thread->floating_point_selector;
    const auto mapped =
        map_floating_point_code(cursor->primary, saved_selector);
    thread->floating_point_selector = mapped;
    invoke_context_handler(handler, kFloatingPointSelector, mapped);
    thread->floating_point_selector = saved_selector;
  } else {
    cursor->payload = 0U;
    invoke_one_argument_handler(handler, cursor->secondary);
  }

  thread->exception_pointers = saved_context;
  return -1;
}

void __cdecl initialize_autodll_runtime_checks() noexcept {
}

}  // namespace caocao::native
