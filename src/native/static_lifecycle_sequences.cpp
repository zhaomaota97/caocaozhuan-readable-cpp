#include <caocao/native/static_lifecycle_sequences.hpp>

#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/fixed_receiver_wrappers.hpp>
#include <caocao/native/resource_bridge_wrappers.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_initialization.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

void invoke_default_step(std::uintptr_t address) noexcept {
  switch (address) {
    case 0x0040B592U: clear_global_invoke_default_step_slot_1(); break;
    case 0x0040B5A1U: register_fixed_exit_callback_slot_03(); break;
    case 0x0040B5D1U: (void)initialize_mgc_icon(); break;
    case 0x0040B5EDU: register_fixed_exit_callback_slot_04(); break;
    case 0x0040B61DU: (void)initialize_mgc_subicon(); break;
    case 0x0040B639U: register_fixed_exit_callback_slot_05(); break;
    case 0x0040B669U: (void)initialize_item_icon(); break;
    case 0x0040B685U: register_fixed_exit_callback_slot_06(); break;
    case 0x0040B6B5U: (void)initialize_item_subicon(); break;
    case 0x0040B6D1U: register_fixed_exit_callback_slot_07(); break;
    case 0x0040B701U: (void)initialize_command_icon(); break;
    case 0x0040B71DU: register_fixed_exit_callback_slot_08(); break;
    case 0x004109BFU: (void)initialize_fixed_run_slot_1(); break;
    case 0x004109CEU: register_fixed_exit_callback_slot_09(); break;
    case 0x0041957FU: initialize_fixed_zero_state(); break;
    case 0x0041958EU: register_fixed_exit_callback_slot_10(); break;
    case 0x0041EF4FU: initialize_fixed_string_state(); break;
    case 0x0041EF5EU: register_fixed_exit_callback_slot_11(); break;
    case 0x0041EF8EU: initialize_fixed_surface_invoke_default_step_slot_1(); break;
    case 0x0041EF9DU: register_fixed_exit_callback_slot_12(); break;
    case 0x00425B7FU: initialize_fixed_surface_invoke_default_step_slot_2(); break;
    case 0x00425B8EU: register_fixed_exit_callback_slot_13(); break;
    case 0x0042B07FU: empty_cdecl_invoke_default_step_slot_1(); break;
    case 0x0042B08EU: register_fixed_exit_callback_slot_17(); break;
    case 0x0042B2C8U: empty_cdecl_invoke_default_step_slot_2(); break;
    case 0x0042B2D7U: register_fixed_exit_callback_slot_24(); break;
    case 0x0042B401U: clear_fixed_u32_invoke_default_step_slot_1(); break;
    case 0x0042B410U: register_fixed_exit_callback_slot_25(); break;
    case 0x0042B440U: clear_fixed_u32_invoke_default_step_slot_2(); break;
    case 0x0042B44FU: register_fixed_exit_callback_slot_26(); break;
    case 0x0042B47FU: clear_global_invoke_default_step_slot_2(); break;
    case 0x0042B48EU: register_fixed_exit_callback_slot_27(); break;
    case 0x00449A9FU: (void)initialize_fixed_run_slot_2(); break;
    case 0x00449AAEU: register_fixed_exit_callback_slot_29(); break;
    case 0x0044F9EFU: initialize_nested_global(); break;
    case 0x0044F9FEU: register_fixed_exit_callback_slot_30(); break;
    case 0x0045E66AU: (void)initialize_fixed_run_slot_3(); break;
    case 0x0045E679U: register_fixed_exit_callback_slot_31(); break;
    case 0x0045F89EU: initialize_fixed_fields(); break;
    case 0x0045F8ADU: register_fixed_exit_callback_slot_33(); break;
    case 0x0047435FU: initialize_fixed_window(); break;
    case 0x0047436EU: register_fixed_exit_callback_slot_34(); break;
    case 0x0047439EU: initialize_global_invoke_default_step(); break;
    case 0x004743ADU: register_fixed_exit_callback_slot_35(); break;
    case 0x00476E53U: initialize_fixed_window_images(); break;
    case 0x00476E76U: register_fixed_exit_callback_slot_38(); break;
    default: break;
  }
}

StaticLifecycleStepEntry entry = &invoke_default_step;

}  // namespace

StaticLifecycleStepEntry& static_lifecycle_step_entry() noexcept {
  return entry;
}

void reset_static_lifecycle_step_entry() noexcept {
  entry = &invoke_default_step;
}

#define CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(address, first, second) \
  void __cdecl address() noexcept { \
    entry(static_cast<std::uintptr_t>(first)); \
    entry(static_cast<std::uintptr_t>(second)); \
  }

CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_1,
                                    0x0040B592U, 0x0040B5A1U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_2,
                                    0x0040B5D1U, 0x0040B5EDU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_3,
                                    0x0040B61DU, 0x0040B639U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_4,
                                    0x0040B669U, 0x0040B685U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_5,
                                    0x0040B6B5U, 0x0040B6D1U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_6,
                                    0x0040B701U, 0x0040B71DU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_7,
                                    0x004109BFU, 0x004109CEU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_8,
                                    0x00449A9FU, 0x00449AAEU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_9,
                                    0x0044F9EFU, 0x0044F9FEU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_10,
                                    0x0045E66AU, 0x0045E679U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_11,
                                    0x00476E53U, 0x00476E76U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_12,
                                    0x0041957FU, 0x0041958EU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_13,
                                    0x0041EF4FU, 0x0041EF5EU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_14,
                                    0x0041EF8EU, 0x0041EF9DU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_15,
                                    0x00425B7FU, 0x00425B8EU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_16,
                                    0x0042B07FU, 0x0042B08EU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_17,
                                    0x0042B2C8U, 0x0042B2D7U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_18,
                                    0x0042B401U, 0x0042B410U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_19,
                                    0x0042B440U, 0x0042B44FU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_20,
                                    0x0042B47FU, 0x0042B48EU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_21,
                                    0x0045F89EU, 0x0045F8ADU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_22,
                                    0x0047435FU, 0x0047436EU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_caocao_implement_lifecycle_sequence_slot_23,
                                    0x0047439EU, 0x004743ADU)

#undef CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE

const std::array<StaticLifecycleSequence, 23>&
static_lifecycle_sequences() noexcept {
  static constexpr std::array<StaticLifecycleSequence, 23> sequences = {{
      {"0x0040B583", 0x0040B592U, 0x0040B5A1U,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_1},
      {"0x0040B5C2", 0x0040B5D1U, 0x0040B5EDU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_2},
      {"0x0040B60E", 0x0040B61DU, 0x0040B639U,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_3},
      {"0x0040B65A", 0x0040B669U, 0x0040B685U,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_4},
      {"0x0040B6A6", 0x0040B6B5U, 0x0040B6D1U,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_5},
      {"0x0040B6F2", 0x0040B701U, 0x0040B71DU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_6},
      {"0x004109B0", 0x004109BFU, 0x004109CEU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_7},
      {"0x00449A90", 0x00449A9FU, 0x00449AAEU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_8},
      {"0x0044F9E0", 0x0044F9EFU, 0x0044F9FEU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_9},
      {"0x0045E65B", 0x0045E66AU, 0x0045E679U,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_10},
      {"0x00476E44", 0x00476E53U, 0x00476E76U,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_11},
      {"0x00419570", 0x0041957FU, 0x0041958EU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_12},
      {"0x0041EF40", 0x0041EF4FU, 0x0041EF5EU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_13},
      {"0x0041EF7F", 0x0041EF8EU, 0x0041EF9DU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_14},
      {"0x00425B70", 0x00425B7FU, 0x00425B8EU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_15},
      {"0x0042B070", 0x0042B07FU, 0x0042B08EU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_16},
      {"0x0042B2B9", 0x0042B2C8U, 0x0042B2D7U,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_17},
      {"0x0042B3F2", 0x0042B401U, 0x0042B410U,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_18},
      {"0x0042B431", 0x0042B440U, 0x0042B44FU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_19},
      {"0x0042B470", 0x0042B47FU, 0x0042B48EU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_20},
      {"0x0045F88F", 0x0045F89EU, 0x0045F8ADU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_21},
      {"0x00474350", 0x0047435FU, 0x0047436EU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_22},
      {"0x0047438F", 0x0047439EU, 0x004743ADU,
       &initialize_and_register_caocao_implement_lifecycle_sequence_slot_23},
  }};
  return sequences;
}

}  // namespace caocao::native
