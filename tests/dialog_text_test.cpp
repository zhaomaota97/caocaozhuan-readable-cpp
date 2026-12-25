#include "support/dialog_text_fixture.hpp"

#include <string>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/tile_text_helpers.hpp>

namespace {

int menu_calls = 0;

void* __stdcall production_get_menu(void*) noexcept {
  ++menu_calls;
  return reinterpret_cast<void*>(1);
}

void* __stdcall production_load_menu(void*, const char*) noexcept {
  return reinterpret_cast<void*>(2);
}

std::int32_t __stdcall production_set_menu(void*, void*) noexcept {
  return 1;
}

std::int32_t __stdcall production_destroy_menu(void*) noexcept {
  return 1;
}

std::uint32_t __stdcall production_check_menu_item(
    void*, std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __stdcall production_get_menu_state(
    void*, std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

std::int32_t __stdcall production_get_menu_item_count(void*) noexcept {
  return 3;
}

std::int32_t __stdcall production_enable_menu_item(
    void*, std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

void* __stdcall production_get_sub_menu(void*, std::int32_t) noexcept {
  return reinterpret_cast<void*>(3);
}

std::int32_t __stdcall production_draw_menu_bar(void*) noexcept {
  return 1;
}

std::int32_t __stdcall production_update_window(void*) noexcept {
  return 1;
}

std::intptr_t __stdcall production_send_message(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept {
  return 0;
}

bool production_defaults_are_wired() {
  using namespace caocao::native;

  set_menu_state_dependencies({
      &production_get_menu,
      &production_load_menu,
      &production_set_menu,
      &production_destroy_menu,
      &production_check_menu_item,
      &production_get_menu_state,
      &production_get_menu_item_count,
      &production_enable_menu_item,
      &production_get_sub_menu,
      &production_draw_menu_bar,
      &production_update_window,
      &production_send_message,
  });
  reset_dialog_text_dependencies();
  reset_formatted_text_dependencies();
  reset_tile_text_helper_dependencies();
  menu_calls = 0;
  write_global_word(0);
  write_global_byte_set_startup_mode_slot_1(2);
  (void)set_dialog_action_word(0x1234U);
  if (menu_calls == 0) return false;

  initialize_fixed_text_layout_main_slot_2();
  formatted_text_output_mode() = 1U;
  formatted_text_buffer().fill(0xCCU);
  const std::uint8_t text[]{0xA1U, 0xA2U, 0U};
  (void)render_dialog_text(3U, 4, text, 0);
  const auto& output = formatted_text_buffer();
  return output[0] == 0xA1U && output[1] == 0xA2U && output[2] == 0U;
}

}  // namespace

int main() {
  const auto vectors = dialog_text_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_text.tsv");
  if (vectors.size() != 13U) return 10;
  for (const auto& vector : vectors) {
    const auto output = dialog_text_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" result=") == std::string::npos ||
        output.find(" word=") == std::string::npos ||
        output.find(" interactions=") == std::string::npos ||
        output.find(" modeActions=") == std::string::npos ||
        output.find(" ticks=") == std::string::npos ||
        output.find(" pumps=") == std::string::npos ||
        output.find(" draws=") == std::string::npos) {
      return 11;
    }
  }
  if (!production_defaults_are_wired()) return 12;
  return 0;
}
