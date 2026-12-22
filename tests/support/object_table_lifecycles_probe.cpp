#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/object_table_lifecycles.hpp>

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

using namespace caocao::native;

std::ostringstream events;

std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

void record_event(std::uint32_t address, std::uint32_t offset) noexcept {
  events << hex8(address) << ':' << hex8(offset) << ':';
}

std::int32_t __cdecl record_registration(std::uint32_t callback) noexcept {
  events << "register:" << hex8(callback) << ':';
  return 0;
}

struct Vector {
  std::uint32_t address;
  ObjectTableInvoker invoke;
};

constexpr std::array<Vector, 18> vectors = {{
    {0x0042B0AFU, &initialize_and_register_action_records},
    {0x0042B0BEU, &initialize_action_records},
    {0x0042B0F0U, &destroy_action_records},
    {0x0042B10BU, &initialize_and_register_condition_entries},
    {0x0042B11AU, &initialize_condition_entries},
    {0x0042B149U, &destroy_condition_entries},
    {0x0042B161U, &initialize_and_register_action_states},
    {0x0042B170U, &initialize_action_states},
    {0x0042B19FU, &destroy_action_states},
    {0x0042B1B7U, &initialize_and_register_class_entries},
    {0x0042B1C6U, &initialize_class_entries},
    {0x0042B1F5U, &destroy_class_entries},
    {0x0042B20DU, &initialize_and_register_class_actions},
    {0x0042B21CU, &initialize_class_actions},
    {0x0042B24BU, &destroy_class_actions},
    {0x0042B263U, &initialize_and_register_secondary_class_entries},
    {0x0042B272U, &initialize_secondary_class_entries},
    {0x0042B2A1U, &destroy_secondary_class_entries},
}};

}  // namespace

int main() {
  object_table_event_entry() = &record_event;
  fixed_exit_registration_entry() = &record_registration;
  for (const auto& vector : vectors) {
    seed_differential_object_table_storage(vector.address);
    const auto before = object_table_storage_hash();
    events.str({});
    events.clear();
    vector.invoke();
    std::cout << "name=" << hex8(vector.address) << " before="
              << hex8(before) << " after="
              << hex8(object_table_storage_hash()) << " events="
              << events.str() << '\n';
  }
  reset_fixed_exit_registration_entry();
  reset_object_table_event_entry();
  return 0;
}
