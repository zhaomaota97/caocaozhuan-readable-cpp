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

struct NativeWindowMessage {
  void* window;
  std::uint32_t message;
  std::uintptr_t w_param;
  std::intptr_t l_param;
  std::uint32_t time;
  std::int32_t x;
  std::int32_t y;
};

using PeekWindowMessageEntry = std::int32_t(__stdcall*)(
    NativeWindowMessage* message, void* window, std::uint32_t first,
    std::uint32_t last, std::uint32_t remove);
using TranslateWindowMessageEntry = std::int32_t(__stdcall*)(
    const NativeWindowMessage* message);
using DispatchWindowMessageEntry = std::intptr_t(__stdcall*)(
    const NativeWindowMessage* message);

void set_peek_window_message_entry(PeekWindowMessageEntry entry) noexcept;
PeekWindowMessageEntry get_peek_window_message_entry() noexcept;
void set_translate_window_message_entry(
    TranslateWindowMessageEntry entry) noexcept;
TranslateWindowMessageEntry get_translate_window_message_entry() noexcept;
void set_dispatch_window_message_entry(
    DispatchWindowMessageEntry entry) noexcept;
DispatchWindowMessageEntry get_dispatch_window_message_entry() noexcept;

void enqueue_input_word_47f220(std::uint16_t value) noexcept;
void enqueue_input_byte_47f210(std::uint8_t value) noexcept;
void translate_key_to_input_47f24b(std::uint16_t key) noexcept;
void pump_window_message_47eac4() noexcept;
bool pump_and_check_input_47ea6a() noexcept;
void wait_for_input_47ea7b(
    std::uint32_t& value, std::uint32_t& source) noexcept;
void process_renderer_input_47eaf5(std::int32_t operation) noexcept;
void set_renderer_input_state_47eaf5(std::uint32_t state) noexcept;
std::uint32_t renderer_input_state_47eaf5() noexcept;
void set_differential_input_queue_value(std::uint32_t address,
                                        std::uint32_t value) noexcept;
void clear_input_queue_47cf49() noexcept;
InputQueueSnapshot input_queue_state_snapshot() noexcept;

}  // namespace caocao::native
