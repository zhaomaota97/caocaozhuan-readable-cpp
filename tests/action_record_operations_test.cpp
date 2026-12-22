#include <caocao/native/action_record_operations.hpp>

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

enum class Operation {
  score,
  cap,
  cap500,
  adjusted,
};

struct Vector {
  std::string name;
  Operation operation = Operation::score;
  std::uint32_t action_index = 3;
  std::uint8_t class_table_byte = 0;
  std::uint8_t score7 = 0;
  std::uint32_t sum_result = 0;
  std::uint32_t score250 = 0;
  std::uint32_t limit = 0;
  std::uint32_t mask_result = 0;
  std::uint8_t object_state = 0;
  std::uint32_t subtract_result = 0;
  std::uint32_t score500 = 0;
};

struct State {
  std::uint8_t class_table_byte = 0;
  std::uint8_t score7 = 0;
  std::uint32_t sum_result = 0;
  std::uint32_t score250 = 0;
  std::uint32_t mask_result = 0;
  std::uint32_t subtract_result = 0;
  std::uint32_t score500 = 0;
  std::ostringstream events;
};

struct Result {
  std::uint32_t value = 0;
  std::array<std::uint8_t, 64> object{};
  std::string events;
};

State* active = nullptr;

std::uint8_t __fastcall class_table_entry(const void*, void*) noexcept {
  active->events << "table:";
  return active->class_table_byte;
}

std::uint32_t __fastcall score_entry(
    const void*, void*, std::uint32_t class_code) noexcept {
  active->events << "score:" << class_code << ':';
  return active->score7;
}

std::uint8_t __fastcall record_score_entry(
    const void* record, void*) noexcept {
  active->events << "recordScore:";
  return action_record_score_default_stat_49f(record, nullptr);
}

std::uint32_t __cdecl sum_entry(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept {
  active->events << "sum:" << (first & 0xFFU) << ':'
                 << (second & 0xFFU) << ':' << (limit & 0xFFU) << ':';
  return active->sum_result;
}

std::uint32_t __fastcall limit_entry(const void*, void*) noexcept {
  active->events << "limit:";
  return active->score250;
}

std::uint32_t __fastcall limit500_entry(const void*, void*) noexcept {
  active->events << "limit500:";
  return active->score500;
}

std::uint32_t __fastcall mask_entry(
    const void*, void*, std::uint32_t mask) noexcept {
  active->events << "mask:" << mask << ':';
  return active->mask_result;
}

std::uint32_t __cdecl subtract_entry(
    std::uint32_t first, std::uint32_t second) noexcept {
  active->events << "sub:" << (first & 0xFFU) << ':'
                 << (second & 0xFFU) << ':';
  return active->subtract_result;
}

void install(State& state) {
  active = &state;
  reset_action_record_operation_dependencies();
  auto& hooks = action_record_operation_dependencies();
  hooks.record_class_byte = &class_table_entry;
  hooks.saturating_sum = &sum_entry;
  hooks.class_score_limit = &score_entry;
  hooks.score_limit = &limit_entry;
  hooks.record_class_score = &record_score_entry;
  hooks.test_mask = &mask_entry;
  hooks.saturating_subtract = &subtract_entry;
  hooks.score_limit_500 = &limit500_entry;
}

std::array<std::uint8_t, 64> make_object(const Vector& vector) {
  std::array<std::uint8_t, 64> object{};
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(index * 37U + 11U);
  }
  object[0] = static_cast<std::uint8_t>(vector.action_index);
  object[1] = static_cast<std::uint8_t>(vector.action_index >> 8);
  object[2] = static_cast<std::uint8_t>(vector.action_index >> 16);
  object[3] = static_cast<std::uint8_t>(vector.action_index >> 24);
  object[0x1D] = vector.object_state;
  return object;
}

Result execute(const Vector& vector) {
  State state;
  state.class_table_byte = vector.class_table_byte;
  state.score7 = vector.score7;
  state.sum_result = vector.sum_result;
  state.score250 = vector.score250;
  state.mask_result = vector.mask_result;
  state.subtract_result = vector.subtract_result;
  state.score500 = vector.score500;
  install(state);

  auto object = make_object(vector);
  Result result;
  const auto* const object_u32 =
      reinterpret_cast<const std::uint32_t*>(object.data());
  switch (vector.operation) {
    case Operation::score:
      result.value = action_record_score_default_stat_49f(object.data(), nullptr);
      break;
    case Operation::cap:
      action_record_apply_score_cap(
          reinterpret_cast<std::uint32_t*>(object.data()), nullptr,
          vector.limit);
      break;
    case Operation::cap500:
      action_record_apply_score_cap_500(
          reinterpret_cast<std::uint32_t*>(object.data()), nullptr,
          vector.limit);
      break;
    case Operation::adjusted:
      result.value = action_record_adjusted_score(object_u32);
      break;
  }
  result.object = object;
  result.events = state.events.str();
  reset_action_record_operation_dependencies();
  active = nullptr;
  return result;
}

std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::string hex_object(const std::array<std::uint8_t, 64>& object) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (const auto value : object) {
    output << std::setw(2) << static_cast<unsigned>(value);
  }
  return output.str();
}

void print_row(const Vector& vector, const Result& result) {
  std::cout << "name=" << vector.name << " result=" << hex8(result.value)
            << " object=" << hex_object(result.object)
            << " events=" << result.events << '\n';
}

bool expect(bool condition, const char* message) {
  if (!condition) std::cerr << message << '\n';
  return condition;
}

bool test_score() {
  Vector vector;
  vector.operation = Operation::score;
  vector.class_table_byte = 10;
  vector.score7 = 20;
  vector.sum_result = 30;
  auto result = execute(vector);
  if (!expect(result.value == 30U, "record score result")) return false;
  if (!expect(result.events == "table:score:7:sum:10:20:255:",
              "record score call order")) {
    return false;
  }

  vector.sum_result = 0xFF;
  result = execute(vector);
  return expect(result.value == 0xFFU, "record score clamp result");
}

bool test_cap() {
  Vector vector;
  vector.operation = Operation::cap;
  vector.score250 = 200;
  vector.limit = 100;
  auto result = execute(vector);
  if (!expect(result.value == 0U && result.object[0x14] == 100U,
              "score cap caller limit")) {
    return false;
  }
  if (!expect(result.events == "limit:", "score cap call order")) return false;

  vector.score250 = 50;
  result = execute(vector);
  if (!expect(result.object[0x14] == 50U, "score cap record limit")) {
    return false;
  }

  vector.score250 = 255;
  vector.limit = 255;
  result = execute(vector);
  return expect(result.object[0x14] == 255U, "score cap equality");
}

bool test_cap500() {
  Vector vector;
  vector.operation = Operation::cap500;
  vector.score500 = 600;
  vector.limit = 500;
  auto result = execute(vector);
  if (!expect(result.object[0x10] == 0xF4U &&
                  result.object[0x11] == 0x01U &&
                  result.object[0x12] == 0U &&
                  result.object[0x13] == 0U,
              "score cap 500 caller limit")) {
    return false;
  }
  if (!expect(result.events == "limit500:", "score cap 500 call order")) {
    return false;
  }

  vector.score500 = 400;
  result = execute(vector);
  if (!expect(result.object[0x10] == 0x90U &&
                  result.object[0x11] == 0x01U &&
                  result.object[0x12] == 0U &&
                  result.object[0x13] == 0U,
              "score cap 500 record limit")) {
    return false;
  }

  vector.score500 = 500;
  vector.limit = 500;
  result = execute(vector);
  return expect(result.object[0x10] == 0xF4U &&
                    result.object[0x11] == 0x01U &&
                    result.object[0x12] == 0U &&
                    result.object[0x13] == 0U,
                "score cap 500 equality");
}

bool test_adjusted() {
  Vector vector;
  vector.operation = Operation::adjusted;
  vector.class_table_byte = 10;
  vector.score7 = 20;
  vector.sum_result = 20;
  vector.subtract_result = 19;

  vector.mask_result = 2;
  auto result = execute(vector);
  if (!expect(result.value == 0U, "masked score zero")) return false;

  vector.mask_result = 0;
  vector.object_state = 0;
  result = execute(vector);
  if (!expect(result.value == 19U, "low state subtract")) return false;

  vector.object_state = 2;
  result = execute(vector);
  if (!expect(result.value == 19U, "state two subtract")) return false;

  vector.object_state = 3;
  result = execute(vector);
  if (!expect(result.value == 20U, "state three unchanged")) return false;

  vector.object_state = 4;
  vector.sum_result = 23;
  result = execute(vector);
  return expect(result.value == 23U, "high state addition");
}

std::array<Vector, 18> probe_vectors() {
  return {{
      {"score-zero", Operation::score, 3, 0, 0, 0},
      {"score-normal", Operation::score, 3, 10, 20, 30},
      {"score-clamp", Operation::score, 3, 200, 100, 255},
      {"cap-caller", Operation::cap, 4, 0, 0, 0, 200, 100},
      {"cap-record", Operation::cap, 4, 0, 0, 0, 50, 100},
      {"cap-equal", Operation::cap, 4, 0, 0, 0, 255, 255},
      {"cap500-caller", Operation::cap500, 4, 0, 0, 0, 0, 500, 0, 0, 0, 600},
      {"cap500-record", Operation::cap500, 4, 0, 0, 0, 0, 500, 0, 0, 0, 400},
      {"cap500-equal", Operation::cap500, 4, 0, 0, 0, 0, 500, 0, 0, 0, 500},
      {"adjusted-mask", Operation::adjusted, 5, 10, 20, 20, 0, 0, 2, 0, 19},
      {"adjusted-state0", Operation::adjusted, 5, 10, 20, 20, 0, 0, 0, 0, 19},
      {"adjusted-state2", Operation::adjusted, 5, 10, 20, 20, 0, 0, 0, 2, 19},
      {"adjusted-state3", Operation::adjusted, 5, 10, 20, 20, 0, 0, 0, 3, 19},
      {"adjusted-state4", Operation::adjusted, 5, 10, 20, 23, 0, 0, 0, 4, 19},
      {"adjusted-stateff", Operation::adjusted, 5, 255, 255, 255, 0, 0, 0, 0xFF, 0},
      {"score-high-class", Operation::score, 7, 255, 255, 255},
      {"adjusted-flag-sequential", Operation::adjusted, 8, 14, 10, 24, 0, 0, 1, 0, 23},
      {"adjusted-zero-sequential", Operation::adjusted, 8, 14, 0, 0, 0, 0, 0, 1, 0},
  }};
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") {
    for (const auto& vector : probe_vectors()) {
      print_row(vector, execute(vector));
    }
    return 0;
  }
  const bool passed = test_score() && test_cap() && test_cap500() &&
      test_adjusted();
  return passed ? 0 : 1;
}
