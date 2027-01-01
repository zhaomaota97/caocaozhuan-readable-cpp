#pragma once

#include <caocao/native/autodll_crt_startup.hpp>
#include <caocao/native/autodll_runtime_diagnostics.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllRuntimeDiagnosticsVector {
  std::string name;
  std::string operations;
  std::string expected;
};

namespace autodll_runtime_diagnostics_test_support {

struct InfoFlags {
  std::int32_t inherit;
  std::int32_t reserved;
  std::uint32_t flags;
};

static_assert(sizeof(InfoFlags) == 0x0cU);

struct Context {
  std::string trace;
  std::string results;
  std::string message;
  std::string path_case;
  std::int32_t message_result = 0;
  std::int32_t write_result = 0;
  std::int32_t info_result = 0;
  std::uint32_t info_flags = 0U;
  std::uint32_t station_result = 0U;
  std::uint32_t active_result = 0U;
  std::uint32_t popup_result = 0U;
  std::int32_t unhandled_result = 0;
  caocao::native::AutoDllRuntimeThreadRecord thread{};
  std::array<caocao::native::AutoDllExceptionRecord, 10> records{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t word(const std::string& text) {
  return text.empty()
      ? 0U
      : static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::string& value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : value) {
    output << std::setw(2) << static_cast<unsigned>(
        static_cast<unsigned char>(byte));
  }
  return output.str();
}

inline std::string hex_text(const char* text) {
  return hex_bytes(text == nullptr ? std::string{} : std::string(text));
}

inline std::vector<AutoDllRuntimeDiagnosticsVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) {
    throw std::runtime_error("cannot open AutoDLL diagnostics vectors");
  }
  std::vector<AutoDllRuntimeDiagnosticsVector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 3> fields;
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    vectors.push_back({fields[0], fields[1], fields[2]});
  }
  return vectors;
}

inline std::vector<std::string> fields(const std::string& operation) {
  std::vector<std::string> result;
  std::stringstream stream(operation);
  std::string field;
  while (std::getline(stream, field, ':')) result.push_back(field);
  return result;
}

inline std::uintptr_t __stdcall load_library(const char* path) noexcept {
  context().trace += std::string("load=") + path + ';';
  return 0U;
}

inline std::uintptr_t __stdcall get_proc_address(
    std::uintptr_t, const char* name) noexcept {
  context().trace += std::string("proc=") + name + ';';
  return 0U;
}

inline std::uintptr_t __stdcall active_window(std::uintptr_t) noexcept {
  context().trace += "active;";
  return context().active_result;
}

inline std::uintptr_t __stdcall last_active_popup(
    std::uintptr_t, std::uintptr_t owner) noexcept {
  context().trace += "popup=" + hex32(static_cast<std::uint32_t>(owner)) + ';';
  return context().popup_result;
}

inline std::uintptr_t __stdcall window_station(std::uintptr_t) noexcept {
  context().trace += "station;";
  return context().station_result;
}

inline int __stdcall user_object_information(
    std::uintptr_t, std::uintptr_t object, int information_class,
    void* information, std::uint32_t length,
    std::uint32_t* needed) noexcept {
  context().trace += "info=" + hex32(static_cast<std::uint32_t>(object)) +
      ':' + hex32(static_cast<std::uint32_t>(information_class)) + ':' +
      hex32(length) + ';';
  auto* flags = static_cast<InfoFlags*>(information);
  if (flags != nullptr) flags->flags = context().info_flags;
  if (needed != nullptr) *needed = length;
  context().trace += std::string("needed=") +
      (needed == nullptr ? "0;" : "1;");
  return context().info_result;
}

inline std::int32_t __stdcall message_box_dispatch(
    std::uintptr_t, std::uintptr_t owner, const char* text,
    const char* caption, std::uint32_t type) noexcept {
  context().message = text == nullptr ? std::string{} : std::string(text);
  context().trace += "raw=" + hex_text(text) + ':' + hex_text(caption) + ':' +
      hex32(static_cast<std::uint32_t>(owner)) + ':' + hex32(type) + ';';
  return context().message_result;
}

inline std::uint32_t __stdcall standard_handle(
    std::uint32_t selector) noexcept {
  context().trace += "std=" + hex32(selector) + ';';
  return 0x70000002U;
}

inline std::int32_t __stdcall write_file(
    std::uint32_t handle, const char* bytes, std::uint32_t count,
    std::uint32_t* written, void* overlapped) noexcept {
  context().message.assign(bytes, bytes + count);
  context().trace += "write=" + hex32(handle) + ':' +
      hex_bytes(context().message) + ';';
  if (written != nullptr) *written = count;
  context().trace += std::string("overlapped=") +
      (overlapped == nullptr ? "0;" : "1;");
  return context().write_result;
}

inline std::string selected_path(const std::string& mode) {
  if (mode == "short") return "C:\\game\\Ekd5.exe";
  if (mode == "security-boundary") return std::string(49U, 's');
  if (mode == "security-long") return std::string(50U, 't');
  if (mode == "runtime-boundary") return std::string(59U, 'r');
  if (mode == "runtime-long") return std::string(60U, 'u');
  return {};
}

inline std::uint32_t __stdcall module_name(
    std::uint32_t module, char* path, std::uint32_t capacity) noexcept {
  context().trace += "module=" + hex32(module) + ':' + hex32(capacity) + ';';
  if (context().path_case == "missing") return 0U;
  const auto selected = selected_path(context().path_case);
  const auto count = selected.size() < capacity - 1U
      ? selected.size()
      : capacity - 1U;
  std::memcpy(path, selected.data(), count);
  path[count] = '\0';
  return static_cast<std::uint32_t>(count);
}

inline std::int32_t __cdecl high_level_message_box(
    const char* text, const char* caption, std::uint32_t type) noexcept {
  context().message = text == nullptr ? std::string{} : std::string(text);
  context().trace += "box=" + hex_text(text) + ':' + hex_text(caption) + ':' +
      hex32(type) + ';';
  return context().message_result;
}

inline void __cdecl exit_process(std::uint32_t code) noexcept {
  context().trace += "exit=" + hex32(code) + ';';
}

inline caocao::native::AutoDllRuntimeThreadRecord*
__cdecl thread_record() noexcept {
  return &context().thread;
}

inline std::int32_t __stdcall unhandled_filter(void* pointers) noexcept {
  context().trace += "unhandled=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointers))) + ';';
  return context().unhandled_result;
}

inline std::uint32_t payload_from_mode(
    const std::string& mode, std::uint32_t secondary);

inline void trace_handler_state() {
  auto& current = context();
  current.trace += "state=" + hex32(current.thread.exception_pointers) + ':' +
      hex32(current.thread.floating_point_selector) + ';';
}

inline std::uint32_t __cdecl one_argument_handler(
    std::uint32_t selector) noexcept {
  context().trace += "one=" + hex32(selector) + ';';
  trace_handler_state();
  return 0U;
}

inline std::uint32_t __cdecl context_handler(
    std::uint32_t selector, std::uint32_t value) noexcept {
  context().trace += "context=" + hex32(selector) + ':' + hex32(value) + ';';
  trace_handler_state();
  return 0U;
}

inline std::uint32_t payload_from_mode(
    const std::string& mode, std::uint32_t secondary) {
  if (mode == "callback") {
    const auto callback = secondary == 8U
        ? reinterpret_cast<std::uintptr_t>(&context_handler)
        : reinterpret_cast<std::uintptr_t>(&one_argument_handler);
    return static_cast<std::uint32_t>(callback);
  }
  if (mode == "five") return 5U;
  if (mode == "one") return 1U;
  return 0U;
}

inline std::string payload_state(std::uint32_t payload) {
  if (payload == 0U) return "zero";
  if (payload == 5U) return "five";
  if (payload == 1U) return "one";
  return "callback";
}

inline void append_result(std::uint32_t result) {
  context().results += "r=" + hex32(result) + ';';
}

inline void execute(const std::string& operation, bool& terminate) {
  using namespace caocao::native;
  auto& current = context();
  auto& state = *autodll_runtime_diagnostics_dependencies().state;
  const auto parts = fields(operation);
  terminate = false;

  if (parts[0] == "box") {
    autodll_platform_type_fallback() = word(parts[1]);
    autodll_runtime_version_fallback() = word(parts[2]);
    current.station_result = word(parts[3]);
    current.info_result = static_cast<std::int32_t>(word(parts[4]));
    current.info_flags = word(parts[5]);
    current.active_result = word(parts[6]);
    current.popup_result = word(parts[7]);
    current.message_result = static_cast<std::int32_t>(word(parts[8]));
    const auto type = word(parts[9]);
    state.cached_message_box = 0x10000000U;
    state.cached_get_active_window = 0x10000001U;
    state.cached_get_last_active_popup = 0x10000002U;
    state.cached_get_user_object_information =
        parts[10] == "station" ? 0x10000004U : 0U;
    state.cached_get_process_window_station =
        parts[10] == "station" ? 0x10000003U : 0U;
    append_result(static_cast<std::uint32_t>(
        show_autodll_crt_message_box("message", "caption", type)));
  } else if (parts[0] == "runtime") {
    state.shutdown_mode = word(parts[1]);
    state.diagnostic_mode = word(parts[2]);
    current.path_case = parts[3];
    current.write_result = static_cast<std::int32_t>(word(parts[5]));
    current.message_result = static_cast<std::int32_t>(word(parts[6]));
    write_autodll_runtime_message(word(parts[4]));
    append_result(0U);
  } else if (parts[0] == "security") {
    state.security_handler =
        word(parts[1]) == 0U
            ? 0U
            : reinterpret_cast<std::uintptr_t>(&context_handler);
    current.path_case = parts[4];
    current.message_result = static_cast<std::int32_t>(word(parts[5]));
    handle_autodll_security_error(word(parts[2]), word(parts[3]));
    terminate = true;
  } else if (parts[0] == "exception") {
    current.records = {};
    current.thread = AutoDllRuntimeThreadRecord{};
    current.thread.records = current.records.data();
    current.thread.exception_pointers = word(parts[7]);
    current.thread.floating_point_selector = word(parts[8]);
    state.registered_record_count = 10U;
    state.floating_clear_first = word(parts[9]);
    state.floating_clear_count = word(parts[10]);
    current.unhandled_result = static_cast<std::int32_t>(word(parts[11]));
    if (word(parts[1]) != 0U) {
      current.records[0] = {word(parts[3]), word(parts[4]),
                            payload_from_mode(parts[5], word(parts[4]))};
      current.records[1].payload = 0x22222222U;
      current.records[2].payload = 0x33333333U;
    }
    void* const pointers = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(0x00400000U));
    append_result(static_cast<std::uint32_t>(
        filter_autodll_structured_exception(word(parts[2]), pointers)));
  } else if (parts[0] == "init") {
    initialize_autodll_runtime_checks();
    append_result(0U);
  } else {
    throw std::runtime_error("unknown AutoDLL diagnostics operation");
  }
}

inline std::string run(const AutoDllRuntimeDiagnosticsVector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current = Context{};
  autodll_platform_type_fallback() = 0U;
  autodll_runtime_version_fallback() = 0U;
  reset_autodll_runtime_diagnostics_dependencies();
  auto& hooks = autodll_runtime_diagnostics_dependencies();
  hooks.load_library = &load_library;
  hooks.get_proc_address = &get_proc_address;
  hooks.get_active_window = &active_window;
  hooks.get_last_active_popup = &last_active_popup;
  hooks.get_process_window_station = &window_station;
  hooks.get_user_object_information = &user_object_information;
  hooks.message_box_dispatch = &message_box_dispatch;
  hooks.get_standard_handle = &standard_handle;
  hooks.write_file = &write_file;
  hooks.get_module_file_name = &module_name;
  hooks.message_box = &high_level_message_box;
  hooks.exit_process = &exit_process;
  hooks.get_thread_record = &thread_record;
  hooks.unhandled_exception_filter = &unhandled_filter;
  hooks.state->cached_message_box = 0x10000000U;
  hooks.state->cached_get_active_window = 0x10000001U;
  hooks.state->cached_get_last_active_popup = 0x10000002U;
  hooks.state->cached_get_process_window_station = 0x10000003U;
  hooks.state->cached_get_user_object_information = 0x10000004U;

  bool terminate = false;
  std::size_t start = 0;
  while (start < vector.operations.size() && !terminate) {
    const auto end = vector.operations.find(';', start);
    execute(vector.operations.substr(
        start, end == std::string::npos ? std::string::npos : end - start),
        terminate);
    if (end == std::string::npos) break;
    start = end + 1;
  }

  const auto& state = *hooks.state;
  std::ostringstream output;
  output << vector.name << " results=" << current.results << " trace="
         << current.trace << " message=" << hex_bytes(current.message)
         << " state=" << hex32(state.shutdown_mode) << ':'
         << hex32(state.diagnostic_mode) << ':'
         << hex32(autodll_platform_type_fallback()) << ':'
         << hex32(autodll_runtime_version_fallback()) << " thread="
         << hex32(current.thread.exception_pointers) << ':'
         << hex32(current.thread.floating_point_selector) << " range="
         << hex32(state.floating_clear_first) << ':'
         << hex32(state.floating_clear_count) << " payloads=";
  for (std::size_t index = 0; index < 3U; ++index) {
    if (index != 0U) output << ',';
    output << payload_state(current.records[index].payload);
  }

  reset_autodll_runtime_diagnostics_dependencies();
  return output.str();
}

}  // namespace autodll_runtime_diagnostics_test_support
