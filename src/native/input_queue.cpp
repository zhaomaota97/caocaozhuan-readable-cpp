#include <caocao/native/input_queue.hpp>

namespace caocao::native {

namespace {

std::uint32_t queue_count = 0;
std::uint32_t queue_write_index = 0;
std::uint32_t queue_read_index = 0;
std::array<std::uint16_t, kInputQueueCapacity> queue_values{};

}  // namespace

void enqueue_input_word_47f220(std::uint16_t value) noexcept {
  if (queue_count < kInputQueueCapacity) {
    queue_values[queue_write_index] = value;
    queue_write_index = (queue_write_index + 1U) & 0x0fU;
    ++queue_count;
  }
}

void enqueue_input_byte_47f210(std::uint8_t value) noexcept {
  enqueue_input_word_47f220(static_cast<std::uint16_t>(value));
}

void set_differential_input_queue_value(std::uint32_t address,
                                        std::uint32_t value) noexcept {
  if (address == 0x004bc01cU) {
    queue_count = value;
  } else if (address == 0x004bc020U) {
    queue_write_index = value;
  } else if (address == 0x004bc024U) {
    queue_read_index = value;
  } else if (address >= 0x004ba3c0U && address < 0x004ba3e0U) {
    const auto offset = address - 0x004ba3c0U;
    if ((offset & 1U) == 0) {
      queue_values[offset >> 1U] = static_cast<std::uint16_t>(value);
    }
  }
}

InputQueueSnapshot input_queue_state_snapshot() noexcept {
  return {queue_count, queue_write_index, queue_read_index, queue_values};
}

}  // namespace caocao::native
