#include <caocao/native/static_lifecycle_sequences.hpp>

#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

void invoke_default_step(std::uintptr_t address) noexcept {
  switch (address) {
    case 0x0040B592U: clear_global_492e08_40b592(); break;
    case 0x0040B5A1U: register_exit_callback_0040B5A1(); break;
    case 0x0041957FU: initialize_fixed_zero_state_41957f(); break;
    case 0x0041958EU: register_exit_callback_0041958E(); break;
    case 0x0041EF4FU: initialize_fixed_string_state_41ef4f(); break;
    case 0x0041EF5EU: register_exit_callback_0041EF5E(); break;
    case 0x0041EF8EU: initialize_fixed_surface_497aa0_41ef8e(); break;
    case 0x0041EF9DU: register_exit_callback_0041EF9D(); break;
    case 0x00425B7FU: initialize_fixed_surface_497fb0_425b7f(); break;
    case 0x00425B8EU: register_exit_callback_00425B8E(); break;
    case 0x0042B07FU: empty_cdecl_42b07f(); break;
    case 0x0042B08EU: register_exit_callback_0042B08E(); break;
    case 0x0042B2C8U: empty_cdecl_42b2c8(); break;
    case 0x0042B2D7U: register_exit_callback_0042B2D7(); break;
    case 0x0042B401U: clear_fixed_u32_4ac538_42b401(); break;
    case 0x0042B410U: register_exit_callback_0042B410(); break;
    case 0x0042B440U: clear_fixed_u32_4ac640_42b440(); break;
    case 0x0042B44FU: register_exit_callback_0042B44F(); break;
    case 0x0042B47FU: clear_global_4ae4bc_42b47f(); break;
    case 0x0042B48EU: register_exit_callback_0042B48E(); break;
    case 0x0045F89EU: initialize_fixed_fields_45f89e(); break;
    case 0x0045F8ADU: register_exit_callback_0045F8AD(); break;
    case 0x0047435FU: initialize_fixed_window_47435f(); break;
    case 0x0047436EU: register_exit_callback_0047436E(); break;
    case 0x0047439EU: initialize_global_4b69b0_47439e(); break;
    case 0x004743ADU: register_exit_callback_004743AD(); break;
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

CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_40b583,
                                    0x0040B592U, 0x0040B5A1U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_40b5c2,
                                    0x0040B5D1U, 0x0040B5EDU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_40b60e,
                                    0x0040B61DU, 0x0040B639U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_40b65a,
                                    0x0040B669U, 0x0040B685U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_40b6a6,
                                    0x0040B6B5U, 0x0040B6D1U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_40b6f2,
                                    0x0040B701U, 0x0040B71DU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_4109b0,
                                    0x004109BFU, 0x004109CEU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_449a90,
                                    0x00449A9FU, 0x00449AAEU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_44f9e0,
                                    0x0044F9EFU, 0x0044F9FEU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_45e65b,
                                    0x0045E66AU, 0x0045E679U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_476e44,
                                    0x00476E53U, 0x00476E76U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_419570,
                                    0x0041957FU, 0x0041958EU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_41ef40,
                                    0x0041EF4FU, 0x0041EF5EU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_41ef7f,
                                    0x0041EF8EU, 0x0041EF9DU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_425b70,
                                    0x00425B7FU, 0x00425B8EU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_42b070,
                                    0x0042B07FU, 0x0042B08EU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_42b2b9,
                                    0x0042B2C8U, 0x0042B2D7U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_42b3f2,
                                    0x0042B401U, 0x0042B410U)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_42b431,
                                    0x0042B440U, 0x0042B44FU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_42b470,
                                    0x0042B47FU, 0x0042B48EU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_45f88f,
                                    0x0045F89EU, 0x0045F8ADU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_474350,
                                    0x0047435FU, 0x0047436EU)
CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE(initialize_and_register_47438f,
                                    0x0047439EU, 0x004743ADU)

#undef CAOCAO_IMPLEMENT_LIFECYCLE_SEQUENCE

const std::array<StaticLifecycleSequence, 23>&
static_lifecycle_sequences() noexcept {
  static constexpr std::array<StaticLifecycleSequence, 23> sequences = {{
      {"0x0040B583", 0x0040B592U, 0x0040B5A1U,
       &initialize_and_register_40b583},
      {"0x0040B5C2", 0x0040B5D1U, 0x0040B5EDU,
       &initialize_and_register_40b5c2},
      {"0x0040B60E", 0x0040B61DU, 0x0040B639U,
       &initialize_and_register_40b60e},
      {"0x0040B65A", 0x0040B669U, 0x0040B685U,
       &initialize_and_register_40b65a},
      {"0x0040B6A6", 0x0040B6B5U, 0x0040B6D1U,
       &initialize_and_register_40b6a6},
      {"0x0040B6F2", 0x0040B701U, 0x0040B71DU,
       &initialize_and_register_40b6f2},
      {"0x004109B0", 0x004109BFU, 0x004109CEU,
       &initialize_and_register_4109b0},
      {"0x00449A90", 0x00449A9FU, 0x00449AAEU,
       &initialize_and_register_449a90},
      {"0x0044F9E0", 0x0044F9EFU, 0x0044F9FEU,
       &initialize_and_register_44f9e0},
      {"0x0045E65B", 0x0045E66AU, 0x0045E679U,
       &initialize_and_register_45e65b},
      {"0x00476E44", 0x00476E53U, 0x00476E76U,
       &initialize_and_register_476e44},
      {"0x00419570", 0x0041957FU, 0x0041958EU,
       &initialize_and_register_419570},
      {"0x0041EF40", 0x0041EF4FU, 0x0041EF5EU,
       &initialize_and_register_41ef40},
      {"0x0041EF7F", 0x0041EF8EU, 0x0041EF9DU,
       &initialize_and_register_41ef7f},
      {"0x00425B70", 0x00425B7FU, 0x00425B8EU,
       &initialize_and_register_425b70},
      {"0x0042B070", 0x0042B07FU, 0x0042B08EU,
       &initialize_and_register_42b070},
      {"0x0042B2B9", 0x0042B2C8U, 0x0042B2D7U,
       &initialize_and_register_42b2b9},
      {"0x0042B3F2", 0x0042B401U, 0x0042B410U,
       &initialize_and_register_42b3f2},
      {"0x0042B431", 0x0042B440U, 0x0042B44FU,
       &initialize_and_register_42b431},
      {"0x0042B470", 0x0042B47FU, 0x0042B48EU,
       &initialize_and_register_42b470},
      {"0x0045F88F", 0x0045F89EU, 0x0045F8ADU,
       &initialize_and_register_45f88f},
      {"0x00474350", 0x0047435FU, 0x0047436EU,
       &initialize_and_register_474350},
      {"0x0047438F", 0x0047439EU, 0x004743ADU,
       &initialize_and_register_47438f},
  }};
  return sequences;
}

}  // namespace caocao::native
