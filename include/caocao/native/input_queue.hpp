#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

constexpr std::size_t kInputQueueCapacity = 16;

struct InputQueueSnapshot {
  std::uint32_t count;
  std::uint32_t write_index;
  std::uint32_t read_index;
  std::array<std::uint16_t, kInputQueueCapacity> values;
};

void enqueue_input_word_47f220(std::uint16_t value) noexcept;
void enqueue_input_byte_47f210(std::uint8_t value) noexcept;
void set_differential_input_queue_value(std::uint32_t address,
                                        std::uint32_t value) noexcept;
InputQueueSnapshot input_queue_state_snapshot() noexcept;

}  // namespace caocao::native
