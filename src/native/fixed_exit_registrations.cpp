#include <caocao/native/fixed_exit_registrations.hpp>

#include <caocao/native/startup_heap.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

FixedExitRegistrationEntry entry = &append_heap_vector_boolean;

std::int32_t register_callback(std::uint32_t callback) noexcept {
  return entry(callback);
}

}  // namespace

FixedExitRegistrationEntry& fixed_exit_registration_entry() noexcept {
  return entry;
}

void reset_fixed_exit_registration_entry() noexcept {
  entry = &append_heap_vector_boolean;
}

#define CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot, callback) \
  std::int32_t __cdecl register_fixed_exit_callback_##slot() noexcept { \
    return register_callback(static_cast<std::uint32_t>(callback)); \
  }

CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_01, 0x0040319AU)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_02, 0x004031D9U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_03, 0x0040B5B3U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_04, 0x0040B5FFU)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_05, 0x0040B64BU)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_06, 0x0040B697U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_07, 0x0040B6E3U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_08, 0x0040B72FU)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_09, 0x004109E0U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_10, 0x004195A0U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_11, 0x0041EF70U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_12, 0x0041EFAFU)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_13, 0x00425BA0U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_14, 0x004267BEU)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_15, 0x00426806U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_16, 0x00426856U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_17, 0x0042B0A0U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_18, 0x0042B0F0U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_19, 0x0042B149U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_20, 0x0042B19FU)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_21, 0x0042B1F5U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_22, 0x0042B24BU)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_23, 0x0042B2A1U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_24, 0x0042B2E9U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_25, 0x0042B422U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_26, 0x0042B461U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_27, 0x0042B4A0U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_28, 0x0043E4BEU)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_29, 0x00449AC0U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_30, 0x0044FA10U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_31, 0x0045E68BU)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_32, 0x0045F880U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_33, 0x0045F8BFU)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_34, 0x00474380U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_35, 0x004743BFU)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_36, 0x00475919U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_37, 0x00475958U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_38, 0x00476E88U)
CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION(slot_39, 0x00478606U)

#undef CAOCAO_IMPLEMENT_FIXED_EXIT_REGISTRATION

const std::array<FixedExitRegistration, 39>&
fixed_exit_registrations() noexcept {
  static constexpr std::array<FixedExitRegistration, 39> registrations = {{
      {"0x00403188", 0x0040319AU, &register_fixed_exit_callback_slot_01},
      {"0x004031C7", 0x004031D9U, &register_fixed_exit_callback_slot_02},
      {"0x0040B5A1", 0x0040B5B3U, &register_fixed_exit_callback_slot_03},
      {"0x0040B5ED", 0x0040B5FFU, &register_fixed_exit_callback_slot_04},
      {"0x0040B639", 0x0040B64BU, &register_fixed_exit_callback_slot_05},
      {"0x0040B685", 0x0040B697U, &register_fixed_exit_callback_slot_06},
      {"0x0040B6D1", 0x0040B6E3U, &register_fixed_exit_callback_slot_07},
      {"0x0040B71D", 0x0040B72FU, &register_fixed_exit_callback_slot_08},
      {"0x004109CE", 0x004109E0U, &register_fixed_exit_callback_slot_09},
      {"0x0041958E", 0x004195A0U, &register_fixed_exit_callback_slot_10},
      {"0x0041EF5E", 0x0041EF70U, &register_fixed_exit_callback_slot_11},
      {"0x0041EF9D", 0x0041EFAFU, &register_fixed_exit_callback_slot_12},
      {"0x00425B8E", 0x00425BA0U, &register_fixed_exit_callback_slot_13},
      {"0x004267AC", 0x004267BEU, &register_fixed_exit_callback_slot_14},
      {"0x004267F4", 0x00426806U, &register_fixed_exit_callback_slot_15},
      {"0x00426844", 0x00426856U, &register_fixed_exit_callback_slot_16},
      {"0x0042B08E", 0x0042B0A0U, &register_fixed_exit_callback_slot_17},
      {"0x0042B0DE", 0x0042B0F0U, &register_fixed_exit_callback_slot_18},
      {"0x0042B137", 0x0042B149U, &register_fixed_exit_callback_slot_19},
      {"0x0042B18D", 0x0042B19FU, &register_fixed_exit_callback_slot_20},
      {"0x0042B1E3", 0x0042B1F5U, &register_fixed_exit_callback_slot_21},
      {"0x0042B239", 0x0042B24BU, &register_fixed_exit_callback_slot_22},
      {"0x0042B28F", 0x0042B2A1U, &register_fixed_exit_callback_slot_23},
      {"0x0042B2D7", 0x0042B2E9U, &register_fixed_exit_callback_slot_24},
      {"0x0042B410", 0x0042B422U, &register_fixed_exit_callback_slot_25},
      {"0x0042B44F", 0x0042B461U, &register_fixed_exit_callback_slot_26},
      {"0x0042B48E", 0x0042B4A0U, &register_fixed_exit_callback_slot_27},
      {"0x0043E4AC", 0x0043E4BEU, &register_fixed_exit_callback_slot_28},
      {"0x00449AAE", 0x00449AC0U, &register_fixed_exit_callback_slot_29},
      {"0x0044F9FE", 0x0044FA10U, &register_fixed_exit_callback_slot_30},
      {"0x0045E679", 0x0045E68BU, &register_fixed_exit_callback_slot_31},
      {"0x0045F86E", 0x0045F880U, &register_fixed_exit_callback_slot_32},
      {"0x0045F8AD", 0x0045F8BFU, &register_fixed_exit_callback_slot_33},
      {"0x0047436E", 0x00474380U, &register_fixed_exit_callback_slot_34},
      {"0x004743AD", 0x004743BFU, &register_fixed_exit_callback_slot_35},
      {"0x00475907", 0x00475919U, &register_fixed_exit_callback_slot_36},
      {"0x00475946", 0x00475958U, &register_fixed_exit_callback_slot_37},
      {"0x00476E76", 0x00476E88U, &register_fixed_exit_callback_slot_38},
      {"0x004785F4", 0x00478606U, &register_fixed_exit_callback_slot_39},
  }};
  return registrations;
}

}  // namespace caocao::native
