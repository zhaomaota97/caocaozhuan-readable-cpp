#pragma once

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

inline void __stdcall record_leave_critical_section(void* section) noexcept {
  add_event("leave:" + hex32(offset_of(section)));
}

inline void __stdcall record_rtl_unwind(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept {
  add_event("rtl-unwind:" + hex32(offset_of(target_frame)) + ':' +
            hex32(offset_of(target_ip)) + ':' +
            hex32(offset_of(exception_record)) + ':' +
            hex32(offset_of(return_value)));
}

inline void call_operation(const std::string& operation) {
  using namespace caocao::native;
  if (operation == "dummy") {
    autodll_dummy_export();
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
  } else if (operation == "rtlUnwind") {
    autodll_rtl_unwind(pointer_at(rtl_target_frame),
                       pointer_at(rtl_target_ip),
                       pointer_at(rtl_exception_record),
                       pointer_at(rtl_return_value));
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
    text += std::to_string(index) + ':' + hex32(offset_of(entries[index].section));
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
  reset_autodll_lock_dependencies();
  auto& dependencies = autodll_lock_dependencies();
  dependencies.leave_critical_section =
      &detail::record_leave_critical_section;
  dependencies.rtl_unwind = &detail::record_rtl_unwind;

  std::size_t start = 0;
  while (start < vector.operations.size()) {
    const auto end = vector.operations.find(';', start);
    detail::call_operation(vector.operations.substr(
        start, end == std::string::npos
                   ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }

  std::ostringstream output;
  output << vector.name << " returns=- events=" << detail::events
         << " state=" << detail::lock_state_text();
  reset_autodll_lock_dependencies();
  return output.str();
}

}  // namespace autodll_lock_test_support
