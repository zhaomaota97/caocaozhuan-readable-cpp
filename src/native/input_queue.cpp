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

void translate_key_to_input_47f24b(std::uint16_t key) noexcept {
  std::uint16_t translated = 0;
  if (key < 0x70U || key > 0x79U) {
    switch (key) {
      case 0x21: translated = 0x4900; break;
      case 0x22: translated = 0x5100; break;
      case 0x23: translated = 0x4f00; break;
      case 0x24: translated = 0x4700; break;
      case 0x25: translated = 0x4b00; break;
      case 0x26: translated = 0x4800; break;
      case 0x27: translated = 0x4d00; break;
      case 0x28: translated = 0x5000; break;
      case 0x2d: translated = 0x5200; break;
      case 0x2e: translated = 0x5300; break;
      default: break;
    }
  } else {
    translated = static_cast<std::uint16_t>((key & 0x0fU) + 0x3b00U);
  }
  if (translated != 0) enqueue_input_word_47f220(translated);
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

void clear_input_queue_47cf49() noexcept {
  queue_count = 0;
  queue_write_index = 0;
  queue_read_index = 0;
}

InputQueueSnapshot input_queue_state_snapshot() noexcept {
  return {queue_count, queue_write_index, queue_read_index, queue_values};
}

}  // namespace caocao::native
