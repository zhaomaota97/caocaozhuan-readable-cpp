#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/object_table_lifecycles.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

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

void reset_events() {
  events.str({});
  events.clear();
}

bool expect(bool condition, const std::string& message) {
  if (condition) return true;
  std::cerr << message << '\n';
  return false;
}

std::string expected_object_events(std::uint32_t callback,
                                   const ObjectTableDescriptor& table,
                                   bool reverse) {
  std::ostringstream expected;
  for (std::int32_t step = 0; step < table.count; ++step) {
    const auto index = reverse ? table.count - 1 - step : step;
    expected << hex8(callback) << ':'
             << hex8(table.native_base - kObjectTableStorageBase +
                     static_cast<std::uint32_t>(index) * table.stride)
             << ':';
  }
  return expected.str();
}

constexpr std::array<std::uint32_t, 6> initialize_addresses = {
    0x0042B0BEU, 0x0042B11AU, 0x0042B170U,
    0x0042B1C6U, 0x0042B21CU, 0x0042B272U,
};

constexpr std::array<std::uint32_t, 6> destroy_addresses = {
    0x0042B0F0U, 0x0042B149U, 0x0042B19FU,
    0x0042B1F5U, 0x0042B24BU, 0x0042B2A1U,
};

constexpr std::array<std::uint32_t, 6> registration_callbacks = {
    0x0042B0F0U, 0x0042B149U, 0x0042B19FU,
    0x0042B1F5U, 0x0042B24BU, 0x0042B2A1U,
};

bool check_initialized_storage(const ObjectTableDescriptor& table,
                               std::size_t index) {
  auto& storage = object_table_storage();
  for (std::int32_t object = 0; object < table.count; ++object) {
    const auto offset = table.native_base - kObjectTableStorageBase +
        static_cast<std::uint32_t>(object) * table.stride;
    if (index == 0) {
      if (storage[offset] != 0xFFU || storage[offset + 1] != 0xFFU ||
          storage[offset + 8] != 0) {
        std::cerr << object << ':' << static_cast<int>(storage[offset]) << ':'
                  << static_cast<int>(storage[offset + 1]) << ':'
                  << static_cast<int>(storage[offset + 8]) << '\n';
        return false;
      }
    } else if (index < 3 && storage[offset] != 0) {
      return false;
    }
  }
  return true;
}

bool run_checks() {
  auto& storage = object_table_storage();
  const auto mirrored_address = kObjectTableStorageBase + 0x123U;
  auto* const mirrored = static_cast<std::uint8_t*>(
      object_table_pointer(mirrored_address));
  if (mirrored != storage.data() + 0x123U ||
      object_table_pointer(kObjectTableStorageBase - 1U) != nullptr ||
      object_table_pointer(kObjectTableStorageBase +
                           storage.size()) != nullptr) {
    std::cerr << 0 << '\n';
    return false;
  }

  object_table_event_entry() = &record_event;
  fixed_exit_registration_entry() = &record_registration;
  for (std::size_t index = 0; index < 6; ++index) {
    const auto& lifecycle = object_table_lifecycles()[index];
    seed_differential_object_table_storage(initialize_addresses[index]);
    reset_events();
    lifecycle.initialize();
    const auto ctor = index == 0 ? 0x0042B4B0U : 0x0042B4F0U;
    const auto expected = index >= 3
        ? expected_object_events(0x0045F710U, lifecycle.table, false)
        : expected_object_events(ctor, lifecycle.table, false);
    if (!check_initialized_storage(lifecycle.table, index)) {
      std::cerr << 1 << ':' << index << '\n';
      return false;
    }
    seed_differential_object_table_storage(destroy_addresses[index]);
    const auto bytes = object_table_storage();
    reset_events();
    lifecycle.destroy();
    auto expected_destroy = expected_object_events(
        index == 0 ? 0x0042B4D0U : 0x0042B510U, lifecycle.table, true);
    if (index == 0) {
      std::ostringstream nested;
      for (std::int32_t object = lifecycle.table.count - 1;
           object >= 0; --object) {
        const auto offset = lifecycle.table.native_base -
            kObjectTableStorageBase +
            static_cast<std::uint32_t>(object) * lifecycle.table.stride;
        nested << hex8(0x0042B4D0U) << ':' << hex8(offset) << ':'
               << hex8(0x0042B510U) << ':' << hex8(offset) << ':';
      }
      expected_destroy = nested.str();
    }
    if (events.str() != expected_destroy) { std::cerr << 2 << '\n'; return false; }
    if (object_table_storage() != bytes) { std::cerr << 3 << '\n'; return false; }
    reset_events();
    lifecycle.initialize_and_register();
    const std::string marker = "register:";
    const auto sequence = expected + marker +
        hex8(registration_callbacks[index]) + ':';
    if (events.str() != sequence) { std::cerr << 4 << '\n'; return false; }
  }
  reset_fixed_exit_registration_entry();
  reset_object_table_event_entry();
  return true;
}

}  // namespace

int main() { return run_checks() ? 0 : 1; }
