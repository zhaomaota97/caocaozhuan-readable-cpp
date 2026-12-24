#include <caocao/native/configuration_record_loading.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/sequence_participant_stat.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kConfigurationBase = 0x00492F90U;
constexpr std::uintptr_t kClassBiasAddress = 0x00496E23U;

std::uint32_t __cdecl default_clamped_add(
    std::uint8_t amount, std::uint8_t value,
    std::uint8_t limit) noexcept {
  return saturating_byte_sum(amount, value, limit);
}

std::uint8_t __cdecl default_saturating_subtract(
    std::uint8_t value, std::uint8_t amount) noexcept {
  return byte_saturating_subtract(value, amount);
}

std::uint32_t __cdecl default_kind_flags(std::uint8_t kind) noexcept {
  return kind_flag(kind);
}

const ConfigurationRecordLoadingDependencies kDefaultDependencies = {
    &select_packed_value,
    &calculate_trimmed_participant_stat,
    &configuration_nested_record,
    &default_kind_flags,
    &default_clamped_add,
    &default_saturating_subtract,
    reinterpret_cast<std::uint8_t*>(kClassBiasAddress),
};

ConfigurationRecordLoadingDependencies loading_dependencies =
    kDefaultDependencies;

std::uint16_t read_packed_word(
    void* stream, std::uint32_t selector) noexcept {
  return static_cast<std::uint16_t>(
      configuration_record_loading_dependencies().read_packed(
          stream, nullptr, selector));
}

std::uint32_t read_packed_dword(
    void* stream, std::uint32_t selector) noexcept {
  return configuration_record_loading_dependencies().read_packed(
      stream, nullptr, selector);
}

std::uint8_t normalized_class_bias() noexcept {
  auto& dependencies = configuration_record_loading_dependencies();
  const auto value = static_cast<std::uint8_t>(
      static_cast<std::uint8_t>(dependencies.trimmed_statistic(nullptr, nullptr)) +
      *dependencies.class_bias);
  return static_cast<std::int8_t>(value) < 1 ? 1U : value;
}

void store_word(std::uint8_t* record, std::uint32_t offset,
                std::uint16_t value) noexcept {
  std::memcpy(record + offset, &value, sizeof(value));
}

void store_dword(std::uint8_t* record, std::uint32_t offset,
                 std::uint32_t value) noexcept {
  std::memcpy(record + offset, &value, sizeof(value));
}

std::uint8_t adjusted_class_value(
    std::uint8_t class_bias, std::uint16_t value) noexcept {
  if (value < 0x33U) {
    return static_cast<std::uint8_t>(
        configuration_record_loading_dependencies().clamped_add(
            class_bias, static_cast<std::uint8_t>(value), 0x32U));
  }
  auto adjusted = configuration_record_loading_dependencies()
                      .saturating_subtract(class_bias,
                                           static_cast<std::uint8_t>(value - 0x32U));
  return adjusted == 0U ? 1U : adjusted;
}

void store_class_switch(
    std::uint8_t* record, std::uint16_t selection,
    std::uint16_t word_value, std::uint8_t first_byte,
    std::uint8_t second_byte) noexcept {
  switch (selection) {
    case 3:
    case 5:
      store_word(record, 0x0E, word_value);
      break;
    case 4:
    case 6:
      record[0x0E] = first_byte;
      record[0x0F] = second_byte;
      break;
    default:
      break;
  }
}

void finish_record(std::uint8_t* record) noexcept {
  store_dword(record, 0x14, 0U);
  store_dword(record, 0x18, 0U);
  store_dword(record, 0x1C, 0U);
  record[0x20] = 1U;
  record[0x21] = 1U;
}

}  // namespace

ConfigurationRecordLoadingDependencies&
configuration_record_loading_dependencies() noexcept {
  return loading_dependencies;
}

void reset_configuration_record_loading_dependencies() noexcept {
  loading_dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl load_class_configuration_records(
    void* stream) noexcept {
  const auto class_bias = normalized_class_bias();
  for (std::uint32_t index = 0x0FU; index <= 0x22U; ++index) {
    const auto identity = read_packed_dword(stream, 2U);
    if (static_cast<std::uint16_t>(identity) == 0x8000U) return 5U;
    const auto first = read_packed_dword(stream, 0x26U);
    if (static_cast<std::uint16_t>(first) == 0x8000U) return 5U;
    const auto first_value = read_packed_dword(stream, 4U);
    if (first_value == 0x80000000U) return 5U;
    const auto second_value = read_packed_dword(stream, 4U);
    if (second_value == 0x80000000U) return 5U;
    const auto kind = read_packed_dword(stream, 0x2BU);
    if (static_cast<std::uint16_t>(kind) == 0x8000U) return 5U;
    const auto trim_value = read_packed_dword(stream, 0x3EU);
    if (static_cast<std::uint16_t>(trim_value) == 0x8000U) return 5U;
    const auto switch_value = read_packed_dword(stream, 0x45U);
    if (static_cast<std::uint16_t>(switch_value) == 0x8000U) return 5U;
    const auto mode = read_packed_dword(stream, 7U);
    if (static_cast<std::uint16_t>(mode) == 0x8000U) return 5U;
    const auto first_switch = read_packed_dword(stream, 2U);
    if (static_cast<std::uint16_t>(first_switch) == 0x8000U) return 5U;
    const auto second_switch = read_packed_dword(stream, 4U);
    if (second_switch == 0x80000000U) return 5U;
    const auto third_switch = read_packed_dword(stream, 4U);
    if (third_switch == 0x80000000U) return 5U;

    if (static_cast<std::uint16_t>(identity) != 0xFFFFU) {
      auto retained_first = static_cast<std::uint16_t>(first);
      auto retained_mode = static_cast<std::uint16_t>(mode);
      auto retained_trim = static_cast<std::uint16_t>(trim_value);
      auto retained_switch = static_cast<std::uint8_t>(switch_value);
      if (retained_first == 0xFFFFU) retained_first = 0U;
      if (retained_mode == 0xFFFFU) retained_mode = 1U;
      if (retained_trim == 0xFFFFU) retained_trim = 0U;
      if (static_cast<std::uint16_t>(switch_value) == 0xFFFFU) {
        retained_switch = 2U;
      }

      const auto adjusted_trim =
          adjusted_class_value(class_bias, retained_trim);

      auto& dependencies = configuration_record_loading_dependencies();
      auto* record = dependencies.record_at(
          reinterpret_cast<std::uint8_t*>(kConfigurationBase), index);
      store_dword(record, 0x00,
                  static_cast<std::uint16_t>(identity));
      record[0x04] = static_cast<std::uint8_t>(first_value);
      record[0x05] = static_cast<std::uint8_t>(second_value);
      store_dword(
          record, 0x08,
          (retained_first != 0U ? 4U : 0U) | 2U |
              dependencies.kind_flags(static_cast<std::uint8_t>(kind)));
      record[0x11] = adjusted_trim;
      record[0x10] = retained_switch;
      record[0x0C] = static_cast<std::uint8_t>(retained_mode);
      store_class_switch(record, retained_mode,
                         static_cast<std::uint16_t>(first_switch),
                         static_cast<std::uint8_t>(second_switch),
                         static_cast<std::uint8_t>(third_switch));
      finish_record(record);
    }
  }
  return 1U;
}

std::uint32_t __cdecl load_unit_configuration_records(
    void* stream) noexcept {
  const auto class_bias = normalized_class_bias();
  for (std::uint32_t index = 0x23U; index <= 0x72U; ++index) {
    const auto identity = read_packed_dword(stream, 2U);
    if (static_cast<std::uint16_t>(identity) == 0x8000U) return 5U;
    const auto first_condition = read_packed_dword(stream, 0x26U);
    if (static_cast<std::uint16_t>(first_condition) == 0x8000U) return 5U;
    const auto second_condition = read_packed_dword(stream, 0x26U);
    if (static_cast<std::uint16_t>(second_condition) == 0x8000U) return 5U;
    const auto first_value = read_packed_dword(stream, 4U);
    if (first_value == 0x80000000U) return 5U;
    const auto second_value = read_packed_dword(stream, 4U);
    if (second_value == 0x80000000U) return 5U;
    const auto kind = read_packed_dword(stream, 0x2BU);
    if (static_cast<std::uint16_t>(kind) == 0x8000U) return 5U;
    const auto trim_value = read_packed_dword(stream, 0x3EU);
    if (static_cast<std::uint16_t>(trim_value) == 0x8000U) return 5U;
    const auto switch_value = read_packed_dword(stream, 0x45U);
    if (static_cast<std::uint16_t>(switch_value) == 0x8000U) return 5U;
    const auto mode = read_packed_dword(stream, 7U);
    if (static_cast<std::uint16_t>(mode) == 0x8000U) return 5U;
    const auto first_switch = read_packed_dword(stream, 2U);
    if (static_cast<std::uint16_t>(first_switch) == 0x8000U) return 5U;
    const auto second_switch = read_packed_dword(stream, 4U);
    if (second_switch == 0x80000000U) return 5U;
    const auto third_switch = read_packed_dword(stream, 4U);
    if (third_switch == 0x80000000U) return 5U;

    if (static_cast<std::uint16_t>(identity) != 0xFFFFU) {
      auto retained_first = static_cast<std::uint16_t>(first_condition);
      auto retained_second = static_cast<std::uint16_t>(second_condition);
      auto retained_mode = static_cast<std::uint16_t>(mode);
      auto retained_trim = static_cast<std::uint16_t>(trim_value);
      auto retained_switch = static_cast<std::uint8_t>(switch_value);
      if (retained_first == 0xFFFFU) retained_first = 0U;
      if (retained_second == 0xFFFFU) retained_second = 0U;
      if (retained_mode == 0xFFFFU) retained_mode = 1U;
      if (static_cast<std::uint16_t>(switch_value) == 0xFFFFU) {
        retained_switch = 2U;
      }
      if (retained_trim == 0xFFFFU) retained_trim = 0U;

      const auto adjusted_trim =
          adjusted_class_value(class_bias, retained_trim);

      auto& dependencies = configuration_record_loading_dependencies();
      auto* record = dependencies.record_at(
          reinterpret_cast<std::uint8_t*>(kConfigurationBase), index);
      store_dword(record, 0x00,
                  static_cast<std::uint16_t>(identity));
      record[0x04] = static_cast<std::uint8_t>(first_value);
      record[0x05] = static_cast<std::uint8_t>(second_value);
      store_dword(
          record, 0x08,
          (retained_first != 0U ? 2U : 0U) | 1U |
              (retained_second != 0U ? 4U : 0U) |
              dependencies.kind_flags(static_cast<std::uint8_t>(kind)));
      record[0x11] = adjusted_trim;
      record[0x10] = retained_switch;
      record[0x0C] = static_cast<std::uint8_t>(retained_mode);
      store_class_switch(record, retained_mode,
                         static_cast<std::uint16_t>(first_switch),
                         static_cast<std::uint8_t>(second_switch),
                         static_cast<std::uint8_t>(third_switch));
      finish_record(record);
    }
  }
  return 1U;
}

}  // namespace caocao::native
