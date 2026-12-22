#pragma once

#include <caocao/native/fixed_receiver_wrappers.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace fixed_receiver_wrappers_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t callee_result;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 3> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({fields[0], parse_hex(fields[1]),
                       parse_hex(fields[2])});
  }
  return vectors;
}

inline void append_method_event(const char* method, void* receiver) {
  auto& events = context().events;
  events += "method=";
  events += method;
  events += ":object=";
  events += hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver)));
  events += ";";
}

inline std::uint32_t __fastcall initialize_install_dependencies_slot_1(void* receiver, void*) noexcept {
  append_method_event("00418a30", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall destroy_install_dependencies_slot_1(void* receiver, void*) noexcept {
  append_method_event("00418a10", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall initialize_install_dependencies_slot_2(void* receiver, void*) noexcept {
  append_method_event("0044f8a0", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall destroy_install_dependencies_slot_2(void* receiver, void*) noexcept {
  append_method_event("0044a2fc", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall initialize_install_dependencies_slot_3(void* receiver, void*) noexcept {
  append_method_event("0045f6b0", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall destroy_install_dependencies_slot_3(void* receiver, void*) noexcept {
  append_method_event("0045f720", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall initialize_install_dependencies_slot_4(void* receiver, void*) noexcept {
  append_method_event("004743ce", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall destroy_install_dependencies_slot_4(void* receiver, void*) noexcept {
  append_method_event("0047463f", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall destroy_install_dependencies_slot_5(void* receiver, void*) noexcept {
  append_method_event("0040e1f0", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl invoke(std::uint32_t value) noexcept {
  context().events += "call=0042b5f0:argument=" + hex32(value) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall release_memory_holder(
    void* receiver, void*) noexcept {
  append_method_event("0047f9b6", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl show_message(
    const char* format, std::uint32_t value) noexcept {
  context().events += "call=00474bd7:format=" + hex32(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(format))) +
      ":argument=" + hex32(value) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl finish_palette_and_input() noexcept {
  context().events += "call=0041e68f;";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl release_renderer_surfaces() noexcept {
  context().events += "call=0047d107;";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall finalize_fixed_install_dependencies(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  context().events += "method=00480538:object=" + hex32(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver))) +
      ":first=" + hex32(first) + ":second=" + hex32(second) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl exit_process(std::uint32_t value) noexcept {
  context().events += "call=0047f304:argument=" + hex32(value) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall update_fixed(
    const char* method, void* receiver, std::uint32_t value) noexcept {
  context().events += "method=";
  context().events += method;
  context().events += ":object=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver))) +
      ":value=" + hex32(value) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall update_install_dependencies_slot_1(
    void* receiver, void*, std::uint32_t value) noexcept {
  return update_fixed("00475e67", receiver, value);
}

inline std::uint32_t __fastcall update_install_dependencies_slot_2(
    void* receiver, void*, std::uint32_t value) noexcept {
  return update_fixed("00476176", receiver, value);
}

inline std::uint32_t __cdecl update_menu(std::uint32_t value) noexcept {
  context().events += "call=004759bc:argument=" + hex32(value) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall clear_fixed_install_dependencies(
    void* receiver, void*) noexcept {
  append_method_event("0041a0c0", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl finish_window_palette() noexcept {
  context().events += "call=0041e5c2;";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl query_mode_three() noexcept {
  context().events += "call=0040b922;";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl restore_normal_window() noexcept {
  context().events += "call=004764b8;";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall close_fixed_dialogs(
    void* receiver, void*) noexcept {
  append_method_event("00419fe2", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl restore_window_layout() noexcept {
  context().events += "call=0047b4f7;";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl hide_child_windows() noexcept {
  context().events += "call=004607ff;";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall close_fixed_install_dependencies(
    void* receiver, void*) noexcept {
  append_method_event("00474619", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall close_cd_fixed_install_dependencies(
    void* receiver, void*) noexcept {
  append_method_event("0047443f", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall stop_fixed_sound(
    void* receiver, void*) noexcept {
  append_method_event("00474652", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl close_fixed_video(std::uint32_t value) noexcept {
  context().events += "call=0041f80d:window=" + hex32(value) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl restore_logo() noexcept {
  context().events += "call=0042b6b2;";
  return context().vector->callee_result;
}

inline std::uint32_t __stdcall kill_timer(
    void* window, std::uint32_t timer_id) noexcept {
  context().events += "call=kill-timer:window=" + hex32(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) +
      ":id=" + hex32(timer_id) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __stdcall destroy_window(void* window) noexcept {
  context().events += "call=destroy-window:window=" + hex32(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl exit_game(std::uint32_t value) noexcept {
  context().events += "call=00481630:argument=" + hex32(value) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl compact_fixed_fixed_receiver_wrapper_dependencies_slot_1() noexcept {
  context().events += "call=00476870;";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl compact_fixed_fixed_receiver_wrapper_dependencies_slot_2() noexcept {
  context().events += "call=00476882;";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl pump_mouse() noexcept {
  context().events += "call=0042c600;";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl configure_fixed_mci(
    std::uint32_t first, std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth, std::uint32_t fifth) noexcept {
  context().events += "call=0041f862:first=" + hex32(first) +
      ":second=" + hex32(second) + ":third=" + hex32(third) +
      ":fourth=" + hex32(fourth) + ":fifth=" + hex32(fifth) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl initialize_scene_fixed_receiver_wrapper_dependencies(
    std::uint32_t value) noexcept {
  context().events += "call=00431290:argument=" + hex32(value) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl destroy_runtime(
    std::uint32_t value) noexcept {
  context().events += "call=0042b5f0:argument=" + hex32(value) + ";";
  return context().vector->callee_result;
}

inline void install_dependencies() {
  caocao::native::fixed_receiver_wrapper_dependencies() = {
      &initialize_install_dependencies_slot_1,
      &destroy_install_dependencies_slot_1,
      &initialize_install_dependencies_slot_2,
      &destroy_install_dependencies_slot_2,
      &initialize_install_dependencies_slot_3,
      &destroy_install_dependencies_slot_3,
      &initialize_install_dependencies_slot_4,
      &destroy_install_dependencies_slot_4,
      &destroy_install_dependencies_slot_5,
      &invoke,
      &release_memory_holder,
      &release_memory_holder,
      &release_memory_holder,
      &release_memory_holder,
      &release_memory_holder,
      &release_memory_holder,
      &release_memory_holder,
      &release_memory_holder,
      &release_memory_holder,
      &release_memory_holder,
      &show_message,
      &finish_palette_and_input,
      &release_renderer_surfaces,
      &finalize_fixed_install_dependencies,
      &exit_process,
      &update_install_dependencies_slot_1,
      &update_install_dependencies_slot_2,
      &update_menu,
      &clear_fixed_install_dependencies,
      &finish_window_palette,
      &query_mode_three,
      &restore_normal_window,
      &close_fixed_dialogs,
      &restore_window_layout,
      &hide_child_windows,
      &close_fixed_install_dependencies,
      &close_cd_fixed_install_dependencies,
      &stop_fixed_sound,
      &close_fixed_video,
      &restore_logo,
      &kill_timer,
      &destroy_window,
      &exit_game,
      &compact_fixed_fixed_receiver_wrapper_dependencies_slot_1,
      &compact_fixed_fixed_receiver_wrapper_dependencies_slot_2,
      &pump_mouse,
      &configure_fixed_mci,
      &initialize_scene_fixed_receiver_wrapper_dependencies,
      &destroy_runtime,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_dependencies();

  using namespace caocao::native;
  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x004109BFU: result = initialize_fixed_run_slot_1(); break;
    case 0x004109E0U: result = destroy_fixed_run_slot_1(); break;
    case 0x00449A9FU: result = initialize_fixed_run_slot_2(); break;
    case 0x00449C9FU: result = destroy_fixed_run_slot_2(); break;
    case 0x0045E66AU: result = initialize_fixed_run_slot_3(); break;
    case 0x0045E68BU: result = destroy_fixed_run_slot_3(); break;
    case 0x00474380U: result = initialize_fixed_run_slot_4(); break;
    case 0x004743BFU: result = destroy_fixed_run_slot_4(); break;
    case 0x00479155U: result = destroy_fixed_run_slot_5(); break;
    case 0x0042B7B7U: result = invoke_fixed_one(); break;
    case 0x0042B5CDU: result = release_final_memory_holders(); break;
    case 0x0042B57DU: result = release_memory_holders(); break;
    case 0x0042B540U:
      result = release_renderer_state(vector.callee_result);
      break;
    case 0x0042B5F0U:
      set_game_window_handle(0x60000000U);
      result = destroy_game_runtime(vector.callee_result);
      break;
    case 0x0042B7C6U:
      result = select_startup_scene(vector.callee_result);
      break;
    default:
      reset_fixed_receiver_wrapper_dependencies();
      return {};
  }

  reset_fixed_receiver_wrapper_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + current.events;
}

}  // namespace fixed_receiver_wrappers_test_support
