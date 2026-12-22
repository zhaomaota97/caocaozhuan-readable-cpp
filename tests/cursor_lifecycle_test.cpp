#include <caocao/native/cursor_lifecycle.hpp>

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

enum class Operation {
  array,
  table,
  fixed_operation_slot_1,
  fixed_operation_slot_2,
};

struct Vector {
  const char* name;
  Operation operation;
  std::uint32_t destroy_result;
  std::array<std::uint32_t, 24> cursors;
};

struct State {
  alignas(4) std::uint8_t object[8] = {};
  std::ostringstream events;
  const Vector* vector = nullptr;
};

State* active = nullptr;

std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::uint32_t __stdcall destroy_cursor_entry(void* cursor) noexcept {
  active->events << "destroy:" << hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(cursor))) << ':';
  return active->vector->destroy_result;
}

std::uint32_t __fastcall destroy_table_entry(void* object) noexcept {
  if (object == reinterpret_cast<void*>(0x00497FB0U)) {
    active->events << "table:fixed-497fb0:";
  } else if (object == reinterpret_cast<void*>(0x00497AA0U)) {
    active->events << "table:fixed-497aa0:";
  } else if (object == active->object) {
    active->events << "table:self:";
  } else {
    active->events << "table:foreign:";
  }
  return destroy_cursor_array(object);
}

std::string execute(const Vector& vector) {
  State state;
  state.vector = &vector;
  active = &state;
  reset_cursor_lifecycle_dependencies();
  auto& hooks = cursor_lifecycle_dependencies();
  hooks.cursor_table = reinterpret_cast<void* const*>(vector.cursors.data());
  hooks.destroy_cursor = &destroy_cursor_entry;
  hooks.destroy_cursor_table = &destroy_table_entry;

  std::uint32_t result = 0;
  switch (vector.operation) {
    case Operation::array:
      state.events << "table:self:";
      result = destroy_cursor_array(state.object);
      break;
    case Operation::table:
      result = destroy_cursor_table(state.object);
      break;
    case Operation::fixed_operation_slot_1:
      result = destroy_fixed_surface_cursors_execute_slot_1();
      break;
    case Operation::fixed_operation_slot_2:
      result = destroy_fixed_surface_cursors_execute_slot_2();
      break;
  }

  reset_cursor_lifecycle_dependencies();
  active = nullptr;
  return "name=" + std::string(vector.name) + " result=" + hex8(result) +
         " events=" + state.events.str();
}

std::array<std::uint32_t, 24> cursors(std::uint32_t start,
                                      std::uint32_t step) {
  std::array<std::uint32_t, 24> result = {};
  for (std::size_t index = 0; index < result.size(); ++index) {
    result[index] = start + static_cast<std::uint32_t>(index) * step;
  }
  return result;
}

const std::array<Vector, 6> kVectors = {{
    {"array", Operation::array, 1, cursors(0x1000, 4)},
    {"table", Operation::table, 0x13572468U, cursors(0x2000, 8)},
    {"fixed-425ba0", Operation::fixed_operation_slot_1, 0, cursors(0x3000, 12)},
    {"fixed-41efaf", Operation::fixed_operation_slot_2, 0xFFFFFFFFU,
     cursors(0x4000, 16)},
    {"array-zero", Operation::array, 0, {}},
    {"fixed-425ba0-max", Operation::fixed_operation_slot_1, 0x89ABCDEFU,
     cursors(0xFFFFFF00U, 1)},
}};

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") {
    for (const auto& vector : kVectors) std::cout << execute(vector) << '\n';
    return 0;
  }

  for (const auto& vector : kVectors) {
    const auto row = execute(vector);
    if (row.find("result=00000018") == std::string::npos ||
        row.find("foreign") != std::string::npos) {
      std::cerr << row << '\n';
      return 1;
    }
  }
  return 0;
}
