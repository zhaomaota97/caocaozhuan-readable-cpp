#pragma once

#include <cstdint>

namespace caocao::native {

struct GlobalStateSnapshot {
  std::uint32_t value_4bc014;
  std::uint32_t value_4bcb88;
  std::uint32_t value_48ecd4;
  std::uint32_t value_4bcc48;
  std::uint32_t value_4abf98;
  std::uint32_t value_4af4bc;
  std::uint16_t value_498074;
  std::uint32_t value_4ae4c0;
  std::uint16_t value_497ae0;
  std::uint32_t value_492e20;
  std::uint32_t value_492e08;
  std::uint32_t value_4ae4bc;
  std::uint32_t value_4b69b0;
  std::uint32_t value_4b69b4;
  std::uint16_t value_4b0772;
};

std::uint32_t write_global_4bc014(std::uint32_t value) noexcept;
std::uint32_t clear_global_4bcb88() noexcept;
std::uint32_t write_global_48ecd4(std::uint32_t value) noexcept;
std::uint32_t exchange_global_4bcc48(std::uint32_t value) noexcept;
std::uint32_t next_random_47fae7() noexcept;
void clear_initialization_globals_4297a8() noexcept;
void clear_global_492e20() noexcept;
void clear_global_492e08() noexcept;
void clear_global_4ae4bc() noexcept;
void discard_global_word_4b0772() noexcept;
void initialize_global_pair_4b69b0() noexcept;
std::uint32_t consume_global_4ae4c0() noexcept;
std::uint32_t global_497ae0_is_not_ffff() noexcept;
void set_differential_global_value(std::uint32_t address,
                                   std::uint32_t value) noexcept;
GlobalStateSnapshot global_state_snapshot() noexcept;

}  // namespace caocao::native
