#include <caocao/native/action_unit_message.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/resource_record_loaders.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kDirectRecordOffset = 700U;
constexpr std::uint32_t kRandomRecordOffset = 0x15U;
constexpr std::uint16_t kNoDirectRecord = 0xFFFFU;
constexpr std::array<std::uint32_t, 21> kDirectUnitIds = {
    0x00U, 0x01U, 0x02U, 0x03U, 0x06U, 0x07U, 0x09U,
    0x0DU, 0x0FU, 0x10U, 0x11U, 0x21U, 0x22U, 0x24U,
    0x39U, 0x54U, 0x5FU, 0x6CU, 0x6DU, 0x77U, 0x20U,
};

std::uint8_t __fastcall default_class_byte(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_class_byte(record);
}

const ActionUnitMessageDependencies kDefaultDependencies = {
    &default_class_byte,
    &random_modulo,
    &load_resource_record,
};

ActionUnitMessageDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUnitMessageDependencies& action_unit_message_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_message_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl format_action_unit_message(
    std::uint8_t* output, std::uint32_t unit) noexcept {
  auto& hooks = action_unit_message_dependencies();
  auto record_index = static_cast<std::uint32_t>(kNoDirectRecord);
  for (std::uint32_t index = 0U; index < kDirectUnitIds.size(); ++index) {
    if (unit == kDirectUnitIds[index]) record_index = index;
  }

  if (record_index == kNoDirectRecord) {
    const auto record = reinterpret_cast<const void*>(
        kActionRecords + unit * kActionRecordStride);
    record_index = static_cast<std::uint32_t>(
        hooks.class_byte_action_unit_message_dependencies(record, nullptr)) * 3U +
        hooks.random_modulo(3U) + kRandomRecordOffset;
  }

  std::array<std::uint8_t, 204> record{};
  hooks.load_record_action_unit_message_dependencies(
      record.data(), record_index + kDirectRecordOffset);

  std::size_t output_index = 0U;
  for (std::size_t source_index = 0U;
       record[source_index] != 0U; ++source_index) {
    if (record[source_index] == static_cast<std::uint8_t>('\\') &&
        record[source_index + 1U] == static_cast<std::uint8_t>('n')) {
      output[output_index] = static_cast<std::uint8_t>('\n');
      ++source_index;
    } else {
      output[output_index] = record[source_index];
    }
    ++output_index;
  }
  output[output_index] = 0U;
}

}  // namespace caocao::native
