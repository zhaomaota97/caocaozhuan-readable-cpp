#include <caocao/native/status_battle_layout.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/selector_lifecycle.hpp>
#include <caocao/native/status_records.hpp>

#include <cstddef>

namespace caocao::native {
namespace {

constexpr std::size_t kTableBytes = 0x70U;
constexpr std::size_t kEntryStride = 0x0EU;
constexpr std::uint16_t kCandidateBase = 0xF100U;
constexpr std::uint16_t kCandidateEnd = 0xF800U;
constexpr std::uint16_t kLastCandidate = 0xF900U;

void __cdecl default_fill_bytes(
    std::uint8_t* output, std::uint32_t count,
    std::uint8_t value) noexcept {
  fill_byte(output, count, value);
}

std::uint16_t __cdecl default_read_map_word(
    std::uint32_t byte_offset) noexcept {
  return read_map_container_word(byte_offset);
}

std::uint16_t __cdecl default_map_tile_value(
    std::uint16_t x, std::uint16_t y,
    std::uint16_t layer) noexcept {
  return map_tile_value(x, y, layer);
}

void* __cdecl default_create_record(
    std::uint16_t identifier, std::uint16_t type) noexcept {
  return create_status_record(identifier, type);
}

void* __cdecl default_record_at(std::uint16_t index) noexcept {
  return status_record_object(index);
}

std::uint32_t __cdecl default_initialize_record(
    std::uint16_t identifier, std::uint16_t x, std::uint16_t y,
    std::uint16_t layer, std::uint16_t field_0a,
    std::uint16_t field_0c, std::uint16_t field_0e,
    std::uint16_t field_2e, std::uint16_t template_index,
    void* record) noexcept {
  return initialize_status_record(
      identifier, x, y, layer, field_0a, field_0c, field_0e, field_2e,
      template_index, record);
}

void __cdecl default_transform_coordinates(
    std::uint16_t* first, std::uint16_t* second,
    std::uint16_t argument) noexcept {
  transform_map_coordinates(first, second, argument);
}

void __fastcall default_set_word_bits(
    void* object, void*, std::uint32_t value,
    std::uint32_t mask) noexcept {
  set_word_bits_zero(object, value, mask);
}

void __fastcall default_store_status_battle_layout_slot_1(
    void* object, void*, std::uint32_t value) noexcept {
  store_u16_default_store_slot_2(object, value);
}

void __fastcall default_store_status_battle_layout_slot_2(
    void* object, void*, std::uint32_t value) noexcept {
  store_u16_default_store_slot_3(object, value);
}

void __fastcall default_store_status_battle_layout_slot_3(
    void* object, void*, std::uint32_t value) noexcept {
  store_u16_default_store_slot_4(object, value);
}

void __fastcall default_store_status_battle_layout_slot_4(
    void* object, void*, std::uint32_t value) noexcept {
  store_u16_default_store_slot_1(object, value);
}

void __fastcall default_store_status_battle_layout_slot_5(
    void* object, void*, std::uint32_t value) noexcept {
  store_u16_default_store_slot_6(object, value);
}

void __fastcall default_store_status_battle_layout_slot_6(
    void* object, void*, std::uint32_t value) noexcept {
  store_u16_default_store_slot_5(object, value);
}

std::uint16_t __fastcall default_read_word_status_battle_layout(
    void* object, void*) noexcept {
  return field_u16_default_read_word_slot_1(object);
}

constexpr StatusBattleLayoutDependencies kDefaultDependencies = {
    &default_fill_bytes,
    &default_read_map_word,
    &default_map_tile_value,
    &default_create_record,
    &default_record_at,
    &default_initialize_record,
    &default_transform_coordinates,
    &default_set_word_bits,
    &default_store_status_battle_layout_slot_1,
    &default_store_status_battle_layout_slot_2,
    &default_store_status_battle_layout_slot_3,
    &default_store_status_battle_layout_slot_4,
    &default_store_status_battle_layout_slot_5,
    &default_store_status_battle_layout_slot_6,
    &default_read_word_status_battle_layout,
};

StatusBattleLayoutDependencies dependencies = kDefaultDependencies;

}  // namespace

StatusBattleLayoutDependencies&
status_battle_layout_dependencies() noexcept {
  return dependencies;
}

void reset_status_battle_layout_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl switch_status_mode(std::uint16_t mode) noexcept {
  auto& access = status_battle_layout_dependencies();
  auto* const table = selector_entries();
  access.fill_bytes_status_battle_layout_dependencies(table, static_cast<std::uint32_t>(kTableBytes), 0U);

  for (std::uint16_t layer = 0U;; ++layer) {
    if (layer >= access.read_map_word(6U)) {
      std::uint16_t remaining = 0U;
      auto* entry = table;
      while (remaining < 4U &&
             (access.read_word_status_battle_layout_dependencies(entry, nullptr) & 0x8000U) == 0U) {
        ++remaining;
        entry += kEntryStride;
      }
      remaining &= 3U;
      (void)remaining;
      return;
    }

    for (std::uint16_t row = 0U;
         row < access.read_map_word(4U); ++row) {
      for (std::uint16_t column = 0U;
           column < access.read_map_word(2U); ++column) {
        const auto value = access.map_tile_value(
            column, row, layer);
        if (mode == 1U && static_cast<std::uint8_t>(value) != 0xFFU) {
          auto* const record = access.create_record(
              0x3000U, static_cast<std::uint16_t>(value & 0x00FFU));
          if (record == access.record_at(0x80U)) return;
          (void)access.initialize_record(
              0x3000U, column, row, layer, 0U, 0U, 0U, 0U, 0U,
              record);
        }

        const auto classification =
            static_cast<std::uint16_t>(value & 0xFF00U);
        if (classification == kLastCandidate) continue;
        if (classification < kCandidateBase ||
            classification > kCandidateEnd) {
          continue;
        }

        const auto table_index = static_cast<std::uint16_t>(
            static_cast<std::uint16_t>(classification - kCandidateBase) >>
            8U);
        auto* const entry = table +
            static_cast<std::size_t>(table_index) * kEntryStride;
        access.set_word_bits(
            entry, nullptr, 0x8000U, 0x8000U);
        access.store_status_battle_layout_dependencies_slot_1(entry, nullptr, column);
        access.store_status_battle_layout_dependencies_slot_2(entry, nullptr, row);

        auto x = static_cast<std::uint16_t>(column + 4U);
        auto y = static_cast<std::uint16_t>(row + 4U);
        access.transform_coordinates(
            &x, &y, static_cast<std::uint16_t>(layer + 9U));
        y = static_cast<std::uint16_t>(y + 0x28U);
        access.store_status_battle_layout_dependencies_slot_3(
            entry, nullptr, static_cast<std::uint16_t>(x - 0x18U));
        access.store_status_battle_layout_dependencies_slot_4(entry, nullptr, y);
        access.store_status_battle_layout_dependencies_slot_5(entry, nullptr, 0x50U);
        access.store_status_battle_layout_dependencies_slot_6(entry, nullptr, 0x48U);
      }
    }
  }
}

}  // namespace caocao::native
