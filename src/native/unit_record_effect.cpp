#include <caocao/native/unit_record_effect.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionRecordLimit = 0x200U;
constexpr std::uint32_t kProgressThreshold = 0x32U;

bool __cdecl default_configuration_is_clear(std::uint32_t index) noexcept {
  using Entry = bool(__cdecl*)(std::uint32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041A190U))(
      index);
}

void* __fastcall default_read_coordinate(
    void* action_record, void* unused_edx, std::uint8_t* output,
    std::uint32_t selector) noexcept {
  using Entry = void*(__fastcall*)(
      void*, void*, std::uint8_t*, std::uint32_t);
  (void)unused_edx;
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0040E030U))(
      action_record, nullptr, output, selector);
}

void __fastcall default_clear_direction(
    void* action_record, void* unused_edx, std::uint32_t selector) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint32_t);
  (void)unused_edx;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00407DC4U))(
      action_record, nullptr, selector);
}

void __fastcall default_update_gauge(
    void* gauge_state, void* unused_edx,
    std::uint32_t packed_coordinate) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint32_t);
  (void)unused_edx;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0040D910U))(
      gauge_state, nullptr, packed_coordinate);
}

void __fastcall default_set_configuration(
    void* action_record, void* unused_edx, std::uint32_t value) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint32_t);
  (void)unused_edx;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0040DFB0U))(
      action_record, nullptr, value);
}

std::uint32_t __cdecl default_read_amount() noexcept {
  using Entry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0040C14FU))();
}

std::uint32_t __cdecl default_add_clamped(
    std::uint32_t value, std::uint32_t amount,
    std::uint32_t limit) noexcept {
  using Entry = std::uint32_t(__cdecl*)(
      std::uint32_t, std::uint32_t, std::uint32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0047FA89U))(
      value, amount, limit);
}

std::uint32_t __cdecl default_subtract_clamped(
    std::uint32_t value, std::uint32_t amount) noexcept {
  using Entry = std::uint32_t(__cdecl*)(std::uint32_t, std::uint32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0047FA9EU))(
      value, amount);
}

void* __fastcall default_select_image(
    void* image_context, void* unused_edx) noexcept {
  using Entry = void*(__fastcall*)(void*, void*);
  (void)unused_edx;
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0040E090U))(
      image_context, nullptr);
}

void __cdecl default_format_text(
    void* format, std::uint32_t zero, void* output) noexcept {
  using Entry = void(__cdecl*)(void*, std::uint32_t, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041B51EU))(
      format, zero, output);
}

void __cdecl default_append_identifier(
    void* output, std::uint32_t index, std::uint32_t zero) noexcept {
  using Entry = void(__cdecl*)(void*, std::uint32_t, std::uint32_t);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041B606U))(
      output, index, zero);
}

std::uint8_t __fastcall default_read_class(
    void* action_record, void* unused_edx) noexcept {
  using Entry = std::uint8_t(__fastcall*)(void*, void*);
  (void)unused_edx;
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00406610U))(
      action_record, nullptr);
}

void __fastcall default_reset_status(
    void* action_record, void* unused_edx, std::uint32_t value) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint32_t);
  (void)unused_edx;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0040E010U))(
      action_record, nullptr, value);
}

void __fastcall default_store_amount(
    void* action_record, void* unused_edx, std::uint32_t value) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint32_t);
  (void)unused_edx;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x004073B8U))(
      action_record, nullptr, value);
}

void __fastcall default_store_class(
    void* action_record, void* unused_edx, std::uint32_t value) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint32_t);
  (void)unused_edx;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0040DFF0U))(
      action_record, nullptr, value);
}

void __fastcall default_set_growth_availability(
    void* action_record, void* unused_edx, std::uint32_t selector,
    std::uint32_t enabled) noexcept {
  using Entry = void(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t);
  (void)unused_edx;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00407FE7U))(
      action_record, nullptr, selector, enabled);
}

constexpr UnitRecordEffectDependencies kDefaultDependencies = {
    &default_configuration_is_clear,
    &default_read_coordinate,
    &default_clear_direction,
    &default_update_gauge,
    &default_set_configuration,
    &default_read_amount,
    &default_add_clamped,
    &default_subtract_clamped,
    &default_select_image,
    &default_format_text,
    &default_append_identifier,
    &default_read_class,
    &default_reset_status,
    &default_store_amount,
    &default_store_class,
    &default_set_growth_availability,
};

UnitRecordEffectDependencies dependencies = kDefaultDependencies;

std::uint32_t pack_coordinate(
    const std::array<std::uint8_t, 3>& bytes) noexcept {
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U);
}

}  // namespace

UnitRecordEffectDependencies& unit_record_effect_dependencies() noexcept {
  return dependencies;
}

void reset_unit_record_effect_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl apply_unit_record_effect(
    std::uint32_t action_index, std::int32_t operation,
    std::uint32_t value) noexcept {
  if (action_index >= kActionRecordLimit) return;

  auto& hooks = dependencies;
  auto* const action_record = differential_action_record(action_index);
  const auto record_bits = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(action_record));
  if (operation == 0xFFFF || operation == 0xFF) {
    if (hooks.configuration_is_clear(action_index)) {
      std::array<std::array<std::uint8_t, 3>, 3> coordinates{};
      for (std::uint32_t selector = 0U; selector < 3U; ++selector) {
        (void)hooks.read_coordinate(
            action_record, nullptr, coordinates[selector].data(), selector);
      }
      for (std::uint32_t selector = 0U; selector < 3U; ++selector) {
        hooks.clear_direction(
            action_record, nullptr,
            (record_bits & 0xFFFFFF00U) | (selector & 0xFFU));
      }
      for (const auto& coordinate : coordinates) {
        hooks.update_gauge(
            reinterpret_cast<void*>(0x004B0770U), nullptr,
            pack_coordinate(coordinate));
      }
    }
    hooks.set_configuration(action_record, nullptr, 0xFFU);
    return;
  }

  if (operation != 0 || hooks.configuration_is_clear(action_index)) return;

  auto amount = hooks.read_amount() & 0xFFU;
  amount = value <= kProgressThreshold
      ? hooks.add_clamped(amount, value, kProgressThreshold)
      : hooks.subtract_clamped(amount, value - kProgressThreshold);
  if (amount < 1U) amount = 1U;

  auto* const image = hooks.select_image(
      reinterpret_cast<void*>(0x004AE4C8U), nullptr);
  hooks.format_text(
      reinterpret_cast<void*>(0x0048BB60U), 0U, image);
  auto* const identified_image = hooks.select_image(
      reinterpret_cast<void*>(0x004AE4C8U), nullptr);
  hooks.append_identifier(identified_image, action_index, 0U);

  auto action_class = hooks.read_class(action_record, nullptr);
  if (action_class <= 0x26U) {
    const auto adjustment = amount >= 0x1EU
        ? std::uint8_t{2U}
        : static_cast<std::uint8_t>(amount >= 0x0FU ? 1U : 0U);
    action_class = static_cast<std::uint8_t>(action_class + adjustment);
  }

  hooks.reset_status(action_record, nullptr, 0U);
  hooks.store_amount(action_record, nullptr, amount);
  hooks.store_class(action_record, nullptr, action_class);
  hooks.set_growth_availability(action_record, nullptr, 0U, 1U);
  hooks.set_growth_availability(action_record, nullptr, 1U, 1U);
  hooks.set_configuration(action_record, nullptr, 0U);
}

}  // namespace caocao::native
