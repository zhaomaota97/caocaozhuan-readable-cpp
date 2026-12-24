#pragma once

#include <caocao/native/autodll_runtime_dispatch.hpp>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllRuntimeDispatchVector {
  std::string name;
  std::string operations;
  std::string expected;
};

namespace autodll_runtime_dispatch_test_support {

inline std::vector<AutoDllRuntimeDispatchVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open AutoDLL dispatch vectors");
  std::vector<AutoDllRuntimeDispatchVector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 3> fields;
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    vectors.push_back({fields[0], fields[1], fields[2]});
  }
  return vectors;
}

namespace detail {

inline std::string events;
inline std::uint32_t exception_result = 0;
inline std::array<caocao::native::AutoDllCallback, 3> callback_slots{};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline std::uint32_t __cdecl notify_thread(
    void* payload, std::uint32_t first, std::uint32_t second) {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(payload));
  events += "thread:" + hex32(value) + ':' + hex32(first) + ':' +
            hex32(second) + ';';
  return 0xABC00000U | (value & 0xFFFFU);
}

inline std::uint32_t __cdecl handle_exception(
    std::uint32_t code, void* record) {
  events += "exception:" + hex32(code) + ':' + hex32(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(record))) +
      ';';
  return exception_result;
}

inline std::uint32_t __cdecl callback_a() {
  events += "callback-a;";
  return 0x11110001U;
}

inline std::uint32_t __cdecl callback_b() {
  events += "callback-b;";
  return 0x22220002U;
}

inline std::vector<std::string> fields(const std::string& operation) {
  std::vector<std::string> result;
  std::stringstream stream(operation);
  std::string field;
  while (std::getline(stream, field, ':')) result.push_back(field);
  return result;
}

inline void execute(const std::string& operation, std::uint32_t& result) {
  using namespace caocao::native;
  const auto parts = fields(operation);
  if (parts[0] == "dispatchPayload") {
    const auto payload = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(parse_hex(parts[1])));
    result = notify_autodll_thread_with_payload(payload);
  } else if (parts[0] == "dispatchEmpty") {
    result = notify_autodll_empty_thread();
  } else if (parts[0] == "callbackRange") {
    callback_slots.fill(nullptr);
    const auto count = static_cast<std::size_t>(parse_hex(parts[1]));
    if (count > callback_slots.size()) {
      throw std::runtime_error("callback range exceeds fixture storage");
    }
    for (std::size_t index = 0; index < parts[2].size(); ++index) {
      if (parts[2][index] == 'a') callback_slots[index] = &callback_a;
      if (parts[2][index] == 'b') callback_slots[index] = &callback_b;
    }
    result = invoke_autodll_callback_range(
        callback_slots.data(), callback_slots.data() + count);
  } else if (parts[0] == "classifyException") {
    exception_result = parse_hex(parts[1]);
    const auto record = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(parse_hex(parts[3])));
    result = classify_autodll_cxx_exception(parse_hex(parts[2]), record);
  } else if (parts[0] == "translateException") {
    result = translate_autodll_exception_code(parse_hex(parts[1]));
  } else {
    throw std::runtime_error("unknown AutoDLL dispatch operation");
  }
}

}  // namespace detail

inline std::string run(const AutoDllRuntimeDispatchVector& vector) {
  using namespace caocao::native;
  detail::events.clear();
  detail::exception_result = 0;
  detail::callback_slots.fill(nullptr);
  reset_autodll_runtime_dispatch_dependencies();
  auto& dependencies = autodll_runtime_dispatch_dependencies();
  dependencies.notify_thread_event = &detail::notify_thread;
  dependencies.handle_cxx_exception = &detail::handle_exception;

  std::uint32_t result = 0xFFFFFFFFU;
  std::size_t start = 0;
  while (start < vector.operations.size()) {
    const auto end = vector.operations.find(';', start);
    detail::execute(vector.operations.substr(
        start, end == std::string::npos ? std::string::npos : end - start),
        result);
    if (end == std::string::npos) break;
    start = end + 1;
  }

  return vector.name + ' ' + detail::hex32(result) + " events=" +
         detail::events;
}

}  // namespace autodll_runtime_dispatch_test_support
