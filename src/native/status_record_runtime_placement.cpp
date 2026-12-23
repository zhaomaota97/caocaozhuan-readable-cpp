#include <caocao/native/status_record_runtime_placement.hpp>

namespace caocao::native {
namespace {

std::uint32_t __cdecl default_find_identifier(std::int16_t) noexcept {
  return 0xffffU;
}

void* __cdecl default_look_up_record(std::uint32_t) noexcept {
  return nullptr;
}

std::uint32_t __fastcall default_read_word(void*) noexcept {
  return 0U;
}

std::uint32_t __cdecl default_place_path(std::uint32_t, std::uint32_t,
                                         std::uint16_t, std::uint16_t,
                                         std::uint16_t, std::uint16_t,
                                         std::uint32_t,
                                         std::uint32_t) noexcept {
  return 0U;
}

std::uint32_t __cdecl default_initialize_payload(void*, std::uint16_t,
                                                  std::uint32_t) noexcept {
  return 0xffffU;
}

void __fastcall default_write_word(void*, std::uint16_t) noexcept {}

const StatusRecordRuntimePlacementDependencies kDefaultDependencies = {
    &default_find_identifier,
    &default_look_up_record,
    &default_read_word,
    &default_read_word,
    &default_read_word,
    &default_read_word,
    &default_read_word,
    &default_place_path,
    &default_initialize_payload,
    &default_write_word,
    &default_write_word,
    &default_write_word,
    &default_write_word,
};

StatusRecordRuntimePlacementDependencies dependencies = kDefaultDependencies;

}  // namespace

StatusRecordRuntimePlacementDependencies&
status_record_runtime_placement_dependencies() noexcept {
  return dependencies;
}

void reset_status_record_runtime_placement_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl place_status_record_at_runtime_location(
    std::int16_t identifier, std::uint16_t destination_x,
    std::uint16_t destination_y, std::uint16_t payload_selector) noexcept {
  auto& hooks = status_record_runtime_placement_dependencies();
  if (payload_selector > 3U) payload_selector = 0U;

  const auto index =
      static_cast<std::uint16_t>(hooks.find_identifier(identifier));
  if (index >= 0x80U) return 0xffffU;

  auto* record = hooks.look_up_record(index);
  if ((hooks.read_state(record) & 0xffffU) != 4U) return 0xffffU;

  const auto field_4 = hooks.read_field_4(record);
  const auto field_6 = hooks.read_field_6(record);
  const auto field_a = hooks.read_field_a(record);
  const auto field_c = hooks.read_field_c(record);
  if (hooks.place_path(field_c, field_a,
                       static_cast<std::uint16_t>(field_6),
                       static_cast<std::uint16_t>(field_4), destination_x,
                       destination_y, 1U, 0U) != 1U) {
    return 0xffffU;
  }

  if ((hooks.initialize_payload(record, payload_selector, 0U) & 0xffffU) ==
      0xffffU) {
    return 0xffffU;
  }

  hooks.write_state(record, 2U);
  hooks.write_field_2c(record, 0U);
  hooks.update_payload_marker(record, 0U);
  hooks.write_first_word(record, 0U);
  return 0U;
}

}  // namespace caocao::native
