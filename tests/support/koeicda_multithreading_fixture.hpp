#pragma once

#include <caocao/native/koeicda_multithreading.hpp>
#include <caocao/native/koeicda_thread_record.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace koeicda_multithreading_test_support {

struct Vector {
  std::string name;
  std::uint32_t lock_init_result;
  std::uint32_t module_present;
  std::uint32_t get_value_present;
  std::uint32_t index_result;
  std::uint32_t record_present;
  std::uint32_t set_result;
};

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x8C> record{};
  std::uint32_t tls_index = 0x11111111U;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 7> fields;
    std::istringstream row(line);
    for (auto& field : fields) {
      if (!std::getline(row, field, '\t')) return {};
    }
    result.push_back({fields[0], word(fields[1]), word(fields[2]),
                      word(fields[3]), word(fields[4]), word(fields[5]),
                      word(fields[6])});
  }
  return result;
}

inline std::string function_label(const void* function) {
  if (function == reinterpret_cast<const void*>(
                      &caocao::native::release_thread_record)) {
    return "release-thread-record";
  }
  if (function == nullptr) return "null";
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(function)));
}

inline std::string fls_label(std::uintptr_t function);

inline std::uint32_t __stdcall fls_alloc(
    caocao::native::KoeicdaFlsDestructor destructor) noexcept;
inline void* __stdcall fls_get_value(std::uint32_t index) noexcept;
inline int __stdcall fls_set_value(std::uint32_t index, void* value) noexcept;
inline void __stdcall fls_free(std::uint32_t index) noexcept;

inline int __cdecl initialize_locks() noexcept {
  const auto result = context().vector->lock_init_result;
  context().trace += "locks=" + hex32(result) + ';';
  return result != 0U;
}

inline void __cdecl terminate_thread_state() noexcept {
  auto& current = context();
  current.trace += "terminate=" + hex32(current.tls_index) + ';';
  current.tls_index = 0xFFFFFFFFU;
}

inline void* __cdecl load_module(const char* name) noexcept {
  const auto present = context().vector->module_present != 0U;
  context().trace += std::string("module=") + name + ':' +
      (present ? "present" : "absent") + ';';
  return present ? reinterpret_cast<void*>(0x20000000U) : nullptr;
}

inline void* __cdecl resolve_procedure(
    void*, const char* name) noexcept {
  const std::string procedure(name);
  void* result = nullptr;
  if (procedure == "FlsAlloc") {
    result = reinterpret_cast<void*>(&fls_alloc);
  } else if (procedure == "FlsGetValue") {
    if (context().vector->get_value_present != 0U) {
      result = reinterpret_cast<void*>(&fls_get_value);
    }
  } else if (procedure == "FlsSetValue") {
    result = reinterpret_cast<void*>(&fls_set_value);
  } else if (procedure == "FlsFree") {
    result = reinterpret_cast<void*>(&fls_free);
  }
  context().trace += "resolve=" + procedure + ':' +
      fls_label(reinterpret_cast<std::uintptr_t>(result)) + ';';
  return result;
}

inline void* __cdecl allocate_record(
    std::uint32_t count, std::uint32_t size) noexcept {
  auto& current = context();
  current.trace += "calloc=" + hex32(count) + ':' + hex32(size) + ';';
  current.record.fill(0xA5);
  if (current.vector->record_present == 0U) return nullptr;
  current.record.fill(0);
  return current.record.data();
}

inline std::uint32_t __stdcall get_current_thread_id() noexcept {
  context().trace += "thread-id;";
  return 0x12345678U;
}

inline std::uint32_t __stdcall fls_alloc(
    caocao::native::KoeicdaFlsDestructor destructor) noexcept {
  context().trace += "fls-alloc:" + function_label(
      reinterpret_cast<const void*>(destructor)) + ';';
  return context().vector->index_result;
}

inline void* __stdcall fls_get_value(std::uint32_t index) noexcept {
  context().trace += "fls-get:" + hex32(index) + ';';
  return context().record.data();
}

inline int __stdcall fls_set_value(std::uint32_t index, void* value) noexcept {
  context().trace += "fls-set:" + hex32(index) + ':' +
      (value == context().record.data() ? "record" : "other") + ';';
  return context().vector->set_result != 0U;
}

inline void __stdcall fls_free(std::uint32_t index) noexcept {
  context().trace += "fls-free:" + hex32(index) + ';';
}

inline std::uint32_t __stdcall tls_alloc_fallback(
    caocao::native::KoeicdaFlsDestructor) noexcept {
  context().trace += "fls-alloc-fallback;";
  return context().vector->index_result;
}

inline void* __stdcall tls_get_fallback(std::uint32_t index) noexcept {
  context().trace += "fls-get-fallback:" + hex32(index) + ';';
  return context().record.data();
}

inline int __stdcall tls_set_fallback(
    std::uint32_t index, void* value) noexcept {
  context().trace += "fls-set-fallback:" + hex32(index) + ':' +
      (value == context().record.data() ? "record" : "other") + ';';
  return context().vector->set_result != 0U;
}

inline void __stdcall tls_free_fallback(std::uint32_t index) noexcept {
  context().trace += "fls-free-fallback:" + hex32(index) + ';';
}

inline std::string fls_label(std::uintptr_t function) {
  if (function == reinterpret_cast<std::uintptr_t>(&fls_alloc)) {
    return "fls-alloc";
  }
  if (function == reinterpret_cast<std::uintptr_t>(&fls_get_value)) {
    return "fls-get";
  }
  if (function == reinterpret_cast<std::uintptr_t>(&fls_set_value)) {
    return "fls-set";
  }
  if (function == reinterpret_cast<std::uintptr_t>(&fls_free)) {
    return "fls-free";
  }
  if (function == reinterpret_cast<std::uintptr_t>(&tls_alloc_fallback)) {
    return "fls-alloc-fallback";
  }
  if (function == reinterpret_cast<std::uintptr_t>(&tls_get_fallback)) {
    return "fls-get-fallback";
  }
  if (function == reinterpret_cast<std::uintptr_t>(&tls_set_fallback)) {
    return "fls-set-fallback";
  }
  if (function == reinterpret_cast<std::uintptr_t>(&tls_free_fallback)) {
    return "fls-free-fallback";
  }
  if (function == 0U) return "null";
  return hex32(static_cast<std::uint32_t>(function));
}

inline std::string record_hex() {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : context().record) {
    stream << std::setw(2) << static_cast<unsigned>(byte);
  }
  return stream.str();
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.record.fill(0xA5);
  current.tls_index = 0x11111111U;
  current.trace.clear();

  auto& dependencies = caocao::native::koeicda_multithreading_dependencies();
  dependencies = {
      &initialize_locks,
      &terminate_thread_state,
      &load_module,
      &resolve_procedure,
      &allocate_record,
      &get_current_thread_id,
      &fls_alloc,
      &fls_get_value,
      &fls_set_value,
      &fls_free,
      &tls_alloc_fallback,
      &tls_get_fallback,
      &tls_set_fallback,
      &tls_free_fallback,
      &current.tls_index,
  };

  const auto result = caocao::native::initialize_multithreading();
  const auto slots = fls_label(reinterpret_cast<std::uintptr_t>(
      dependencies.fls_alloc)) + ':' + fls_label(
      reinterpret_cast<std::uintptr_t>(dependencies.fls_get_value)) + ':' +
      fls_label(reinterpret_cast<std::uintptr_t>(dependencies.fls_set_value)) +
      ':' + fls_label(reinterpret_cast<std::uintptr_t>(dependencies.fls_free));
  caocao::native::reset_koeicda_multithreading_dependencies();

  std::string output = vector.name + '|' + current.trace;
  output += "result=" + hex32(static_cast<std::uint32_t>(result)) + ';';
  output += "index=" + hex32(current.tls_index) + ';';
  output += "slots=" + slots + ';';
  output += "record=" + record_hex() + ';';
  return output;
}

}  // namespace koeicda_multithreading_test_support
