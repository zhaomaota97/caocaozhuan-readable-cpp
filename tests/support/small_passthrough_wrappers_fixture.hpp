#pragma once

#include <caocao/native/small_passthrough_wrappers.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace small_passthrough_wrappers_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver_or_argument;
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
    std::array<std::string, 4> fields;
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
                       parse_hex(fields[2]), parse_hex(fields[3])});
  }
  return vectors;
}

inline void append_method_event(const char* method, void* receiver) {
  context().events += "method=";
  context().events += method;
  context().events += ":object=";
  context().events += hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver)));
  context().events += ";";
}

inline std::uint32_t __cdecl call_small_passthrough_wrapper_dependencies_slot_1() noexcept {
  context().events += "call=00033359;";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl call_small_passthrough_wrapper_dependencies_slot_2(void* argument) noexcept {
  context().events += "call=0007650f:argument=";
  context().events += hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(argument)));
  context().events += ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl call_small_passthrough_wrapper_dependencies_slot_3(void* argument) noexcept {
  context().events += "call=00076612:argument=";
  context().events += hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(argument)));
  context().events += ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl call_exit_dispatch(std::uint32_t code,
                                        std::uint32_t second,
                                        std::uint32_t third) noexcept {
  context().events += "call=00081670:code=" + hex32(code) +
      ":second=" + hex32(second) + ":third=" + hex32(third) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall call_run_slot_1(void* receiver, void*) noexcept {
  append_method_event("0000e460", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall call_small_passthrough_wrapper_dependencies_slot_4(void* receiver, void*) noexcept {
  append_method_event("00018b40", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall call_small_passthrough_wrapper_dependencies_slot_5(void* receiver, void*) noexcept {
  append_method_event("00075790", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall call_small_passthrough_wrapper_dependencies_slot_6(void* receiver, void*) noexcept {
  append_method_event("000726a0", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall call_small_passthrough_wrapper_dependencies_slot_7(void* receiver, void*) noexcept {
  append_method_event("0007443f", receiver);
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall call_micro_wrapper_dependencies_slot_7(void* receiver, void*) noexcept {
  append_method_event("000744d4", receiver);
  return context().vector->callee_result;
}

inline void install_dependencies() {
  caocao::native::small_passthrough_wrapper_dependencies() = {
      &call_small_passthrough_wrapper_dependencies_slot_1,
      &call_small_passthrough_wrapper_dependencies_slot_2,
      &call_small_passthrough_wrapper_dependencies_slot_3,
      &call_exit_dispatch,
      &call_run_slot_1,
      &call_small_passthrough_wrapper_dependencies_slot_4,
      &call_small_passthrough_wrapper_dependencies_slot_5,
      &call_small_passthrough_wrapper_dependencies_slot_6,
      &call_small_passthrough_wrapper_dependencies_slot_7,
      &call_micro_wrapper_dependencies_slot_7,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_dependencies();

  using namespace caocao::native;
  auto* receiver = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.receiver_or_argument));
  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x0041590DU: result = render_campaign_transition_flow_and_return_one(); break;
    case 0x00476870U: result = invoke_fixed_default_compact_text(); break;
    case 0x00476882U: result = invoke_fixed_default_wait(); break;
    case 0x00481630U:
      result = exit_dispatch_run_slot_1(vector.receiver_or_argument);
      break;
    case 0x00481650U:
      result = exit_dispatch_run_slot_2(vector.receiver_or_argument);
      break;
    case 0x0040DF90U: result = destroy_destroy_lambda_members(receiver, nullptr); break;
    case 0x00418A10U: result = destroy_run_slot_1(receiver, nullptr); break;
    case 0x00472660U: result = destroy_run_slot_2(receiver, nullptr); break;
    case 0x00472680U: result = destroy_run_slot_3(receiver, nullptr); break;
    case 0x004743CEU: result = initialize_test_terminate_default_chain(receiver, nullptr); break;
    case 0x00474619U: result = destroy_system_close_audio(receiver, nullptr); break;
    default:
      reset_small_passthrough_wrapper_dependencies();
      return {};
  }

  reset_small_passthrough_wrapper_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + current.events;
}

}  // namespace small_passthrough_wrappers_test_support
