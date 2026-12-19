#include <caocao/native/status_records.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/status_render.hpp>

#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint16_t kMissingRecord = 0xffffU;
constexpr std::uint32_t kRecordCount = 0x80U;

void store_u16(void* object, std::size_t offset,
               std::uint16_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

const StatusRecordDependencies kDefaultDependencies = {
    &render_status_map_428b05,
};

StatusRecordDependencies dependencies = kDefaultDependencies;

}  // namespace

StatusRecordDependencies& status_record_dependencies() noexcept {
  return dependencies;
}

void reset_status_record_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint16_t lookup_status_record_42896a(
    std::int16_t identifier) noexcept {
  const auto expected = static_cast<std::uint16_t>(identifier);
  for (std::uint16_t index = 0; index < kRecordCount; ++index) {
    const auto* record = status_record_object_426aa8(index);
    if ((field_u16_418e50(record) & 0x8000U) != 0U &&
        field_u16_42ac90(record) == expected) {
      return index;
    }
  }
  return kMissingRecord;
}

void* status_record_coordinates_4289f8(
    const void* identifier) noexcept {
  const auto index = lookup_status_record_42896a(
      static_cast<std::int16_t>(field_u16_42a910(identifier)));
  if (index == kMissingRecord) return nullptr;

  const auto* record = status_record_object_426aa8(index);
  std::uint16_t x = 0U;
  std::uint16_t y = 0U;
  copy_word_pair_42ae90(record, &x, &y);
  set_status_record_coordinates_49ced8(x, y);

  return status_record_coordinates_49ced8();
}

std::uint32_t classify_status_record_428a69(
    const void* identifier) noexcept {
  const auto index = lookup_status_record_42896a(
      static_cast<std::int16_t>(field_u16_42a910(identifier)));
  if (index == kMissingRecord) return 0xffU;

  const auto state = field_u16_42af70(
      status_record_object_426aa8(index));
  if (state <= 1U) return 1U;
  if (state <= 3U) return 3U;
  return 0xffU;
}

std::uint32_t clear_status_record_428b22(
    std::int16_t identifier) noexcept {
  const auto index = lookup_status_record_42896a(identifier);
  if (index >= kRecordCount) return 0xffffU;

  clear_word_42abf0(status_record_object_426aa8(index));
  if (static_cast<std::uint16_t>(identifier) == 0x1000U) {
    set_selected_status_record_word_49cee4(0xffffU);
  }
  return 0U;
}

void assign_status_record_template_42a4b0(
    void* record, std::uint32_t encoded_index) noexcept {
  store_u32(record, 0x34U, byte_table_426871(encoded_index));
  store_u16(record, 0x2aU,
            static_cast<std::uint16_t>(
                byte_table_byte_426871(encoded_index, 1U)));
}

std::uint32_t configure_status_record_428b87(
    std::int16_t identifier, std::int16_t first_value,
    std::int16_t second_value) noexcept {
  const auto index = lookup_status_record_42896a(identifier);
  if (index >= kRecordCount) return 0xffffffffU;

  auto* record = status_record_object_426aa8(index);
  store_u16_42acb0(record, 0U);
  if (first_value != -1) {
    store_u16_42af30(record, static_cast<std::uint16_t>(first_value));
    assign_status_record_template_42a4b0(
        record, static_cast<std::uint16_t>(first_value));
  }
  if (second_value != -1) {
    store_u16_42af50(record,
                     static_cast<std::uint16_t>(second_value));
  }
  dependencies.render_status_map_428b05();
  return 0U;
}

}  // namespace caocao::native
