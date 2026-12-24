#pragma once

#include <caocao/native/autodll_thread_initialization.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace autodll_thread_initialization_test_support {

struct Vector {
  std::string name;
  std::uint32_t lock_result;
  bool module_present;
  bool fls_get_present;
  bool preinstalled_fls;
  std::uint32_t index_result;
  bool record_present;
  bool set_result;
  std::uint32_t thread_id;
};

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open initialization vectors");
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 9> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({
        fields[0],
        static_cast<std::uint32_t>(std::stoul(fields[1], nullptr, 16)),
        fields[2] == "present",
        fields[3] == "present",
        fields[4] == "present",
        static_cast<std::uint32_t>(std::stoul(fields[5], nullptr, 16)),
        fields[6] == "present",
        fields[7] == "success",
        static_cast<std::uint32_t>(std::stoul(fields[8], nullptr, 16)),
    });
  }
  return result;
}

namespace detail {

inline std::array<std::uint8_t, 0x8C> record_storage{};
inline std::string events;
inline Vector current{};
inline std::int32_t fls_index = -1;

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::nouppercase << std::setfill('0')
       << std::setw(8) << value;
  return text.str();
}

inline void event(const std::string& value) { events += value + ';'; }

inline std::uint32_t __cdecl initialize_locks() noexcept {
  event("locks=" + hex32(current.lock_result));
  return current.lock_result;
}

inline void __cdecl terminate_thread_state() noexcept {
  if (fls_index != -1) {
    event("fls-free:" + hex32(static_cast<std::uint32_t>(fls_index)));
  }
  fls_index = -1;
}

inline std::uintptr_t __stdcall load_library(const char* name) noexcept {
  event(std::string("module=") + name + ':' +
        (current.module_present ? "present" : "absent"));
  return current.module_present ? 0x70000000U : 0U;
}

inline std::uint32_t __stdcall fls_alloc(
    caocao::native::AutoDllThreadCleanupEntry callback) noexcept;
inline void* __stdcall fls_get(std::uint32_t index) noexcept;
inline std::uint32_t __stdcall fls_set(
    std::uint32_t index, void* value) noexcept;
inline void __stdcall fls_free(std::uint32_t index) noexcept;
inline std::uint32_t __stdcall default_fls_alloc_for_trace(
    caocao::native::AutoDllThreadCleanupEntry callback) noexcept;
inline void* __stdcall default_fls_get_for_trace(std::uint32_t index) noexcept;
inline std::uint32_t __stdcall default_fls_set_for_trace(
    std::uint32_t index, void* value) noexcept;
inline void __stdcall default_fls_free_for_trace(std::uint32_t index) noexcept;
inline std::string function_label(std::uintptr_t function);

inline std::uintptr_t __stdcall get_proc_address(
    std::uintptr_t, const char* name) noexcept {
  std::uintptr_t result = 0;
  const std::string procedure(name);
  if (procedure == "FlsAlloc") {
    result = reinterpret_cast<std::uintptr_t>(&default_fls_alloc_for_trace);
  } else if (procedure == "FlsGetValue") {
    result = current.fls_get_present
                 ? reinterpret_cast<std::uintptr_t>(&default_fls_get_for_trace)
                 : 0U;
  } else if (procedure == "FlsSetValue") {
    result = reinterpret_cast<std::uintptr_t>(&default_fls_set_for_trace);
  } else if (procedure == "FlsFree") {
    result = reinterpret_cast<std::uintptr_t>(&default_fls_free_for_trace);
  }
  event("resolve=" + procedure + ':' + function_label(result));
  return result;
}

inline void* __cdecl allocate_record(
    std::uint32_t count, std::uint32_t size) noexcept {
  event("calloc=" + hex32(count) + ':' + hex32(size));
  if (!current.record_present) return nullptr;
  record_storage.fill(0);
  return record_storage.data();
}

inline std::uint32_t __stdcall get_current_thread_id() noexcept {
  event("thread-id");
  return current.thread_id;
}

inline std::uint32_t __stdcall fls_alloc(
    caocao::native::AutoDllThreadCleanupEntry callback) noexcept {
  event("fls-alloc:" + function_label(
      reinterpret_cast<std::uintptr_t>(callback)));
  return current.index_result;
}

inline void* __stdcall fls_get(std::uint32_t index) noexcept {
  event("fls-get:" + hex32(index));
  return record_storage.data();
}

inline std::uint32_t __stdcall fls_set(
    std::uint32_t index, void* value) noexcept {
  event("fls-set:" + hex32(index) + ':' +
        (value == record_storage.data() ? "record" : "other"));
  return current.set_result ? 1U : 0U;
}

inline void __stdcall fls_free(std::uint32_t index) noexcept {
  event("fls-free:" + hex32(index));
}

inline std::uint32_t __stdcall tls_alloc(
    caocao::native::AutoDllThreadCleanupEntry) noexcept {
  event("tls-alloc");
  return current.index_result;
}

inline void* __stdcall tls_get(std::uint32_t index) noexcept {
  event("tls-get:" + hex32(index));
  return record_storage.data();
}

inline std::uint32_t __stdcall tls_set(
    std::uint32_t index, void* value) noexcept {
  event("tls-set:" + hex32(index) + ':' +
        (value == record_storage.data() ? "record" : "other"));
  return current.set_result ? 1U : 0U;
}

inline void __stdcall tls_free(std::uint32_t index) noexcept {
  event("tls-free:" + hex32(index));
}

inline void __stdcall release_record(void*) noexcept { event("release"); }

inline std::uint32_t __stdcall default_fls_alloc_for_trace(
    caocao::native::AutoDllThreadCleanupEntry callback) noexcept {
  return fls_alloc(callback);
}

inline void* __stdcall default_fls_get_for_trace(std::uint32_t index) noexcept {
  return fls_get(index);
}

inline std::uint32_t __stdcall default_fls_set_for_trace(
    std::uint32_t index, void* value) noexcept {
  return fls_set(index, value);
}

inline void __stdcall default_fls_free_for_trace(std::uint32_t index) noexcept {
  fls_free(index);
}

inline std::string function_label(std::uintptr_t function) {
  if (function == reinterpret_cast<std::uintptr_t>(&fls_alloc)) return "fls-alloc";
  if (function == reinterpret_cast<std::uintptr_t>(&fls_get)) return "fls-get";
  if (function == reinterpret_cast<std::uintptr_t>(&fls_set)) return "fls-set";
  if (function == reinterpret_cast<std::uintptr_t>(&fls_free)) return "fls-free";
  if (function == reinterpret_cast<std::uintptr_t>(&tls_alloc)) return "tls-alloc";
  if (function == reinterpret_cast<std::uintptr_t>(&tls_get)) return "tls-get";
  if (function == reinterpret_cast<std::uintptr_t>(&tls_set)) return "tls-set";
  if (function == reinterpret_cast<std::uintptr_t>(&tls_free)) return "tls-free";
  if (function == reinterpret_cast<std::uintptr_t>(&default_fls_alloc_for_trace)) {
    return "fls-alloc";
  }
  if (function == reinterpret_cast<std::uintptr_t>(&default_fls_get_for_trace)) {
    return "fls-get";
  }
  if (function == reinterpret_cast<std::uintptr_t>(&default_fls_set_for_trace)) {
    return "fls-set";
  }
  if (function == reinterpret_cast<std::uintptr_t>(&default_fls_free_for_trace)) {
    return "fls-free";
  }
  if (function == reinterpret_cast<std::uintptr_t>(&release_record)) {
    return "record-release";
  }
  if (function == 0U) return "null";
  return hex32(static_cast<std::uint32_t>(function));
}

inline std::string record_hex() {
  std::ostringstream text;
  text << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : record_storage) {
    text << std::setw(2) << static_cast<unsigned>(byte);
  }
  return text.str();
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  current = vector;
  events.clear();
  fls_index = -1;
  record_storage.fill(0xA5);

  reset_autodll_thread_initialization_dependencies();
  auto& hooks = autodll_thread_initialization_dependencies();
  hooks.fls_index = &fls_index;
  hooks.initialize_lock_table = &initialize_locks;
  hooks.terminate_thread_state = &terminate_thread_state;
  hooks.load_library = &load_library;
  hooks.get_proc_address = &get_proc_address;
  hooks.allocate_record = &allocate_record;
  hooks.get_current_thread_id = &get_current_thread_id;
  hooks.fls_alloc = vector.preinstalled_fls ? &fls_alloc : nullptr;
  hooks.fls_get_value = vector.preinstalled_fls ? &fls_get : nullptr;
  hooks.fls_set_value = vector.preinstalled_fls ? &fls_set : nullptr;
  hooks.fls_free = vector.preinstalled_fls ? &fls_free : nullptr;
  hooks.tls_alloc_fallback = &tls_alloc;
  hooks.tls_get_value_fallback = &tls_get;
  hooks.tls_set_value_fallback = &tls_set;
  hooks.tls_free_fallback = &tls_free;
  hooks.record_release_callback = &release_record;

  const auto result = initialize_autodll_thread_runtime();
  const auto slots = function_label(
      reinterpret_cast<std::uintptr_t>(hooks.fls_alloc)) + ':' +
      function_label(reinterpret_cast<std::uintptr_t>(hooks.fls_get_value)) + ':' +
      function_label(reinterpret_cast<std::uintptr_t>(hooks.fls_set_value)) + ':' +
      function_label(reinterpret_cast<std::uintptr_t>(hooks.fls_free));
  reset_autodll_thread_initialization_dependencies();

  return vector.name + '|' + events + "result=" + hex32(result) +
         ";index=" + hex32(static_cast<std::uint32_t>(fls_index)) +
         ";slots=" + slots + ";record=" + record_hex() + ';';
}

}  // namespace detail

inline std::string run(const Vector& vector) { return detail::run(vector); }

}  // namespace autodll_thread_initialization_test_support
