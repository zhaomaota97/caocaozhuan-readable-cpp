#include <caocao/native/map_configuration_command.hpp>

#include <caocao/native/action_unit_identity_placement.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/status_records.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedPlacementReceiver = 0x004b5df0U;

constexpr MapConfigurationCommandDependencies kDefaultDependencies = {
    &select_packed_value,
    &configuration_byte_is_three,
    &create_typed_status_record,
    &place_action_unit_identity,
};

MapConfigurationCommandDependencies dependencies = kDefaultDependencies;

}  // namespace

MapConfigurationCommandDependencies&
map_configuration_command_dependencies() noexcept {
  return dependencies;
}

void reset_map_configuration_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl configure_map_from_selector_stream(
    void* stream) noexcept {
  auto& hooks = dependencies;
  const auto first = hooks.read_selector(stream, nullptr, 2U);
  if ((first & 0xffffU) == 0x8000U) return 5U;

  const auto second = hooks.read_selector(stream, nullptr, 4U);
  if (second == 0x80000000U) return 5U;

  const auto third = hooks.read_selector(stream, nullptr, 4U);
  if (third == 0x80000000U) return 5U;

  const auto fourth = hooks.read_selector(stream, nullptr, 0x2bU);
  if ((fourth & 0xffffU) == 0x8000U) return 5U;

  const auto fifth = hooks.read_selector(stream, nullptr, 0x0dU);
  if ((fifth & 0xffffU) == 0x8000U) return 5U;

  if (readable_native_diagnostic_enabled()) {
    std::fprintf(stderr,
                 "map-create id=%04x x=%04x y=%04x payload=%04x "
                 "template=%04x mode=%u\n",
                 static_cast<unsigned>(first & 0xffffU),
                 static_cast<unsigned>(second & 0xffffU),
                 static_cast<unsigned>(third & 0xffffU),
                 static_cast<unsigned>(fourth & 0xffffU),
                 static_cast<unsigned>(fifth & 0xffffU),
                 hooks.configuration_byte_is_three() ? 1U : 0U);
  }

  if (!hooks.configuration_byte_is_three()) {
    (void)hooks.create_record(
        static_cast<std::uint16_t>(first),
        static_cast<std::uint16_t>(second),
        static_cast<std::uint16_t>(third), 0U,
        static_cast<std::uint16_t>(fourth),
        static_cast<std::uint16_t>(fifth));
  } else {
    (void)hooks.place_identity(
        reinterpret_cast<void*>(kFixedPlacementReceiver), nullptr,
        static_cast<std::uint16_t>(first),
        static_cast<std::uint32_t>(static_cast<std::uint8_t>(second)),
        static_cast<std::uint32_t>(static_cast<std::uint8_t>(third)));
  }
  return 1U;
}

}  // namespace caocao::native
