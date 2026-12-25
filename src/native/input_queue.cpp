#include <caocao/native/input_queue.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstdio>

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

constexpr std::uintptr_t kNativeRendererInputState = 0x004BA3B8U;
constexpr std::uintptr_t kNativeQueueValues = 0x004BA3C0U;
constexpr std::uintptr_t kNativeQueueCount = 0x004BC01CU;
constexpr std::uintptr_t kNativeQueueWriteIndex = 0x004BC020U;
constexpr std::uintptr_t kNativeQueueReadIndex = 0x004BC024U;

std::uint32_t private_queue_count = 0;
std::uint32_t private_queue_write_index = 0;
std::uint32_t private_queue_read_index = 0;
std::array<std::uint16_t, kInputQueueCapacity> private_queue_values{};
std::uint32_t private_renderer_input_state = 0;

std::uint32_t& queue_count_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeQueueCount);
  }
  return private_queue_count;
}

std::uint32_t& queue_write_index_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeQueueWriteIndex);
  }
  return private_queue_write_index;
}

std::uint32_t& queue_read_index_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeQueueReadIndex);
  }
  return private_queue_read_index;
}

std::uint16_t* queue_values_storage() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint16_t*>(kNativeQueueValues);
  }
  return private_queue_values.data();
}

std::uint32_t& renderer_input_state_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeRendererInputState);
  }
  return private_renderer_input_state;
}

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

void enqueue_input_word(std::uint16_t value) noexcept {
  auto& count = queue_count_storage();
  auto& write_index = queue_write_index_storage();
  if (count < kInputQueueCapacity) {
    queue_values_storage()[write_index] = value;
    write_index = (write_index + 1U) & 0x0fU;
    ++count;
    if (readable_runtime_trace_enabled()) {
      static unsigned long trace_count = 0UL;
      if (trace_count++ < 512UL) {
        std::fprintf(stderr, "input-enqueue value=%04x count=%lu\n",
                     static_cast<unsigned int>(value),
                     static_cast<unsigned long>(count));
        std::fflush(stderr);
      }
    }
  }
}

void enqueue_input_byte(std::uint8_t value) noexcept {
  enqueue_input_word(static_cast<std::uint16_t>(value));
}

void translate_key_to_input(std::uint16_t key) noexcept {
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
  if (translated != 0) enqueue_input_word(translated);
}

void pump_window_message() noexcept {
  NativeWindowMessage message{};
  if (peek_window_message_entry(&message, nullptr, 0U, 0U, 1U) != 0) {
    translate_window_message_entry(&message);
    dispatch_window_message_entry(&message);
  }
}

bool pump_and_check_input() noexcept {
  pump_window_message();
  return queue_count_storage() != 0U;
}

void wait_for_input(
    std::uint32_t& value, std::uint32_t& source) noexcept {
  auto& count = queue_count_storage();
  auto& read_index = queue_read_index_storage();
  auto* const values = queue_values_storage();
  while (count == 0U) {
    pump_window_message();
  }
  value = values[read_index];
  source = 0U;
  --count;
  read_index = (read_index + 1U) & 0x0fU;
  if (readable_runtime_trace_enabled()) {
    static unsigned long trace_count = 0UL;
    if (trace_count++ < 512UL) {
      std::fprintf(stderr,
                   "input-consume value=%08lx source=%08lx count=%lu\n",
                   static_cast<unsigned long>(value),
                   static_cast<unsigned long>(source),
                   static_cast<unsigned long>(count));
      std::fflush(stderr);
    }
  }
}

void process_renderer_input(std::int32_t operation) noexcept {
  if (operation == 1) {
    std::uint32_t value = 0;
    std::uint32_t source = 0;
    while (pump_and_check_input()) {
      wait_for_input(value, source);
    }
    return;
  }
  if (operation != 2) return;

  NativeWindowMessage message{};
  while (peek_window_message_entry(&message, nullptr, 0U, 0U, 1U) != 0) {
    auto& state = renderer_input_state_storage();
    if (message.message == 0x0201U) {
      state |= 1U;
      message.message = 0U;
    } else if (message.message == 0x0202U) {
      state &= 0xfffffffeU;
      message.message = 0U;
    } else if (message.message == 0x0204U) {
      state |= 2U;
      message.message = 0U;
    } else if (message.message == 0x0205U) {
      state &= 0xfffffffdU;
      message.message = 0U;
    }
    translate_window_message_entry(&message);
    dispatch_window_message_entry(&message);
  }
}

void set_renderer_input_state(std::uint32_t state) noexcept {
  renderer_input_state_storage() = state;
}

std::uint32_t renderer_input_state() noexcept {
  return renderer_input_state_storage();
}

void set_differential_input_queue_value(std::uint32_t address,
                                        std::uint32_t value) noexcept {
  if (address == 0x004bc01cU) {
    queue_count_storage() = value;
  } else if (address == 0x004bc020U) {
    queue_write_index_storage() = value;
  } else if (address == 0x004bc024U) {
    queue_read_index_storage() = value;
  } else if (address >= 0x004ba3c0U && address < 0x004ba3e0U) {
    const auto offset = address - 0x004ba3c0U;
    if ((offset & 1U) == 0) {
      queue_values_storage()[offset >> 1U] =
          static_cast<std::uint16_t>(value);
    }
  }
}

void clear_input_queue() noexcept {
  queue_count_storage() = 0;
  queue_write_index_storage() = 0;
  queue_read_index_storage() = 0;
  renderer_input_state_storage() = 0;
}

InputQueueSnapshot input_queue_state_snapshot() noexcept {
  InputQueueSnapshot snapshot{};
  snapshot.count = queue_count_storage();
  snapshot.write_index = queue_write_index_storage();
  snapshot.read_index = queue_read_index_storage();
  const auto* const values = queue_values_storage();
  for (std::size_t index = 0; index < snapshot.values.size(); ++index) {
    snapshot.values[index] = values[index];
  }
  return snapshot;
}

}  // namespace caocao::native
