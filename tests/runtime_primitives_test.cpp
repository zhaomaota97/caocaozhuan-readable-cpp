#include <caocao/native/runtime_primitives.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace {

int check(bool condition) noexcept {
  return condition ? 0 : 1;
}

std::uint32_t abort_result = 0;
std::size_t abort_calls = 0;
std::uint32_t main_callback_result = 0;
std::size_t main_callback_calls = 0;
std::uint32_t main_crt_result = 0;
std::size_t main_crt_calls = 0;
std::uint32_t crt_exit_result = 0;
std::array<std::uint32_t, 3> crt_events{};
std::size_t crt_event_count = 0;

std::uint32_t __cdecl abort_entry() noexcept {
  ++abort_calls;
  return abort_result;
}

std::uint32_t __cdecl main_callback_entry() noexcept {
  ++main_callback_calls;
  return main_callback_result;
}

std::uint32_t __cdecl main_crt_entry() noexcept {
  ++main_crt_calls;
  return main_crt_result;
}

std::uint32_t __cdecl report_runtime_error_entry(std::uint32_t code) noexcept {
  crt_events[crt_event_count++] = 0x100U + code;
  return 0xA5U;
}

std::uint32_t __cdecl dispatch_signal_handler_entry(
    std::uint32_t code) noexcept {
  crt_events[crt_event_count++] = 0x200U + code;
  return 0x5AU;
}

std::uint32_t __cdecl exit_process_entry(std::uint32_t code) noexcept {
  crt_events[crt_event_count++] = 0x300U + code;
  return crt_exit_result;
}

#if defined(_M_IX86)
__declspec(naked) std::uint32_t __cdecl return_ecx() noexcept {
  __asm {
    mov eax, ecx
    ret
  }
}
#endif

}  // namespace

int main() {
  using namespace caocao::native;

  const char empty[] = {0};
  const char abc[] = {97, 98, 99, 0};
  if (check(native_strlen(empty) == 0U) != 0) return 1;
  if (check(native_strlen(abc) == 3U) != 0) return 2;

  const std::array<std::uint8_t, 8> left{1, 2, 3, 4, 5, 6, 7, 8};
  const std::array<std::uint8_t, 8> equal{1, 2, 3, 4, 5, 6, 7, 8};
  const std::array<std::uint8_t, 8> lower{1, 2, 2, 4, 5, 6, 7, 8};
  const std::array<std::uint8_t, 8> greater{1, 2, 4, 4, 5, 6, 7, 8};
  if (check(native_memcmp(left.data(), equal.data(), 8) == 0) != 0) {
    return 3;
  }
  if (check(native_memcmp(left.data(), lower.data(), 8) == 1) != 0) {
    return 4;
  }
  if (check(native_memcmp(left.data(), greater.data(), 8) == -1) != 0) {
    return 5;
  }

  std::array<char, 16> destination{};
  destination.fill(static_cast<char>(0xA5));
  if (check(native_strncpy(destination.data(), abc, 8) ==
            destination.data()) != 0) {
    return 6;
  }
  if (check(destination[0] == 97 && destination[1] == 98 &&
            destination[2] == 99 && destination[3] == 0 &&
            destination[7] == 0 &&
            static_cast<unsigned char>(destination[8]) == 0xA5U) != 0) {
    return 7;
  }

  std::array<std::uint8_t, 16> filled{};
  if (check(native_memset(filled.data(), 0x15A, 5) ==
            filled.data()) != 0) {
    return 8;
  }
  for (std::size_t index = 0; index < 5; ++index) {
    if (check(filled[index] == 0x5AU) != 0) return 9;
  }
  for (std::size_t index = 5; index < filled.size(); ++index) {
    if (check(filled[index] == 0U) != 0) return 10;
  }

  runtime_termination_dependencies() = {&abort_entry};
  abort_result = 0x12345678U;
  abort_calls = 0;
  if (check(abort_via_main() == 0x12345678U) != 0) return 11;
  abort_result = 0x89ABCDEFU;
  if (check(abort_via_main() == 0x89ABCDEFU) != 0) return 12;
  if (check(abort_calls == 2U) != 0) return 13;
  reset_runtime_termination_dependencies();

  RuntimeTerminationEntry callback = &main_callback_entry;
  main_runtime_abort_dependencies() = {&callback, &main_crt_entry};
  main_callback_calls = 0U;
  main_crt_calls = 0U;
  main_callback_result = 0x11223344U;
  main_crt_result = 0x89ABCDEFU;
  if (check(abort_main_runtime() == 0x89ABCDEFU) != 0) return 14;
  if (check(main_callback_calls == 1U && main_crt_calls == 1U) != 0) {
    return 15;
  }
  callback = nullptr;
  main_crt_result = 0x76543210U;
  if (check(abort_main_runtime() == 0x76543210U) != 0) return 16;
  if (check(main_callback_calls == 1U && main_crt_calls == 2U) != 0) {
    return 17;
  }
  reset_main_runtime_abort_dependencies();

  crt_abort_dependencies() = {
      &report_runtime_error_entry,
      &dispatch_signal_handler_entry,
      &exit_process_entry,
  };
  crt_events.fill(0U);
  crt_event_count = 0U;
  crt_exit_result = 0xC001D00DU;
  if (check(abort_crt_runtime() == 0xC001D00DU) != 0) return 18;
  if (check(crt_event_count == 3U) != 0) return 19;
  if (check(crt_events[0] == 0x10AU && crt_events[1] == 0x216U &&
            crt_events[2] == 0x303U) != 0) {
    return 20;
  }
  reset_crt_abort_dependencies();

#if defined(_M_IX86)
  constexpr std::uint32_t adjustments[] = {
      0U, 1U, 4U, 0x1234U, 0x7FFFFFFFU, 0x80000000U, 0xFFFFFFFCU,
      0xFFFFFFFFU};
  for (const auto adjustment : adjustments) {
    if (check(native_adjustor(
                  adjustment, reinterpret_cast<void*>(&return_ecx)) ==
              adjustment) != 0) {
      return 21;
    }
  }
#endif

  return 0;
}
