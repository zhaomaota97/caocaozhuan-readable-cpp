#pragma once

#include <caocao/native/autodll_crt_startup.hpp>
#include <caocao/native/autodll_locks.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

struct AutoDllLockVector {
  std::string name;
  std::string operations;
  std::string expected;
};

namespace autodll_lock_test_support {

inline std::vector<AutoDllLockVector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open AutoDLL lock vectors");
  std::vector<AutoDllLockVector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 3> fields;
    std::istringstream row(line);
    for (auto& field : fields) {
      if (!std::getline(row, field, '\t')) {
        throw std::runtime_error("invalid AutoDLL lock vector");
      }
    }
    vectors.push_back({fields[0], fields[1], fields[2]});
  }
  return vectors;
}

namespace detail {

inline std::array<std::uint8_t, 0x1000> buffer{};
inline std::string events;
inline std::uint32_t rtl_target_frame = 0xFFFFFFFFU;
inline std::uint32_t rtl_target_ip = 0xFFFFFFFFU;
inline std::uint32_t rtl_exception_record = 0xFFFFFFFFU;
inline std::uint32_t rtl_return_value = 0xFFFFFFFFU;
inline std::int32_t fls_index = -1;
inline std::uint32_t last_error = 0;
inline std::uint32_t allocation_cursor = 0x300;
inline bool allocation_fails = false;
inline std::string initialization_pattern;
inline std::size_t initialization_index = 0;
inline bool resolve_module_succeeds = true;
inline bool resolve_proc_succeeds = true;
inline std::uint32_t initialize_spin_result = 1;
inline bool initialize_spin_raises_no_memory = false;

inline void __cdecl local_unwind_continuation() noexcept {}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline std::uint32_t offset_of(const void* pointer) {
  if (pointer == nullptr) return 0xFFFFFFFFU;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(buffer.data()));
}

inline void* pointer_at(std::uint32_t offset) {
  return offset == 0xFFFFFFFFU ? nullptr : buffer.data() + offset;
}

inline void add_event(const std::string& event) {
  events += event + ';';
}

inline std::string lock_pointer_text(void* pointer) {
  if (pointer != nullptr) {
    const auto& storage = caocao::native::autodll_lock_dependencies()
                              .state->section_storage;
    for (std::size_t slot = 0; slot < storage.size(); ++slot) {
      if (pointer == storage[slot].data()) {
        return "storage:" + std::to_string(slot);
      }
    }
  }
  return hex32(offset_of(pointer));
}

inline void __stdcall record_enter_critical_section(void* section) noexcept {
  add_event("enter:" + lock_pointer_text(section));
}

inline void __stdcall record_leave_critical_section(void* section) noexcept {
  add_event("leave:" + lock_pointer_text(section));
}

inline std::uint32_t __cdecl record_initialize_critical_section(
    void* section, std::uint32_t spin_count) noexcept {
  const bool succeeds = initialization_index < initialization_pattern.size() &&
                        initialization_pattern[initialization_index++] == '1';
  add_event("initialize:" + lock_pointer_text(section) + ':' +
            hex32(spin_count) + ':' + (succeeds ? "1" : "0"));
  return succeeds ? 1U : 0U;
}

inline void __stdcall record_delete_critical_section(void* section) noexcept {
  add_event("delete:" + lock_pointer_text(section));
}

inline void __cdecl record_free_lock_storage(void* allocation) noexcept {
  add_event("free:" + lock_pointer_text(allocation));
}

inline void* __cdecl record_allocate_lock_storage(
    std::uint32_t size) noexcept {
  if (allocation_fails) {
    add_event("allocate:" + hex32(size) + ":ffffffff");
    return nullptr;
  }
  void* allocation = buffer.data() + allocation_cursor;
  add_event("allocate:" + hex32(size) + ':' + hex32(allocation_cursor));
  allocation_cursor += 0x20;
  return allocation;
}

inline std::uint32_t* __cdecl record_get_last_error() noexcept {
  return &last_error;
}

inline void __cdecl record_invalid_parameter(std::uint32_t parameter) noexcept {
  add_event("invalid:" + hex32(parameter));
}

inline void __cdecl record_unwind_lock_initialization(
    std::int32_t disposition, void* frame) noexcept {
  (void)disposition;
  (void)frame;
  add_event("cleanup");
}

inline void __stdcall record_free_fls(std::uint32_t index) noexcept {
  add_event("fls-free:" + hex32(index));
}

inline void __stdcall record_rtl_unwind(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept {
  const auto ip = target_ip ==
                          caocao::native::autodll_lock_dependencies()
                              .local_unwind_continuation
                      ? std::string("continuation")
                      : hex32(offset_of(target_ip));
  add_event("rtl-unwind:" + hex32(offset_of(target_frame)) + ':' +
            ip + ':' + hex32(offset_of(exception_record)) + ':' +
            hex32(offset_of(return_value)));
}

inline std::uintptr_t __stdcall record_get_module_handle(
    const char* name) noexcept {
  add_event(std::string("module:") + name);
  return resolve_module_succeeds ? 0x800U : 0U;
}

inline std::uint32_t __stdcall record_initialize_spin(
    void* section, std::uint32_t spin_count) noexcept;

inline std::uintptr_t __stdcall record_get_proc_address(
    std::uintptr_t module, const char* name) noexcept {
  add_event("proc:" + hex32(static_cast<std::uint32_t>(module)) + ':' + name);
  return resolve_proc_succeeds
             ? reinterpret_cast<std::uintptr_t>(&record_initialize_spin)
             : 0U;
}

inline void __stdcall record_set_last_error(std::uint32_t error) noexcept {
  last_error = error;
  add_event("last-error:" + hex32(error));
}

inline std::uint32_t __stdcall record_initialize_critical_section_without_spin(
    void* section, std::uint32_t spin_count) noexcept {
  add_event("fallback:" + lock_pointer_text(section) + ':' +
            hex32(spin_count));
  return 2U;
}

inline std::uint32_t __stdcall record_initialize_spin(
    void* section, std::uint32_t spin_count) noexcept {
  add_event("spin:" + lock_pointer_text(section) + ':' +
            hex32(spin_count));
  if (initialize_spin_raises_no_memory) {
    ::RaiseException(0xC0000017U, 0U, 0U, nullptr);
  }
  return initialize_spin_result;
}

inline std::uint32_t call_operation(const std::string& operation) {
  using namespace caocao::native;
  std::uint32_t result = 0xFFFFFFFFU;
  if (operation == "dummy") {
    autodll_dummy_export();
  } else if (operation == "acquireLock8") {
    acquire_autodll_lock_8();
  } else if (operation.rfind("acquireIndexed:", 0) == 0) {
    acquire_autodll_lock(static_cast<std::uint32_t>(std::stoul(
        operation.substr(15), nullptr, 16)));
  } else if (operation.rfind("initializeLockSlot:", 0) == 0) {
    result = initialize_autodll_lock_slot(static_cast<std::uint32_t>(
        std::stoul(operation.substr(19), nullptr, 16)));
  } else if (operation.rfind("setAllocFail:", 0) == 0) {
    allocation_fails = operation.substr(13) != "0";
  } else if (operation.rfind("setHeapType:", 0) == 0) {
    autodll_platform_type_fallback() =
        static_cast<std::uint32_t>(std::stoul(operation.substr(12), nullptr,
                                              16));
  } else if (operation.rfind("setResolved:", 0) == 0) {
    autodll_lock_dependencies().state->resolved_initialize_critical_section =
        operation.substr(12) == "0"
            ? 0U
            : reinterpret_cast<std::uintptr_t>(&record_initialize_spin);
  } else if (operation.rfind("setResolveModule:", 0) == 0) {
    resolve_module_succeeds = operation.substr(17) != "0";
  } else if (operation.rfind("setResolveProc:", 0) == 0) {
    resolve_proc_succeeds = operation.substr(15) != "0";
  } else if (operation.rfind("setInitSpinResult:", 0) == 0) {
    initialize_spin_result = static_cast<std::uint32_t>(std::stoul(
        operation.substr(18), nullptr, 16));
  } else if (operation.rfind("setInitSpinRaise:", 0) == 0) {
    initialize_spin_raises_no_memory = operation.substr(17) != "0";
  } else if (operation.rfind("callInitSpin:", 0) == 0) {
    const auto separator = operation.find(':', 13);
    const auto offset = static_cast<std::uint32_t>(std::stoul(
        operation.substr(13, separator - 13), nullptr, 16));
    const auto spin = static_cast<std::uint32_t>(std::stoul(
        operation.substr(separator + 1), nullptr, 16));
    result = initialize_autodll_critical_section_and_spin_count(
        pointer_at(offset), spin);
  } else if (operation == "initLockTable") {
    initialization_pattern.clear();
    initialization_index = 0;
  } else if (operation.rfind("initLockTable:", 0) == 0) {
    initialization_pattern = operation.substr(14);
    initialization_index = 0;
  } else if (operation == "initializeLockTable") {
    result = initialize_autodll_lock_table();
  } else if (operation == "destroyLockTable") {
    destroy_autodll_lock_table();
  } else if (operation == "releaseLock8Primary") {
    release_autodll_lock_8();
  } else if (operation == "releaseLock13Primary") {
    release_autodll_lock_13();
  } else if (operation == "releaseLock12Primary") {
    release_autodll_lock_12();
  } else if (operation == "releaseLock4A") {
    release_autodll_lock_4_variant_a();
  } else if (operation == "releaseLock4B") {
    release_autodll_lock_4_variant_b();
  } else if (operation == "releaseLock10") {
    release_autodll_lock_10();
  } else if (operation == "releaseLock8B") {
    release_autodll_lock_8_variant_b();
  } else if (operation == "releaseLock12B") {
    release_autodll_lock_12_variant_b();
  } else if (operation == "releaseLock13B") {
    release_autodll_lock_13_variant_b();
  } else if (operation == "releaseLock4C") {
    release_autodll_lock_4_variant_c();
  } else if (operation == "releaseLock4D") {
    release_autodll_lock_4_variant_d();
  } else if (operation == "releaseLock4E") {
    release_autodll_lock_4_variant_e();
  } else if (operation.rfind("releaseIndexed:", 0) == 0) {
    release_autodll_lock(static_cast<std::uint32_t>(std::stoul(
        operation.substr(15), nullptr, 16)));
  } else if (operation.rfind("setLock:", 0) == 0) {
    const auto separator = operation.find(':', 8);
    const auto index = static_cast<std::size_t>(std::stoul(
        operation.substr(8, separator - 8), nullptr, 16));
    const auto offset = static_cast<std::uint32_t>(std::stoul(
        operation.substr(separator + 1), nullptr, 16));
    if (index >= autodll_lock_dependencies().state->entries.size()) {
      throw std::runtime_error("invalid AutoDLL lock index");
    }
    autodll_lock_dependencies().state->entries[index].section =
        pointer_at(offset);
  } else if (operation.rfind("setLockFlags:", 0) == 0) {
    const auto separator = operation.find(':', 13);
    const auto index = static_cast<std::size_t>(std::stoul(
        operation.substr(13, separator - 13), nullptr, 16));
    const auto flags = static_cast<std::uint32_t>(std::stoul(
        operation.substr(separator + 1), nullptr, 16));
    autodll_lock_dependencies().state->entries[index].flags = flags;
  } else if (operation == "rtlUnwind") {
    autodll_rtl_unwind(pointer_at(rtl_target_frame),
                       pointer_at(rtl_target_ip),
                       pointer_at(rtl_exception_record),
                       pointer_at(rtl_return_value));
  } else if (operation.rfind("setFlsIndex:", 0) == 0) {
    fls_index = static_cast<std::int32_t>(std::stoul(
        operation.substr(12), nullptr, 16));
  } else if (operation == "terminateThreadState") {
    terminate_autodll_thread_state();
  } else if (operation.rfind("localUnwind:", 0) == 0) {
    unwind_autodll_local_frame(pointer_at(static_cast<std::uint32_t>(
        std::stoul(operation.substr(12), nullptr, 16))));
  } else if (operation.rfind("setRtl:", 0) == 0) {
    const auto values = operation.substr(7);
    std::array<std::uint32_t*, 4> fields = {
        &rtl_target_frame, &rtl_target_ip, &rtl_exception_record,
        &rtl_return_value};
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto end = values.find(':', start);
      *fields[index] = static_cast<std::uint32_t>(std::stoul(
          values.substr(start, end == std::string::npos
                                   ? std::string::npos : end - start),
          nullptr, 16));
      start = end == std::string::npos ? values.size() : end + 1;
    }
  } else {
    throw std::runtime_error("unknown AutoDLL lock operation: " + operation);
  }
  return result;
}

inline std::string lock_state_text() {
  std::string text = "locks=";
  bool first = true;
  const auto& entries = caocao::native::autodll_lock_dependencies()
                            .state->entries;
  for (std::size_t index = 0; index < entries.size(); ++index) {
    if (entries[index].section == nullptr) continue;
    if (!first) text += ',';
    first = false;
    const auto pointer = lock_pointer_text(entries[index].section);
    text += std::to_string(index) + ':' + pointer + ':' +
            hex32(entries[index].flags);
  }
  if (first) text += "none";
  return text;
}

}  // namespace detail

inline std::string run(const AutoDllLockVector& vector) {
  using namespace caocao::native;
  detail::buffer.fill(0x5A);
  detail::events.clear();
  detail::rtl_target_frame = 0xFFFFFFFFU;
  detail::rtl_target_ip = 0xFFFFFFFFU;
  detail::rtl_exception_record = 0xFFFFFFFFU;
  detail::rtl_return_value = 0xFFFFFFFFU;
  detail::fls_index = -1;
  detail::last_error = 0;
  detail::allocation_cursor = 0x300;
  detail::allocation_fails = false;
  detail::initialization_pattern.clear();
  detail::initialization_index = 0;
  detail::resolve_module_succeeds = true;
  detail::resolve_proc_succeeds = true;
  detail::initialize_spin_result = 1;
  detail::initialize_spin_raises_no_memory = false;
  autodll_platform_type_fallback() = 0U;
  reset_autodll_lock_dependencies();
  auto& dependencies = autodll_lock_dependencies();
  dependencies.enter_critical_section =
      &detail::record_enter_critical_section;
  dependencies.leave_critical_section =
      &detail::record_leave_critical_section;
  dependencies.initialize_critical_section =
      &detail::record_initialize_critical_section;
  dependencies.delete_critical_section =
      &detail::record_delete_critical_section;
  dependencies.free_lock_storage = &detail::record_free_lock_storage;
  dependencies.allocate_lock_storage =
      &detail::record_allocate_lock_storage;
  dependencies.get_last_error = &detail::record_get_last_error;
  dependencies.invalid_parameter = &detail::record_invalid_parameter;
  dependencies.unwind_lock_initialization =
      &detail::record_unwind_lock_initialization;
  dependencies.free_fls = &detail::record_free_fls;
  dependencies.rtl_unwind = &detail::record_rtl_unwind;
  dependencies.fls_index = &detail::fls_index;
  dependencies.local_unwind_continuation =
      &detail::local_unwind_continuation;
  dependencies.get_module_handle = &detail::record_get_module_handle;
  dependencies.get_proc_address = &detail::record_get_proc_address;
  dependencies.set_last_error = &detail::record_set_last_error;
  dependencies.initialize_critical_section_without_spin =
      &detail::record_initialize_critical_section_without_spin;

  std::size_t start = 0;
  std::uint32_t result = 0xFFFFFFFFU;
  while (start < vector.operations.size()) {
    const auto end = vector.operations.find(';', start);
    result = detail::call_operation(vector.operations.substr(
        start, end == std::string::npos
                   ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }

  std::ostringstream output;
  output << vector.name << " returns="
         << (result == 0xFFFFFFFFU ? "-" : detail::hex32(result))
         << " events=" << detail::events
         << " state=" << detail::lock_state_text()
         << " fls=" << detail::hex32(
                static_cast<std::uint32_t>(detail::fls_index))
         << " errno=" << detail::hex32(detail::last_error);
  reset_autodll_lock_dependencies();
  return output.str();
}

}  // namespace autodll_lock_test_support
