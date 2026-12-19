#pragma once

#include <caocao/native/timing_wait.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace timing_wait_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t deadline = 0;
  std::uint32_t amount = 0;
  std::uint32_t tick_seed = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint32_t tick_index = 0;
  std::uint32_t pump_count = 0;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t __cdecl record_tick() noexcept {
  auto& current = context();
  const auto value = current.vector->tick_seed + current.tick_index * 17U;
  ++current.tick_index;
  return value;
}

inline void __cdecl record_pump() noexcept {
  ++context().pump_count;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open timing vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("timing vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 5U) {
      throw std::runtime_error("malformed timing vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(1);
    vector.deadline = number(2);
    vector.amount = number(3);
    vector.tick_seed = number(4);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.tick_index = 0;
  current.pump_count = 0;
  set_timing_tick_entry(&record_tick);
  set_timing_pump_entry(&record_pump);

  std::uint32_t object_deadline = vector.deadline;
  std::uint32_t epoch = vector.deadline;
  std::uint32_t result = 0;
  set_timing_epoch_4b1b1c(vector.deadline);
  if (vector.operation == 0x42c4acU) {
    capture_timing_epoch_42c4ac();
    epoch = timing_epoch_4b1b1c();
  } else if (vector.operation == 0x42c4bbU) {
    result = elapsed_timing_ticks_42c4bb();
  } else if (vector.operation == 0x42c45fU) {
    set_timing_deadline_42c45f(&object_deadline, nullptr, vector.amount);
  } else if (vector.operation == 0x403340U) {
    set_timing_deadline_403340(&object_deadline, nullptr, vector.amount);
  } else if (vector.operation == 0x42c479U) {
    result = remaining_timing_ticks_42c479(&object_deadline, nullptr);
  } else if (vector.operation == 0x42f7f0U) {
    result = wait_timing_ready_42f7f0(&object_deadline, nullptr) ? 1U : 0U;
  } else if (vector.operation == 0x42c4e0U) {
    set_timing_deadline_4b1b18(vector.deadline);
    wait_for_timing_42c4e0();
    object_deadline = timing_deadline_4b1b18();
  } else {
    throw std::runtime_error("unknown timing operation");
  }

  return "name=" + vector.name + " result=" + hex32(result) +
         " deadline=" + hex32(object_deadline) +
         " epoch=" + hex32(epoch) +
         " ticks=" + std::to_string(current.tick_index) +
         " pumps=" + std::to_string(current.pump_count);
}

}  // namespace timing_wait_test_support
