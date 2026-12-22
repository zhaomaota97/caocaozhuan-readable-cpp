#pragma once

#include <caocao/native/micro_wrappers.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace micro_wrappers_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t argument0;
  std::uint32_t argument1;
  std::uint32_t callee_result;
  std::uint32_t field_value;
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
    std::array<std::string, 7> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]),
        parse_hex(fields[5]), parse_hex(fields[6])});
  }
  return vectors;
}

inline std::string pointer_text(void* value) {
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(value)));
}

inline std::uint32_t __fastcall call_micro_wrapper_dependencies_slot_1(void* receiver, void*) noexcept {
  context().events += "method=00425fe0:object=" + pointer_text(receiver) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall call_micro_wrapper_dependencies_slot_2(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  context().events += "method=0040fe1f:object=" + pointer_text(receiver) +
      ":first=" + hex32(first) + ":second=" + hex32(second) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall call_micro_wrapper_dependencies_slot_3(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  context().events += "method=0040ff90:object=" + pointer_text(receiver) +
      ":first=" + hex32(first) + ":second=" + hex32(second) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall call_micro_wrapper_dependencies_slot_4(
    void*, void*, std::uint32_t value) noexcept {
  context().events += "method=0045badb;value=" + hex32(value) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __stdcall end_dialog(
    void* window, std::uint32_t result) noexcept {
  context().events += "end-dialog:window=" + pointer_text(window) +
      ":result=" + hex32(result) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl register_object(
    void* object, std::uint32_t size, std::uint32_t flags,
    void* destructor) noexcept {
  context().events += "register:object=" + pointer_text(object) +
      ":size=" + hex32(size) + ":flags=" + hex32(flags) +
      ":destructor=" + pointer_text(destructor) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall call_micro_wrapper_dependencies_slot_5(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  context().events += "method=004745b1:object=" + pointer_text(receiver) +
      ":first=" + hex32(first) + ":second=" + hex32(second) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __cdecl local_unwind_micro_wrapper_dependencies(
    std::uint32_t first, std::uint32_t second) noexcept {
  context().events += "unwind:first=" + hex32(first) +
      ":second=" + hex32(second) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall call_micro_wrapper_dependencies_slot_6(
    void* receiver, void*, std::uint32_t value) noexcept {
  context().events += "method=0045bab4:object=" + pointer_text(receiver) +
      ":value=" + hex32(value) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall call_micro_wrapper_dependencies_slot_7(void*, void*) noexcept {
  context().events += "method=004744d4;";
  return context().vector->callee_result;
}

inline std::uint32_t __stdcall mock_terminate_cd_audio() noexcept {
  context().events += "terminate-cd-audio;";
  return context().vector->callee_result;
}

inline void install_dependencies() {
  caocao::native::micro_wrapper_dependencies() = {
      &call_micro_wrapper_dependencies_slot_1,
      &call_micro_wrapper_dependencies_slot_2,
      &call_micro_wrapper_dependencies_slot_3,
      &call_micro_wrapper_dependencies_slot_4,
      &end_dialog,
      &register_object,
      &call_micro_wrapper_dependencies_slot_5,
      &local_unwind_micro_wrapper_dependencies,
      &call_micro_wrapper_dependencies_slot_6,
      &call_micro_wrapper_dependencies_slot_7,
      &mock_terminate_cd_audio,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_dependencies();

  using namespace caocao::native;
  auto* receiver = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.receiver));
  std::array<std::uint32_t, 2> receiver_field{
      0U, vector.field_value};
  std::array<std::uint32_t, 8> unwind_descriptor{};
  unwind_descriptor[6] = vector.argument0;
  unwind_descriptor[7] = vector.argument1;
  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x00425C48U:
      result = initialize_cursor_and_return_one(receiver, nullptr);
      break;
    case 0x00417966U:
      result = forward_run_slot_1(receiver, nullptr);
      break;
    case 0x00417980U:
      result = forward_run_slot_2(receiver, nullptr);
      break;
    case 0x0045BCD0U:
      result = forward_run_slot_3(&receiver_field, nullptr);
      break;
    case 0x004758B0U:
      result = end_dialog_two(&receiver_field, nullptr);
      break;
    case 0x0046A693U:
      result = register_fixed_object();
      break;
    case 0x004745FEU:
      result = forward_default_forward_audio(receiver, nullptr, vector.argument0);
      break;
    case 0x00482CC5U:
      result = local_unwind_run(&unwind_descriptor);
      break;
    case 0x0045BCEAU:
      result = forward_run_slot_4(receiver, nullptr);
      break;
    case 0x0047443FU:
      result = terminate_cd_audio(receiver, nullptr);
      break;
    default:
      reset_micro_wrapper_dependencies();
      return {};
  }

  reset_micro_wrapper_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + current.events;
}

}  // namespace micro_wrappers_test_support
