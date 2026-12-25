#pragma once

#include <caocao/native/autodll_thread_record.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllThreadRecordVector {
  std::string name;
  std::uint32_t tls_index;
  bool existing_record;
  bool allocation_succeeds;
  bool installation_succeeds;
  std::uint32_t saved_error;
  std::uint32_t current_thread_id;
  std::uint8_t prefill;
  std::string expected;
};

namespace autodll_thread_record_test_support {

inline std::vector<AutoDllThreadRecordVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open thread-record vectors");
  std::vector<AutoDllThreadRecordVector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 9> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    vectors.push_back({
        fields[0],
        static_cast<std::uint32_t>(std::stoul(fields[1], nullptr, 16)),
        fields[2] == "hit",
        fields[3] == "success",
        fields[4] == "success",
        static_cast<std::uint32_t>(std::stoul(fields[5], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[6], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[7], nullptr, 16)),
        fields[8],
    });
  }
  return vectors;
}

namespace detail {

inline std::array<std::uint8_t, 0x8C> existing_storage{};
inline std::array<std::uint8_t, 0x8C> allocated_storage{};
inline std::string events;
inline bool existing_hit = false;
inline bool allocation_succeeds = false;
inline bool installation_succeeds = false;
inline std::uint32_t saved_error = 0;
inline std::uint32_t current_thread_id = 0;

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline std::string pointer_tag(void* pointer) {
  if (pointer == existing_storage.data()) return "existing";
  if (pointer == allocated_storage.data()) return "allocated";
  if (pointer == nullptr) return "null";
  return "other";
}

inline std::uint32_t __stdcall get_last_error() noexcept {
  events += "last-error-get:" + hex32(saved_error) + ';';
  return saved_error;
}

inline void* __stdcall get_tls_value(std::uint32_t index) noexcept {
  events += "tls-get:" + hex32(index) + ':' +
            (existing_hit ? "hit" : "miss") + ';';
  return existing_hit ? existing_storage.data() : nullptr;
}

inline void* __cdecl calloc_record(
    std::uint32_t count, std::uint32_t size) noexcept {
  events += "calloc:" + hex32(count) + ':' + hex32(size) + ':';
  if (!allocation_succeeds) {
    events += "null;";
    return nullptr;
  }
  events += "allocated;";
  return reinterpret_cast<caocao::native::AutoDllThreadRecord*>(
      allocated_storage.data());
}

inline void __cdecl runtime_error(std::uint32_t message) noexcept {
  events += "runtime-error:" + hex32(message) + ';';
}

inline std::uint32_t __stdcall set_tls_value(
    std::uint32_t index, void* value) noexcept {
  const auto result = installation_succeeds ? 1U : 0U;
  events += "tls-set:" + hex32(index) + ':' + pointer_tag(value) +
            ':' + hex32(result) + ';';
  return result;
}

inline std::uint32_t __stdcall get_current_thread_id() noexcept {
  events += "thread-id:" + hex32(current_thread_id) + ';';
  return current_thread_id;
}

inline void __stdcall set_last_error(std::uint32_t error) noexcept {
  events += "last-error-set:" + hex32(error) + ';';
}

}  // namespace detail

inline std::string run(const AutoDllThreadRecordVector& vector) {
  using namespace caocao::native;
  detail::events.clear();
  detail::existing_storage.fill(vector.prefill);
  detail::allocated_storage.fill(vector.prefill);
  detail::existing_hit = vector.existing_record;
  detail::allocation_succeeds = vector.allocation_succeeds;
  detail::installation_succeeds = vector.installation_succeeds;
  detail::saved_error = vector.saved_error;
  detail::current_thread_id = vector.current_thread_id;

  reset_autodll_thread_record_dependencies();
  auto& hooks = autodll_thread_record_dependencies();
  auto tls_index = static_cast<std::int32_t>(vector.tls_index);
  hooks.tls_index = &tls_index;
  hooks.get_last_error = &detail::get_last_error;
  hooks.get_tls_value = &detail::get_tls_value;
  hooks.calloc_record = &detail::calloc_record;
  hooks.report_runtime_error = &detail::runtime_error;
  hooks.set_tls_value = &detail::set_tls_value;
  hooks.get_current_thread_id = &detail::get_current_thread_id;
  hooks.set_last_error = &detail::set_last_error;
  hooks.exception_records = reinterpret_cast<void*>(std::uintptr_t{0x100090A0U});

  auto* const result = get_or_create_autodll_thread_record();
  std::ostringstream output;
  output << vector.name << " return=" << detail::pointer_tag(result)
         << " events=" << detail::events;
  if (result != nullptr) {
    output << " record=" << detail::hex32(result->thread_id) << ':'
           << detail::hex32(result->thread_handle) << ':'
           << detail::hex32(result->random_seed) << ':'
           << detail::hex32(static_cast<std::uint32_t>(
                  reinterpret_cast<std::uintptr_t>(result->exception_records)))
           << ':' << detail::hex32(result->opaque_08.front()) << ':'
           << detail::hex32(result->reserved_58.front());
  }
  reset_autodll_thread_record_dependencies();
  return output.str();
}

}  // namespace autodll_thread_record_test_support
