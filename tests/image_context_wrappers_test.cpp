#include <caocao/native/image_context_wrappers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

enum class Operation {
  palette,
  list_0c,
  list_10,
  list_18,
  list_14,
  list_1c,
};

struct Vector {
  std::string name;
  Operation operation;
  std::uintptr_t result;
};

struct State {
  std::uintptr_t result = 0;
  std::ostringstream events;
};

State* active = nullptr;

std::string hex8(std::uintptr_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8)
         << static_cast<std::uint32_t>(value);
  return output.str();
}

std::uintptr_t __fastcall delete_palette_entry(void* holder, void*) noexcept {
  active->events << "palette:" << hex8(
      reinterpret_cast<std::uintptr_t>(holder)) << ':';
  return active->result;
}

std::uintptr_t __fastcall destroy_image_list_entry(void* holder, void*) noexcept {
  active->events << "image:" << hex8(
      reinterpret_cast<std::uintptr_t>(holder)) << ':';
  return active->result;
}

std::uintptr_t execute(const Vector& vector, std::string& events) {
  State state;
  state.result = vector.result;
  active = &state;
  reset_image_context_wrapper_dependencies();
  auto& hooks = image_context_wrapper_dependencies();
  hooks.delete_palette_object = &delete_palette_entry;
  hooks.destroy_image_list = &destroy_image_list_entry;

  std::uintptr_t result = 0;
  switch (vector.operation) {
    case Operation::palette:
      result = cleanup_palette_context_40b5b3();
      break;
    case Operation::list_0c:
      result = destroy_image_list_00492e0c_40b5ff();
      break;
    case Operation::list_10:
      result = destroy_image_list_00492e10_40b64b();
      break;
    case Operation::list_18:
      result = destroy_image_list_00492e18_40b697();
      break;
    case Operation::list_14:
      result = destroy_image_list_00492e14_40b6e3();
      break;
    case Operation::list_1c:
      result = destroy_image_list_00492e1c_40b72f();
      break;
  }
  events = state.events.str();
  reset_image_context_wrapper_dependencies();
  active = nullptr;
  return result;
}

constexpr std::array<Vector, 7> kVectors = {{
    {"palette", Operation::palette, 0x11111111U},
    {"list-0c", Operation::list_0c, 0x22222222U},
    {"list-10", Operation::list_10, 0x33333333U},
    {"list-18", Operation::list_18, 0x44444444U},
    {"list-14", Operation::list_14, 0x55555555U},
    {"list-1c", Operation::list_1c, 0x66666666U},
    {"list-0c-zero", Operation::list_0c, 0},
}};

void print_row(const Vector& vector) {
  std::string events;
  const auto result = execute(vector, events);
  std::cout << "name=" << vector.name << " result=" << hex8(result)
            << " events=" << events << '\n';
}

bool expect(bool condition, const char* message) {
  if (!condition) std::cerr << message << '\n';
  return condition;
}

bool run_checks() {
  constexpr std::array<const char*, 6> kExpectedEvents = {{
      "palette:00492e08:",
      "image:00492e0c:",
      "image:00492e10:",
      "image:00492e18:",
      "image:00492e14:",
      "image:00492e1c:",
  }};
  for (std::size_t index = 0; index < kExpectedEvents.size(); ++index) {
    std::string events;
    const auto result = execute(kVectors[index], events);
    if (!expect(result == kVectors[index].result,
                "wrapper return value")) {
      return false;
    }
    if (!expect(events == kExpectedEvents[index],
                "wrapper dependency call")) {
      return false;
    }
  }
  std::string events;
  return expect(execute(kVectors[6], events) == 0U &&
                    events == "image:00492e0c:",
                "zero wrapper return value");
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") {
    for (const auto& vector : kVectors) print_row(vector);
    return 0;
  }
  return run_checks() ? 0 : 1;
}
