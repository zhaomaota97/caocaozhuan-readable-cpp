#pragma once

#include <caocao/native/action_ready_check.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_ready_check_test_support {

struct Vector {
  std::string name;
  std::uint32_t global_gate = 0;
  std::uint8_t byte608 = 0;
  std::uint32_t ratio = 0;
  std::uint8_t random = 0;
};

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 5> fields{};
    std::size_t start = 0;
    for (std::size_t field = 0; field < fields.size(); ++field) {
      const auto end = line.find('\t', start);
      fields[field] = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1;
    }
    result.push_back({
        fields[0],
        static_cast<std::uint32_t>(std::stoul(fields[1], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[2], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[3], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[4], nullptr, 16)),
    });
  }
  return result;
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t __cdecl global_gate() noexcept {
  return context().vector->global_gate;
}

inline std::uint32_t __fastcall ratio(void*, void*) noexcept {
  const auto value = context().vector->ratio;
  context().events += "ratio:" + hex32(value) + ';';
  return value;
}

inline std::uint8_t __cdecl random(std::uint32_t threshold) noexcept {
  context().events += "random:" + hex32(threshold) + ';';
  return context().vector->random;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  std::array<std::uint8_t, 0x620> receiver{};
  receiver[1] = 0xA5U;
  receiver[0x10] = 0x37U;
  const std::uint32_t nonzero = 0xA1B2C3D4U;
  std::memcpy(receiver.data() + 0x604, &nonzero, sizeof(nonzero));
  receiver[0x608] = vector.byte608;

  caocao::native::action_ready_check_dependencies() = {
      &global_gate,
      &ratio,
      &random,
  };
  const auto result = caocao::native::check_action_ready_406181(
      receiver.data(), nullptr);
  caocao::native::reset_action_ready_check_dependencies();

  std::uint32_t flag604 = 0U;
  std::memcpy(&flag604, receiver.data() + 0x604, sizeof(flag604));
  return "name=" + vector.name + " result=" + hex32(result) + " first=" +
      hex32(receiver[1]) + " flag604=" + hex32(flag604) + " events=" +
      current.events;
}

}  // namespace action_ready_check_test_support
