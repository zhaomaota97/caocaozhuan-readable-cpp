#include <caocao/native/action_list.hpp>
#include <caocao/native/configuration_window_procedure.hpp>
#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/dialog_tracking_procedures.hpp>
#include <caocao/native/list_control_procedures.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/settings_dialog.hpp>
#include <caocao/native/status_window_setup.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <source_location>

namespace {

void expect_equal(std::uintptr_t actual, std::uintptr_t expected,
                  const std::source_location& location =
                      std::source_location::current()) {
  if (actual != expected) {
    std::cerr << location.line() << std::endl << expected << std::endl
              << actual << std::endl;
    std::abort();
  }
}

struct CapturedCall {
  void* instance = nullptr;
  void* parent = nullptr;
  std::uintptr_t template_name = 0;
  std::uintptr_t procedure = 0;
  void* parameter = nullptr;
  std::uint32_t count = 0;
  std::intptr_t return_value = -1;
};

CapturedCall captured;

std::intptr_t __stdcall capture_dialog_call(
    void* instance, const char* template_name, void* parent,
    void* dialog_procedure, std::intptr_t parameter) noexcept {
  captured.instance = instance;
  captured.parent = parent;
  captured.template_name = reinterpret_cast<std::uintptr_t>(template_name);
  captured.procedure = reinterpret_cast<std::uintptr_t>(dialog_procedure);
  captured.parameter = reinterpret_cast<void*>(parameter);
  captured.count += 1U;
  return captured.return_value;
}

std::uintptr_t load_pointer(
    const std::array<std::uint8_t, 0x2100>& object,
    std::size_t offset) {
  std::uintptr_t value = 0;
  std::memcpy(&value, object.data() + offset, sizeof(value));
  return value;
}

std::uint32_t load_u32(
    const std::array<std::uint8_t, 0x2100>& object,
    std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, object.data() + offset, sizeof(value));
  return value;
}

}  // namespace

int main() {
  using namespace caocao::native;
  expect_equal(
      reinterpret_cast<std::uintptr_t>(resolve_readable_dialog_procedure(
          reinterpret_cast<void*>(0x0041BADDU))),
      reinterpret_cast<std::uintptr_t>(&configuration_window_procedure));
  expect_equal(
      reinterpret_cast<std::uintptr_t>(resolve_readable_dialog_procedure(
          reinterpret_cast<void*>(0x0046CE1CU))),
      reinterpret_cast<std::uintptr_t>(&selection_window_procedure));
  expect_equal(
      reinterpret_cast<std::uintptr_t>(resolve_readable_dialog_procedure(
          reinterpret_cast<void*>(0x0046CEA9U))),
      reinterpret_cast<std::uintptr_t>(&list_control_window_run_slot_2));
  expect_equal(
      reinterpret_cast<std::uintptr_t>(resolve_readable_dialog_procedure(
          reinterpret_cast<void*>(0x0046CF36U))),
      reinterpret_cast<std::uintptr_t>(&list_control_window_run_slot_3));
  expect_equal(
      reinterpret_cast<std::uintptr_t>(resolve_readable_dialog_procedure(
          reinterpret_cast<void*>(0x0046D00BU))),
      reinterpret_cast<std::uintptr_t>(&configuration_window_procedure));
  expect_equal(
      reinterpret_cast<std::uintptr_t>(resolve_readable_dialog_procedure(
          reinterpret_cast<void*>(0x0046D0F8U))),
      reinterpret_cast<std::uintptr_t>(&dialog_tracking_window));
  expect_equal(
      reinterpret_cast<std::uintptr_t>(resolve_readable_dialog_procedure(
          reinterpret_cast<void*>(0x00479164U))),
      reinterpret_cast<std::uintptr_t>(&dispatch_settings_dialog));
  expect_equal(
      reinterpret_cast<std::uintptr_t>(resolve_readable_dialog_procedure(
          reinterpret_cast<void*>(0x0047AE9CU))),
      reinterpret_cast<std::uintptr_t>(&action_panel_dialog_proc));
  expect_equal(
      reinterpret_cast<std::uintptr_t>(resolve_readable_dialog_procedure(
          reinterpret_cast<void*>(0x004195AFU))),
      reinterpret_cast<std::uintptr_t>(&status_window_proc_slot0));
  expect_equal(
      reinterpret_cast<std::uintptr_t>(resolve_readable_dialog_procedure(
          reinterpret_cast<void*>(0x004199CBU))),
      reinterpret_cast<std::uintptr_t>(&status_window_proc_slot1));
  expect_equal(
      reinterpret_cast<std::uintptr_t>(resolve_readable_dialog_procedure(
          reinterpret_cast<void*>(0x00419AE8U))),
      reinterpret_cast<std::uintptr_t>(&status_window_proc_slot2));
  expect_equal(
      reinterpret_cast<std::uintptr_t>(resolve_readable_dialog_procedure(
          reinterpret_cast<void*>(0x00419C05U))),
      reinterpret_cast<std::uintptr_t>(&status_window_proc_slot3));
  const auto unknown_procedure = reinterpret_cast<void*>(0x12345678U);
  expect_equal(
      reinterpret_cast<std::uintptr_t>(resolve_readable_dialog_procedure(
          unknown_procedure)),
      reinterpret_cast<std::uintptr_t>(unknown_procedure));

  const auto previous = dialog_box_param_a_entry();
  const auto previous_create = create_dialog_param_a_entry();
  const auto previous_instance = dialog_instance();
  const auto previous_parent = dialog_parent();
  if (previous == nullptr || previous_create == nullptr) std::abort();
  set_dialog_box_param_a_entry(&capture_dialog_call);
  set_create_dialog_param_a_entry(&capture_dialog_call);
  const auto dialog_instance_value = reinterpret_cast<void*>(0x00400000U);
  set_dialog_instance(dialog_instance_value);
  const auto globals_parent = reinterpret_cast<void*>(0x45670000U);
  set_dialog_parent(globals_parent);

  alignas(4) std::array<std::uint8_t, 0x2100> object{};
  const auto instance = reinterpret_cast<void*>(0x12340000U);
  const auto parent = reinterpret_cast<void*>(0x23450000U);
  const auto configuration_result = open_configuration_dialog(
      object.data(), nullptr, instance, parent);
  expect_equal(static_cast<std::uintptr_t>(configuration_result),
               static_cast<std::uintptr_t>(-1));
  expect_equal(load_pointer(object, 0x54),
               reinterpret_cast<std::uintptr_t>(parent));
  expect_equal(captured.count, 1U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.instance),
               reinterpret_cast<std::uintptr_t>(instance));
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent),
               reinterpret_cast<std::uintptr_t>(parent));
  expect_equal(captured.template_name, 0x145U);
  expect_equal(captured.procedure, 0x0046d00bU);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parameter),
               reinterpret_cast<std::uintptr_t>(object.data()));

  captured = {};
  const auto alternative_result = open_alternative_dialog(
      object.data(), nullptr, instance, nullptr);
  expect_equal(static_cast<std::uintptr_t>(alternative_result),
               static_cast<std::uintptr_t>(-1));
  expect_equal(load_pointer(object, 0x04), 0U);
  expect_equal(captured.count, 1U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.instance),
               reinterpret_cast<std::uintptr_t>(instance));
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent), 0U);
  expect_equal(captured.template_name, 0x147U);
  expect_equal(captured.procedure, 0x0046ce1cU);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parameter),
               reinterpret_cast<std::uintptr_t>(object.data()));

  captured = {};
  captured.return_value = 0x24681357;
  const auto dialog_479f5f_result = open_dialog_default_open_dialog_panel(
      object.data(), nullptr, instance, parent);
  expect_equal(load_pointer(object, 0x50),
               reinterpret_cast<std::uintptr_t>(parent));
  expect_equal(captured.template_name, 0x0baU);
  expect_equal(captured.procedure, 0x0047ae9cU);
  expect_equal(static_cast<std::uintptr_t>(dialog_479f5f_result),
               0x24681357U);

  captured = {};
  captured.return_value = -2;
  const auto dialog_46b799_result = open_dialog_default_open_high_mode_dialog(
      object.data(), nullptr, instance, parent);
  expect_equal(load_pointer(object, 0x04),
               reinterpret_cast<std::uintptr_t>(parent));
  expect_equal(captured.template_name, 0x149U);
  expect_equal(captured.procedure, 0x0046cea9U);
  expect_equal(static_cast<std::uintptr_t>(dialog_46b799_result),
               static_cast<std::uintptr_t>(-2));

  captured = {};
  captured.return_value = 0x10203040;
  const auto dialog_46c030_result = open_dialog_default_open_primary_dialog(
      object.data(), nullptr, instance, nullptr);
  expect_equal(load_pointer(object, 0x04), 0U);
  expect_equal(captured.template_name, 0x148U);
  expect_equal(captured.procedure, 0x0046cf36U);
  expect_equal(static_cast<std::uintptr_t>(dialog_46c030_result),
               0x10203040U);

  captured = {};
  captured.return_value = -3;
  const auto open_dynamic_result = open_dynamic_dialog(
      object.data(), nullptr, 0x12340117U, parent);
  expect_equal(static_cast<std::uintptr_t>(open_dynamic_result),
               static_cast<std::uintptr_t>(-3));
  expect_equal(load_pointer(object, 0x04), 0U);
  expect_equal(captured.count, 1U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.instance),
               reinterpret_cast<std::uintptr_t>(dialog_instance_value));
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent),
               reinterpret_cast<std::uintptr_t>(parent));
  expect_equal(captured.template_name, 0x0117U);
  expect_equal(captured.procedure, 0x0046d0f8U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parameter),
               reinterpret_cast<std::uintptr_t>(object.data()));

  captured = {};
  captured.return_value = 0x55667788;
  const auto create_dynamic_result = create_dynamic_dialog(
      object.data(), nullptr, 0xABCD00ECU, nullptr);
  expect_equal(static_cast<std::uintptr_t>(create_dynamic_result),
               0x55667788U);
  expect_equal(load_pointer(object, 0x04), 0U);
  expect_equal(captured.count, 1U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.instance),
               reinterpret_cast<std::uintptr_t>(dialog_instance_value));
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent), 0U);
  expect_equal(captured.template_name, 0x00ECU);
  expect_equal(captured.procedure, 0x0046d0f8U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parameter),
               reinterpret_cast<std::uintptr_t>(object.data()));

  captured = {};
  captured.return_value = -4;
  const auto kankyou_result = open_kankyou_dialog();
  expect_equal(static_cast<std::uintptr_t>(kankyou_result),
               static_cast<std::uintptr_t>(-4));
  expect_equal(captured.count, 1U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.instance),
               reinterpret_cast<std::uintptr_t>(dialog_instance_value));
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent),
               reinterpret_cast<std::uintptr_t>(globals_parent));
  expect_equal(captured.template_name, 0x0048b600U);
  expect_equal(captured.procedure, 0x0041baddU);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parameter), 0U);

  captured = {};
  captured.return_value = 0x89abcdef;
  const auto dialog_46eafc_result = open_dialog_default_open_dialog_11a(
      object.data(), nullptr, parent);
  expect_equal(static_cast<std::uintptr_t>(dialog_46eafc_result),
               0x89abcdefU);
  expect_equal(captured.count, 1U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.instance),
               reinterpret_cast<std::uintptr_t>(dialog_instance_value));
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent),
               reinterpret_cast<std::uintptr_t>(parent));
  expect_equal(captured.template_name, 0x011aU);
  expect_equal(captured.procedure, 0x0046d0f8U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parameter),
               reinterpret_cast<std::uintptr_t>(object.data()));

  captured = {};
  captured.return_value = -5;
  const auto dialog_46eba9_result = open_dialog_default_open_dialog_f2(
      object.data(), nullptr, nullptr);
  expect_equal(static_cast<std::uintptr_t>(dialog_46eba9_result),
               static_cast<std::uintptr_t>(-5));
  expect_equal(captured.count, 1U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.instance),
               reinterpret_cast<std::uintptr_t>(dialog_instance_value));
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent), 0U);
  expect_equal(captured.template_name, 0x00f2U);
  expect_equal(captured.procedure, 0x0046d0f8U);

  captured = {};
  captured.return_value = 0x76543210;
  const auto dialog_46ee76_result = open_dialog_main_slot_1(
      object.data(), nullptr);
  expect_equal(static_cast<std::uintptr_t>(dialog_46ee76_result),
               0x76543210U);
  expect_equal(captured.count, 1U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.instance),
               reinterpret_cast<std::uintptr_t>(dialog_instance_value));
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent),
               reinterpret_cast<std::uintptr_t>(globals_parent));
  expect_equal(captured.template_name, 0x014fU);
  expect_equal(captured.procedure, 0x0046d0f8U);

  object.fill(0);
  captured = {};
  captured.return_value = 0x11223344;
  const auto dialog_45bc05_result = open_dialog_main_slot_2(
      object.data(), nullptr);
  expect_equal(static_cast<std::uintptr_t>(dialog_45bc05_result),
               0x11223344U);
  expect_equal(captured.template_name, 0x0117U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent),
               reinterpret_cast<std::uintptr_t>(globals_parent));

  object.fill(0);
  captured = {};
  captured.return_value = 0x55667788;
  const auto field_24 = reinterpret_cast<void*>(0xdeadbeefU);
  const auto dialog_46d3d2_result = open_dialog_default_create(
      object.data(), nullptr, parent, field_24);
  expect_equal(static_cast<std::uintptr_t>(dialog_46d3d2_result),
               0x55667788U);
  expect_equal(load_pointer(object, 0x24),
               reinterpret_cast<std::uintptr_t>(field_24));
  expect_equal(captured.template_name, 0x0159U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent),
               reinterpret_cast<std::uintptr_t>(parent));

  object.fill(0);
  captured = {};
  captured.return_value = 0x99aabbcc;
  const auto dialog_46efdc_zero_result = open_dialog_default_open(
      object.data(), nullptr, 0U);
  expect_equal(static_cast<std::uintptr_t>(dialog_46efdc_zero_result),
               0x99aabbccU);
  expect_equal(load_u32(object, 0x278), 0U);
  expect_equal(load_u32(object, 0x44), 0U);
  expect_equal(captured.template_name, 0x0151U);

  captured = {};
  captured.return_value = 0xddeeff00;
  const auto dialog_46efdc_nonzero_result = open_dialog_default_open(
      object.data(), nullptr, 1U);
  expect_equal(static_cast<std::uintptr_t>(dialog_46efdc_nonzero_result),
               0xddeeff00U);
  expect_equal(load_u32(object, 0x278), 1U);
  expect_equal(load_u32(object, 0x44), 0x0100000dU);
  expect_equal(captured.template_name, 0x0152U);

  object.fill(0);
  captured = {};
  captured.return_value = 0x13572468;
  const auto dialog_46f982_result = open_dialog_show_fixed_dialog(
      object.data(), nullptr, parent, 0x10203040U, 0x50607080U, 0x0123U,
      0x90a0b0c0U);
  expect_equal(static_cast<std::uintptr_t>(dialog_46f982_result),
               0x13572468U);
  expect_equal(load_u32(object, 0x0c), 0x90a0b0c0U);
  expect_equal(load_u32(object, 0x10), 0x10203040U);
  expect_equal(load_u32(object, 0x14), 0x50607080U);
  expect_equal(captured.template_name, 0x0123U);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent),
               reinterpret_cast<std::uintptr_t>(parent));

  object.fill(0);
  captured = {};
  captured.return_value = 0x24681357;
  const auto dialog_471080_result = open_dialog_main_slot_3(
      object.data(), nullptr);
  expect_equal(static_cast<std::uintptr_t>(dialog_471080_result),
               0x24681357U);
  expect_equal(captured.template_name, 0x014dU);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent),
               reinterpret_cast<std::uintptr_t>(globals_parent));

  object.fill(0);
  captured = {};
  captured.return_value = 0x31415926;
  const auto dialog_47008d_result = open_dialog_main_slot_4(
      object.data(), nullptr, parent, 0x12345643U);
  expect_equal(static_cast<std::uintptr_t>(dialog_47008d_result),
               0x31415926U);
  expect_equal(object[0x2024], 0x43U);
  expect_equal(captured.template_name, 0x011dU);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent),
               reinterpret_cast<std::uintptr_t>(parent));

  object.fill(0);
  captured = {};
  captured.return_value = 0x27182818;
  const auto dialog_4700c4_result = open_dialog_default_open_dialog(
      object.data(), nullptr, parent, 0x67U, 0xaaU, 0xbbU);
  expect_equal(static_cast<std::uintptr_t>(dialog_4700c4_result),
               0x27182818U);
  expect_equal(load_u32(object, 0x24), 0x67U);
  expect_equal(object[0x28], 0xaaU);
  expect_equal(object[0x29], 0xbbU);
  expect_equal(captured.template_name, 0x00a7U);

  object.fill(0);
  captured = {};
  captured.return_value = 0x1234abcd;
  const auto dialog_4701fb_result = open_dialog_system_open_item(
      object.data(), nullptr, 0x10203040U, 0x50607080U, parent);
  expect_equal(static_cast<std::uintptr_t>(dialog_4701fb_result),
               0x1234abcdU);
  expect_equal(load_u32(object, 0x0c), 0x10203040U);
  expect_equal(load_u32(object, 0x10), 0x50607080U);
  expect_equal(load_u32(object, 0x14), 0U);
  expect_equal(load_u32(object, 0x08), 0U);
  expect_equal(load_pointer(object, 0x04), 0x1234abcdU);
  expect_equal(captured.template_name, 0x014eU);
  expect_equal(reinterpret_cast<std::uintptr_t>(captured.parent),
               reinterpret_cast<std::uintptr_t>(parent));

  set_dialog_box_param_a_entry(previous);
  set_create_dialog_param_a_entry(previous_create);
  set_dialog_instance(previous_instance);
  set_dialog_parent(previous_parent);
  return 0;
}
