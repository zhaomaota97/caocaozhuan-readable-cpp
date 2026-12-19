#include <caocao/native/input_queue.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>

namespace caocao::native {

static_assert(sizeof(NativeWindowMessage) == sizeof(MSG));
static_assert(offsetof(NativeWindowMessage, window) == offsetof(MSG, hwnd));
static_assert(offsetof(NativeWindowMessage, message) == offsetof(MSG, message));
static_assert(offsetof(NativeWindowMessage, w_param) == offsetof(MSG, wParam));
static_assert(offsetof(NativeWindowMessage, l_param) == offsetof(MSG, lParam));
static_assert(offsetof(NativeWindowMessage, time) == offsetof(MSG, time));
static_assert(offsetof(NativeWindowMessage, x) == offsetof(MSG, pt) +
                                                   offsetof(POINT, x));
static_assert(offsetof(NativeWindowMessage, y) == offsetof(MSG, pt) +
                                                   offsetof(POINT, y));

namespace {

std::int32_t __stdcall system_peek_window_message(
    NativeWindowMessage* message, void* window, std::uint32_t first,
    std::uint32_t last, std::uint32_t remove) noexcept {
  return ::PeekMessageA(reinterpret_cast<MSG*>(message),
                        static_cast<HWND>(window), first, last, remove);
}

std::int32_t __stdcall system_translate_window_message(
    const NativeWindowMessage* message) noexcept {
  return ::TranslateMessage(reinterpret_cast<const MSG*>(message));
}

std::intptr_t __stdcall system_dispatch_window_message(
    const NativeWindowMessage* message) noexcept {
  return static_cast<std::intptr_t>(
      ::DispatchMessageA(reinterpret_cast<const MSG*>(message)));
}

PeekWindowMessageEntry peek_window_message_entry =
    &system_peek_window_message;
TranslateWindowMessageEntry translate_window_message_entry =
    &system_translate_window_message;
DispatchWindowMessageEntry dispatch_window_message_entry =
    &system_dispatch_window_message;

std::uint32_t queue_count = 0;
std::uint32_t queue_write_index = 0;
std::uint32_t queue_read_index = 0;
std::array<std::uint16_t, kInputQueueCapacity> queue_values{};
std::uint32_t renderer_input_state = 0;

}  // namespace

void set_peek_window_message_entry(PeekWindowMessageEntry entry) noexcept {
  peek_window_message_entry = entry;
}

PeekWindowMessageEntry get_peek_window_message_entry() noexcept {
  return peek_window_message_entry;
}

void set_translate_window_message_entry(
    TranslateWindowMessageEntry entry) noexcept {
  translate_window_message_entry = entry;
}

TranslateWindowMessageEntry get_translate_window_message_entry() noexcept {
  return translate_window_message_entry;
}

void set_dispatch_window_message_entry(
    DispatchWindowMessageEntry entry) noexcept {
  dispatch_window_message_entry = entry;
}

DispatchWindowMessageEntry get_dispatch_window_message_entry() noexcept {
  return dispatch_window_message_entry;
}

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

void pump_window_message_47eac4() noexcept {
  NativeWindowMessage message{};
  if (peek_window_message_entry(&message, nullptr, 0U, 0U, 1U) != 0) {
    translate_window_message_entry(&message);
    dispatch_window_message_entry(&message);
  }
}

bool pump_and_check_input_47ea6a() noexcept {
  pump_window_message_47eac4();
  return queue_count != 0U;
}

void wait_for_input_47ea7b(
    std::uint32_t& value, std::uint32_t& source) noexcept {
  while (queue_count == 0U) {
    pump_window_message_47eac4();
  }
  value = queue_values[queue_read_index];
  source = 0U;
  --queue_count;
  queue_read_index = (queue_read_index + 1U) & 0x0fU;
}

void process_renderer_input_47eaf5(std::int32_t operation) noexcept {
  if (operation == 1) {
    std::uint32_t value = 0;
    std::uint32_t source = 0;
    while (pump_and_check_input_47ea6a()) {
      wait_for_input_47ea7b(value, source);
    }
    return;
  }
  if (operation != 2) return;

  NativeWindowMessage message{};
  while (peek_window_message_entry(&message, nullptr, 0U, 0U, 1U) != 0) {
    if (message.message == 0x0201U) {
      renderer_input_state |= 1U;
      message.message = 0U;
    } else if (message.message == 0x0202U) {
      renderer_input_state &= 0xfffffffeU;
      message.message = 0U;
    } else if (message.message == 0x0204U) {
      renderer_input_state |= 2U;
      message.message = 0U;
    } else if (message.message == 0x0205U) {
      renderer_input_state &= 0xfffffffdU;
      message.message = 0U;
    }
    translate_window_message_entry(&message);
    dispatch_window_message_entry(&message);
  }
}

void set_renderer_input_state_47eaf5(std::uint32_t state) noexcept {
  renderer_input_state = state;
}

std::uint32_t renderer_input_state_47eaf5() noexcept {
  return renderer_input_state;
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
  renderer_input_state = 0;
}

InputQueueSnapshot input_queue_state_snapshot() noexcept {
  return {queue_count, queue_write_index, queue_read_index, queue_values};
}

}  // namespace caocao::native
