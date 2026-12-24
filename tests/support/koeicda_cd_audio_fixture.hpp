#pragma once

#include <caocao/native/koeicda_cd_audio.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace koeicda_cd_audio_test_support {

struct Vector {
  std::string name;
  std::uint32_t helper_window = 0U;
  std::uint32_t launch_enabled = 1U;
  std::vector<std::uint32_t> find_results;
  std::uint32_t create_process_result = 1U;
  std::uint32_t startup_flags = 0U;
  std::uint32_t startup_show_window = 0U;
  std::string operations;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::string returns;
  std::size_t find_index = 0U;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return text.empty() || text == "-"
      ? 0U
      : static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline void event(const std::string& value) {
  context().events += value + ';';
}

inline void result(std::uint32_t value) {
  if (!context().returns.empty()) context().returns += ',';
  context().returns += hex32(value);
}

inline std::vector<std::uint32_t> parse_word_list(const std::string& text) {
  std::vector<std::uint32_t> values;
  if (text == "-" || text.empty()) return values;
  std::istringstream stream(text);
  std::string field;
  while (std::getline(stream, field, ',')) values.push_back(parse_hex(field));
  return values;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::istringstream row(line);
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() < 8U) continue;
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_word_list(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), fields[7],
        fields.size() > 8U ? fields[8] : std::string{}});
  }
  return vectors;
}

inline void __stdcall capture_startup_information(
    STARTUPINFOA* information) noexcept {
  event("startup-information");
  information->dwFlags = context().vector->startup_flags;
  information->wShowWindow = static_cast<WORD>(
      context().vector->startup_show_window & 0xffffU);
}

inline BOOL __stdcall capture_create_process(
    LPCSTR application_name, LPSTR command_line,
    LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES, BOOL inherit_handles,
    DWORD creation_flags, LPVOID environment, LPCSTR current_directory,
    STARTUPINFOA* information, PROCESS_INFORMATION* process_information) noexcept {
  event("create-process:application=" +
        std::string(application_name != nullptr ? application_name : "") +
        ":command=" + std::string(command_line != nullptr ? command_line : "") +
        ":inherit=" + hex32(inherit_handles) +
        ":flags=" + hex32(creation_flags) +
        ":environment=" + hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(environment))) +
        ":directory=" + std::string(
            current_directory != nullptr ? current_directory : "") +
        ":show=" + hex32(information->wShowWindow));
  if (context().vector->create_process_result == 0U) return FALSE;
  process_information->hProcess =
      reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(0x55550010U));
  process_information->hThread =
      reinterpret_cast<HANDLE>(static_cast<std::uintptr_t>(0x55550014U));
  return TRUE;
}

inline DWORD __stdcall capture_wait_for_input_idle(
    HANDLE process, DWORD timeout) noexcept {
  event("wait:process=" + hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(process))) +
        ":timeout=" + hex32(timeout));
  return 0U;
}

inline BOOL __stdcall capture_close_handle(HANDLE object) noexcept {
  event("close:handle=" + hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(object))));
  return TRUE;
}

inline HWND __stdcall capture_find_window(
    LPCSTR class_name, LPCSTR window_name) noexcept {
  auto& state = context();
  const std::size_t index = state.find_index++;
  event("find:index=" + hex32(static_cast<std::uint32_t>(index)) +
        ":class=" + std::string(class_name != nullptr ? class_name : "") +
        ":title=" + std::string(window_name != nullptr ? window_name : ""));
  if (index >= state.vector->find_results.size() ||
      state.vector->find_results[index] == 0U) {
    return nullptr;
  }
  return reinterpret_cast<HWND>(static_cast<std::uintptr_t>(
      0x44440000U + index));
}

inline BOOL __stdcall capture_post_message(
    HWND window, UINT message, WPARAM word_parameter,
    LPARAM long_parameter) noexcept {
  event("post:window=" + hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(window))) +
        ":message=" + hex32(message) +
        ":word=" + hex32(static_cast<std::uint32_t>(word_parameter)) +
        ":long=" + hex32(static_cast<std::uint32_t>(long_parameter)));
  return TRUE;
}

inline std::uint32_t window_value(std::uint32_t value) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      reinterpret_cast<HWND>(static_cast<std::uintptr_t>(value))));
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& state = context();
  state = {};
  state.vector = &vector;

  reset_koeicda_cd_audio();
  set_koeicda_cd_audio_state(
      reinterpret_cast<HWND>(static_cast<std::uintptr_t>(vector.helper_window)),
      vector.launch_enabled != 0U);
  auto& hooks = koeicda_cd_audio_dependencies();
  hooks.get_startup_information = &capture_startup_information;
  hooks.create_process = &capture_create_process;
  hooks.wait_for_input_idle = &capture_wait_for_input_idle;
  hooks.close_handle = &capture_close_handle;
  hooks.find_window = &capture_find_window;
  hooks.post_message = &capture_post_message;

  std::size_t operation_start = 0U;
  while (operation_start <= vector.operations.size()) {
    const std::size_t operation_end =
        vector.operations.find(';', operation_start);
    const std::string operation = vector.operations.substr(
        operation_start,
        operation_end == std::string::npos
            ? std::string::npos : operation_end - operation_start);
    operation_start = operation_end == std::string::npos
        ? vector.operations.size() + 1U : operation_end + 1U;
    if (operation.empty()) continue;
    if (operation == "find") {
      result(window_value(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(find_mp3_service_window()))));
    } else if (operation == "pause") {
      result(cdaudio_pause(0xdead0001U));
    } else if (operation.rfind("play:", 0U) == 0U) {
      const auto track = parse_hex(operation.substr(5U));
      result(cdaudio_play_track(0xdead0001U, track, 0xdead0003U));
    } else if (operation == "resume") {
      result(cdaudio_resume(0xdead0001U));
    } else if (operation == "stop") {
      result(cdaudio_stop(0xdead0001U, 0xdead0002U));
    } else if (operation == "close") {
      result(cdaudio_unsupported_export());
    } else if (operation == "unsupported") {
      result(cdaudio_unsupported_export());
    } else if (operation == "dllmain") {
      result(run_koeicda_dll_main(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x11110000U)),
          7U, reinterpret_cast<void*>(
              static_cast<std::uintptr_t>(0x33330000U))));
    }
  }

  const auto snapshot = koeicda_cd_audio_snapshot();
  std::ostringstream output;
  output << "name=" << vector.name << " returns=" << state.returns
         << " events=" << state.events
         << " state=" << hex32(static_cast<std::uint32_t>(
             reinterpret_cast<std::uintptr_t>(snapshot.helper_window)))
         << ':' << hex32(snapshot.helper_launch_enabled);

  reset_koeicda_cd_audio();
  return output.str();
}

}  // namespace koeicda_cd_audio_test_support
