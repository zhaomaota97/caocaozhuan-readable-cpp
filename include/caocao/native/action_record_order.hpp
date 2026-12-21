#pragma once

#include <cstdint>

namespace caocao::native {

struct ActionRecordOrderDependencies {
  std::uint8_t* records;
  std::uint32_t* order;
  std::uint32_t* sentinel;
};

ActionRecordOrderDependencies&
action_record_order_dependencies() noexcept;
void reset_action_record_order_dependencies() noexcept;

// Native function 0x004326AC. Initialize the fixed 25-entry order to records
// one through twenty-five, sort adjacent pairs by the unsigned byte at record
// offset 0x27, preserve ties, then clear the fixed +0x64 completion sentinel.
void sort_action_record_order_4326ac() noexcept;

}  // namespace caocao::native
