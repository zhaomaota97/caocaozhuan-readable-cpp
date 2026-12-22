#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using StatusWordTable = std::array<std::uint16_t, 4000>;

struct GameStatusSnapshot {
  std::array<std::uint8_t, 15> state_bytes_49efb0;
  std::array<std::uint8_t, 15> age_bytes;
  std::array<std::uint8_t, 0x2000> objects_49cf68;
  std::array<std::uint8_t, 0x40> sentinel_object;
  std::array<std::uint16_t, 0x80> selected_object_offsets;
  std::uint16_t selected_word_49cee4;
  std::uint16_t status_mode;
  std::uint16_t direction_word;
  std::uint16_t coordinate_x_49ced8;
  std::uint16_t coordinate_y_49cedc;
};

void age_game_status_slots(std::uint32_t target_slot) noexcept;
void reset_game_status_objects() noexcept;
void reset_game_status() noexcept;
void* __fastcall status_record_constructor(void* object) noexcept;
void initialize_status_record_objects() noexcept;
void destroy_status_record_objects() noexcept;
void initialize_status_record_objects_and_register_exit() noexcept;
std::uint32_t reset_game_status_return_one() noexcept;
std::uint16_t select_highest_status_slot() noexcept;
void select_status_objects() noexcept;
void sort_status_objects() noexcept;
void* selected_status_object(std::uint16_t index) noexcept;
void* status_record_object(std::uint16_t index) noexcept;
void* status_record_end() noexcept;
std::uint32_t status_record_index(const void* record) noexcept;
void set_status_record_coordinates(
    std::uint16_t x, std::uint16_t y) noexcept;
std::uint32_t* status_record_coordinates_49ced8() noexcept;
void set_selected_status_record_word(
    std::uint16_t value) noexcept;
std::uint16_t status_record_cursor() noexcept;
void set_status_record_cursor(std::uint16_t value) noexcept;
void set_status_mode(std::uint16_t value) noexcept;
std::uint16_t status_direction_word() noexcept;
void set_status_direction_word(std::uint16_t value) noexcept;
std::uint8_t* status_sentinel_object() noexcept;
void reduce_status_word_table() noexcept;
void set_game_status_state_byte(
    std::uint16_t slot, std::uint8_t value) noexcept;

GameStatusSnapshot game_status_snapshot() noexcept;
const StatusWordTable& status_word_table_snapshot() noexcept;
void seed_differential_status_word_table() noexcept;
void set_differential_game_status_value(std::uint32_t address,
                                        std::uint32_t value) noexcept;
void set_differential_game_status_word(std::uint32_t address,
                                       std::uint16_t value) noexcept;
void set_differential_game_status_byte(std::uint32_t address,
                                       std::uint8_t value) noexcept;
void set_differential_selected_status_object_offset(
    std::uint16_t index, std::uint16_t offset) noexcept;
void seed_differential_game_status_state(std::uint32_t function_address,
                                         std::uint32_t variant) noexcept;

}  // namespace caocao::native
