#pragma once

#include <caocao/native/koeicda_crt.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct Vector {
  std::string name;
  std::string operations;
  std::uint32_t initial_error;
  std::string expected;
};

namespace koeicda_crt_test_support {

// Vector parsing follows the tab-separated differential corpus.
inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open CRT vectors");
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 4> fields;
    std::istringstream row(line);
    for (auto& field : fields) {
      if (!std::getline(row, field, '\t')) {
        throw std::runtime_error("invalid CRT vector");
      }
    }
    vectors.push_back({fields[0], fields[1],
                       static_cast<std::uint32_t>(
                           std::stoul(fields[2], nullptr, 16)),
                       fields[3]});
  }
  return vectors;
}

namespace detail {

inline std::string events;
inline std::string returns;
inline caocao::native::KoeicdaThreadData* thread_data = nullptr;
inline std::array<std::uint8_t, 32> critical_section_storage{};
inline std::array<caocao::native::KoeicdaCrtTerminator, 4> terminators{};

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline void append_event(const std::string& event) {
  events += event;
  events += ';';
}

inline void __cdecl record_lock(int number) noexcept {
  append_event("lock:" + hex32(static_cast<std::uint32_t>(number)));
}

inline void __cdecl record_unlock(int number) noexcept {
  append_event("unlock:" + hex32(static_cast<std::uint32_t>(number)));
}

inline void __cdecl record_exit(
    int code, int terminate_quickly, int retain_caller) noexcept {
  append_event("exit:" + hex32(static_cast<std::uint32_t>(code)) + ':' +
               hex32(static_cast<std::uint32_t>(terminate_quickly)) + ':' +
               hex32(static_cast<std::uint32_t>(retain_caller)));
}

inline caocao::native::KoeicdaThreadData* __cdecl
record_get_thread_data() noexcept {
  append_event("getptd");
  return thread_data;
}

inline void __cdecl record_terminator_one() noexcept {
  append_event("terminator-one");
}

inline void __cdecl record_terminator_two() noexcept {
  append_event("terminator-two");
}

inline void __stdcall record_leave_critical_section(void* section) noexcept {
  const auto offset = static_cast<const std::uint8_t*>(section) -
                      critical_section_storage.data();
  append_event("leave-section:" + hex32(static_cast<std::uint32_t>(offset)));
}

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint32_t> parse_words(
    const std::string& text, int base, char separator) {
  std::vector<std::uint32_t> words;
  std::istringstream stream(text);
  std::string field;
  while (std::getline(stream, field, separator)) {
    words.push_back(static_cast<std::uint32_t>(
        std::stoul(field, nullptr, base)));
  }
  return words;
}

inline void add_return(std::uint32_t value) {
  if (!returns.empty()) returns += ',';
  returns += hex32(value);
}

inline int parse_code(const std::string& text) {
  return static_cast<int>(std::stol(text));
}

inline void call_operation(const std::string& operation) {
  using namespace caocao::native;
  if (operation == "lock8") {
    acquire_file_io_lock();
  } else if (operation == "unlock8") {
    release_file_io_lock();
  } else if (operation.rfind("exit:", 0) == 0) {
    exit_with_code(parse_code(operation.substr(5)));
  } else if (operation == "cexit") {
    close_runtime_and_exit();
  } else if (operation == "initptd") {
    initialize_thread_data(thread_data);
  } else if (operation == "unlock13") {
    release_crt_lock_13();
  } else if (operation == "unlock12") {
    release_crt_lock_12();
  } else if (operation == "unlockHeapFree") {
    release_heap_lock_after_free();
  } else if (operation == "unlockHeapCalloc") {
    release_heap_lock_after_calloc();
  } else if (operation == "unlockHeapMalloc") {
    release_heap_lock_after_malloc();
  } else if (operation == "unlockHeapReallocation") {
    release_heap_lock_after_reallocation();
  } else if (operation == "unlockHeapReallocationCommit") {
    release_heap_lock_after_reallocation_commit();
  } else if (operation == "errno") {
    const auto* expected = reinterpret_cast<const std::uint32_t*>(
        reinterpret_cast<const std::uint8_t*>(thread_data) + 8);
    const auto* actual = thread_error_number();
    if (!returns.empty()) returns += ',';
    returns += actual == expected ? "ptr+8" : "ptr-mismatch";
  } else if (operation.rfind("terminator:", 0) == 0) {
    const auto fields = parse_words(operation.substr(11), 16, ':');
    if (fields.size() != 2 || fields[0] >= terminators.size()) {
      throw std::runtime_error("invalid terminator vector");
    }
    terminators[fields[0]] = fields[1] == 1
                                 ? &record_terminator_one
                                 : fields[1] == 2
                                       ? &record_terminator_two
                                       : nullptr;
  } else if (operation.rfind("initterm:", 0) == 0) {
    const auto fields = parse_words(operation.substr(9), 16, ':');
    if (fields.size() != 2 || fields[0] > fields[1] ||
        fields[1] > terminators.size()) {
      throw std::runtime_error("invalid initterm vector");
    }
    call_crt_terminators(terminators.data() + fields[0],
                         terminators.data() + fields[1]);
  } else if (operation.rfind("cp:", 0) == 0) {
    add_return(code_page_to_locale_id(parse_word(operation.substr(3))));
  } else if (operation.rfind("indexedSection:", 0) == 0) {
    const auto fields = parse_words(operation.substr(15), 16, ':');
    if (fields.size() != 2 || fields[0] >= 18 || fields[1] >= 32) {
      throw std::runtime_error("invalid indexed-section vector");
    }
    koeicda_crt_dependencies().critical_sections[fields[0] * 2] =
        critical_section_storage.data() + fields[1];
  } else if (operation.rfind("unlockIndexed:", 0) == 0) {
    release_indexed_critical_section(static_cast<int>(
        parse_word(operation.substr(14))));
  } else {
    throw std::runtime_error("unknown operation: " + operation);
  }
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  detail::events.clear();
  detail::returns.clear();
  KoeicdaThreadData data{};
  detail::thread_data = &data;
  detail::critical_section_storage.fill(0);
  detail::terminators.fill(nullptr);
  *reinterpret_cast<std::uint32_t*>(
      reinterpret_cast<std::uint8_t*>(&data) + 8) = vector.initial_error;

  reset_koeicda_crt_dependencies();
  auto& hooks = koeicda_crt_dependencies();
  hooks.lock = &detail::record_lock;
  hooks.unlock = &detail::record_unlock;
  hooks.exit = &detail::record_exit;
  hooks.get_thread_data = &detail::record_get_thread_data;
  hooks.leave_critical_section = &detail::record_leave_critical_section;
  hooks.critical_sections.fill(nullptr);

  std::size_t start = 0;
  while (start < vector.operations.size()) {
    const auto end = vector.operations.find(';', start);
    detail::call_operation(vector.operations.substr(
        start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }

  const auto error = *reinterpret_cast<const std::uint32_t*>(
      reinterpret_cast<const std::uint8_t*>(&data) + 8);
  std::ostringstream output;
  output << vector.name << " returns="
         << (detail::returns.empty() ? "-" : detail::returns)
         << " events=" << detail::events << " state=error:"
         << detail::hex32(error) << ",seed:" << detail::hex32(data.random_seed)
         << ",init:" << detail::hex32(data.initializer_address);
  reset_koeicda_crt_dependencies();
  detail::thread_data = nullptr;
  return output.str();
}

}  // namespace koeicda_crt_test_support
