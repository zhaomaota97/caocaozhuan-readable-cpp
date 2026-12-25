#include <caocao/native/action_data_loading.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/unit_record_effect.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>

namespace {

int failures = 0;

void check(bool condition, const char* message) {
  if (condition) return;
  std::cerr << "FAILED: " << message << '\n';
  ++failures;
}

bool __cdecl configuration_is_open(std::uint32_t) noexcept { return false; }
bool __cdecl configuration_is_open_for_clear(std::uint32_t) noexcept {
  return true;
}
void* __fastcall coordinate(void*, void*, std::uint8_t*, std::uint32_t) noexcept {
  return nullptr;
}
void __fastcall direction(void*, void*, std::uint32_t) noexcept {}
void __fastcall gauge(void*, void*, std::uint32_t) noexcept {}
void __fastcall configuration(void*, void*, std::uint32_t) noexcept {}
std::uint32_t __cdecl amount() noexcept { return 0; }
std::uint32_t __cdecl add(std::uint32_t, std::uint32_t,
                          std::uint32_t) noexcept { return 1; }
std::uint32_t __cdecl subtract(std::uint32_t, std::uint32_t) noexcept {
  return 1;
}

std::array<std::uint8_t, 0x80> source{};

void* __fastcall image(void*, void*) noexcept {
  return source.data();
}
void __cdecl format(void*, std::uint32_t, void*) noexcept {}
std::uint8_t __fastcall action_class(void*, void*) noexcept { return 0; }
void __fastcall mutation(void*, void*, std::uint32_t) noexcept {}
void __fastcall growth(void*, void*, std::uint32_t,
                       std::uint32_t) noexcept {}

}  // namespace

int main() {
  using namespace caocao::native;

  for (std::size_t index = 0; index < source.size(); ++index) {
    source[index] = static_cast<std::uint8_t>(index * 7U + 3U);
  }

  reset_unit_record_effect_dependencies();
  auto& hooks = unit_record_effect_dependencies();
  hooks.configuration_is_clear = &configuration_is_open;
  hooks.read_coordinate = &coordinate;
  hooks.clear_direction = &direction;
  hooks.update_gauge = &gauge;
  hooks.set_configuration = &configuration;
  hooks.read_amount = &amount;
  hooks.add_clamped = &add;
  hooks.subtract_clamped = &subtract;
  hooks.select_image = &image;
  hooks.format_text = &format;
  hooks.read_class = &action_class;
  hooks.reset_status = &mutation;
  hooks.store_amount = &mutation;
  hooks.store_class = &mutation;
  hooks.set_growth_availability = &growth;
  reset_action_data_loading_dependencies();

  constexpr std::uint32_t index = 2U;
  auto* const actual = differential_action_record(index);
  check(actual != nullptr, "target action record exists");
  if (actual == nullptr) return 1;
  std::fill_n(actual, 0x48, std::uint8_t{0xCC});

  std::array<std::uint8_t, 0x48> expected{};
  expected.fill(0xCC);
  (void)decode_unit_record(
      expected.data(), static_cast<std::uint16_t>(index),
      source.data() + index * 0x20U, 0);

  apply_unit_record_effect(index, 0, 0U);
  check(std::equal(expected.begin(), expected.end(), actual),
        "default identifier decoder uses output + index * 0x20");

  reset_unit_record_effect_dependencies();
  hooks = unit_record_effect_dependencies();
  hooks.configuration_is_clear = &configuration_is_open_for_clear;
  hooks.update_gauge = &gauge;
  hooks.set_configuration = &configuration;
  std::fill_n(actual, 0x48, std::uint8_t{0xCC});
  apply_unit_record_effect(index, 0xFFFF, 0U);
  for (std::size_t offset = 0x2EU; offset < 0x37U; ++offset) {
    check(actual[offset] == 0xFFU,
          "clearing a direction triplet uses indexed base 0x2E");
  }
  for (std::size_t offset = 0x13U; offset < 0x1CU; ++offset) {
    check(actual[offset] == 0xCCU,
          "clearing a direction triplet does not touch indexed base 0x13");
  }

  reset_unit_record_effect_dependencies();
  reset_action_data_loading_dependencies();
  if (failures != 0) return 1;
  std::cout << "unit record effect tests passed\n";
  return 0;
}
