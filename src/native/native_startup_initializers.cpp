#include <caocao/native/native_startup_initializers.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/action_window_exit.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/native_object_wrappers.hpp>
#include <caocao/native/object_table_lifecycles.hpp>
#include <caocao/native/selector_lifecycle.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/startup_lifecycle_wrappers.hpp>
#include <caocao/native/static_lifecycle_sequences.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/thread_lifecycle.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_startup_forwarders.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kThreadVectorAddress = 0x004B7558U;
constexpr std::uintptr_t kLocaleFacetAddress = 0x004BCC00U;
constexpr std::uint32_t kLocaleFacetTable = 0x00487754U;

void invoke_startup_scene() noexcept {
  (void)initialize_startup_scene_and_register_exit();
}

void invoke_startup_registry() noexcept {
  (void)initialize_startup_registry_and_register_exit();
}

void destroy_thread_vector() noexcept {}

void invoke_thread_manager() noexcept {
  initialize_thread_global(reinterpret_cast<void*>(kThreadVectorAddress));
  const auto cleanup = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(&destroy_thread_vector));
  (void)append_heap_vector_boolean(cleanup);
}

void empty_startup_callback() noexcept {}

void clear_fixed_object_byte_at_10(std::uintptr_t address) noexcept {
  (void)initialize_byte_10(reinterpret_cast<void*>(address));
}

void initialize_action_form_tile_container() noexcept {
  clear_fixed_object_byte_at_10(0x004AE4A8U);
}

void initialize_unit_image_container() noexcept {
  clear_fixed_object_byte_at_10(0x004AAB80U);
}

void initialize_map_resource_container() noexcept {
  clear_fixed_object_byte_at_10(0x004AEB38U);
}

void initialize_block_container() noexcept {
  clear_fixed_object_byte_at_10(0x004AAB68U);
}

void initialize_map_marker_container() noexcept {
  clear_fixed_object_byte_at_10(0x004AF4A8U);
}

void initialize_action_image_container() noexcept {
  clear_fixed_object_byte_at_10(0x004AE4C8U);
}

void initialize_scratch_image_container() noexcept {
  clear_fixed_object_byte_at_10(0x004AF490U);
}

void initialize_texture_container() noexcept {
  clear_fixed_object_byte_at_10(0x004AEB50U);
}

void initialize_geometry_texture_container() noexcept {
  clear_fixed_object_byte_at_10(0x004AF478U);
}

void initialize_overview_container() noexcept {
  clear_fixed_object_byte_at_10(0x004A1110U);
}

LPTOP_LEVEL_EXCEPTION_FILTER previous_crt_exception_filter = nullptr;

LONG __stdcall native_crt_exception_filter(
    EXCEPTION_POINTERS* exception_pointers) noexcept {
  auto* const record = exception_pointers->ExceptionRecord;
  if (record->ExceptionCode == 0xE06D7363U &&
      record->NumberParameters == 3U &&
      record->ExceptionInformation[0] == 0x19930520U) {
    // This is the native CRT path for an uncaught C++ exception. The readable
    // build does not throw C++ exceptions, so preserve the terminating result
    // without manufacturing an exception that the original program cannot hit.
    return EXCEPTION_EXECUTE_HANDLER;
  }

  const auto previous = previous_crt_exception_filter;
  if (previous == nullptr || ::IsBadCodePtr(
          reinterpret_cast<FARPROC>(previous)) != 0) {
    return EXCEPTION_CONTINUE_SEARCH;
  }
  return previous(exception_pointers);
}

void install_crt_exception_filter() noexcept {
  previous_crt_exception_filter =
      ::SetUnhandledExceptionFilter(&native_crt_exception_filter);
}

void install_locale_facet_table() noexcept {
  const auto value = kLocaleFacetTable;
  std::memcpy(reinterpret_cast<void*>(kLocaleFacetAddress), &value,
              sizeof(value));
}

}  // namespace

StartupCallbackTable make_native_startup_initializer_table() noexcept {
  StartupCallbackTable table{};
  auto& callbacks =
      table.initializers_invoke_startup_initializers_slot_1;

  // Addresses and order mirror 0x0048B000..0x0048B11C exactly.
  callbacks[0] = nullptr;                                      // 0048B000
  callbacks[1] = &invoke_startup_scene;                        // 0040316A
  callbacks[2] = &invoke_startup_registry;                     // 004031A9
  callbacks[3] = &fixed_identity_main_slot_1;                  // 004036E0
  callbacks[4] = &clear_global_invoke_slot_2;                  // 0040B10E
  callbacks[5] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_1;
  callbacks[6] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_2;
  callbacks[7] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_3;
  callbacks[8] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_4;
  callbacks[9] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_5;
  callbacks[10] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_6;
  callbacks[11] = &initialize_fixed_text_layout_main_slot_1;
  callbacks[12] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_7;
  callbacks[13] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_12;
  callbacks[14] = &identity_global_invoke_slot_1;
  callbacks[15] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_13;
  callbacks[16] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_14;
  callbacks[17] = &fixed_identity_main_slot_3;
  callbacks[18] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_15;
  callbacks[19] = &initialize_selector_entries_and_register_exit;
  callbacks[20] = &initialize_default_selector_and_register_exit;
  callbacks[21] = &initialize_status_record_objects_and_register_exit;
  callbacks[22] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_16;
  callbacks[23] = &initialize_and_register_action_records;
  callbacks[24] = &initialize_and_register_condition_entries;
  callbacks[25] = &initialize_and_register_action_states;
  callbacks[26] = &initialize_and_register_class_entries;
  callbacks[27] = &initialize_and_register_class_actions;
  callbacks[28] = &initialize_and_register_secondary_class_entries;
  callbacks[29] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_17;
  callbacks[30] = &initialize_action_form_tile_container;      // 0042B2F8
  callbacks[31] = &initialize_unit_image_container;            // 0042B311
  callbacks[32] = &initialize_map_resource_container;          // 0042B32A
  callbacks[33] = &initialize_block_container;                 // 0042B343
  callbacks[34] = &initialize_map_marker_container;            // 0042B35C
  callbacks[35] = &initialize_action_image_container;          // 0042B375
  callbacks[36] = &initialize_scratch_image_container;         // 0042B38E
  callbacks[37] = &initialize_texture_container;               // 0042B3A7
  callbacks[38] = &initialize_geometry_texture_container;      // 0042B3C0
  callbacks[39] = &initialize_overview_container;              // 0042B3D9
  callbacks[40] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_18;
  callbacks[41] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_19;
  callbacks[42] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_20;
  callbacks[43] = &empty_startup_callback;                     // 0042C450
  callbacks[44] = &empty_startup_callback;                     // 004327E0
  callbacks[45] = &empty_startup_callback;                     // 00433340
  callbacks[46] = &empty_startup_callback;                     // 00435150
  callbacks[47] = &empty_startup_callback;                     // 00435169
  callbacks[48] = &initialize_unit_records;                    // 0043E480
  callbacks[49] = &empty_startup_callback;                     // 004431A0
  callbacks[50] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_8;
  callbacks[51] = &empty_startup_callback;                     // 00449ACF
  callbacks[52] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_9;
  callbacks[53] = &empty_startup_callback;                     // 00455FD0
  callbacks[54] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_10;
  callbacks[55] = &reset_window_object_and_register_exit;      // 0045F850
  callbacks[56] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_21;
  callbacks[57] = &clear_fixed_six_stride_main_slot_1;         // 00473160
  callbacks[58] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_22;
  callbacks[59] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_23;
  callbacks[60] = &run_fixed_surface_lifecycle;                // 00475907
  callbacks[61] = &run_fixed_medium_lifecycle;                 // 00475946
  callbacks[62] =
      &initialize_and_register_caocao_implement_lifecycle_sequence_slot_11;
  callbacks[63] = &initialize_action_window;                   // 004785D6
  callbacks[64] = &invoke_thread_manager;                      // 0047C608
  callbacks[65] = &empty_startup_callback;                     // 0048059A
  callbacks[66] = &empty_startup_callback;                     // 00480620
  callbacks[67] = &empty_startup_callback;                     // 00480626
  callbacks[68] = &empty_startup_callback;                     // 0048062C
  callbacks[69] = &empty_startup_callback;                     // 00480632
  callbacks[70] = &install_locale_facet_table;                 // 004807DF

  // The native executable runs its three-entry table first. Its first entry
  // is null, 0x00481120 initializes the startup heap vector, and 0x004829F0
  // installs the CRT unhandled-exception filter.
  table.initializers_invoke_startup_initializers_slot_2[0] = nullptr;
  table.initializers_invoke_startup_initializers_slot_2[1] =
      []() noexcept { (void)initialize_heap_vector(); };
  table.initializers_invoke_startup_initializers_slot_2[2] =
      &install_crt_exception_filter;
  return table;
}

}  // namespace caocao::native
