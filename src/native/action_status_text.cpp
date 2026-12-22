#include <caocao/native/action_status_text.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_scanning.hpp>

#include <Windows.h>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr char kNormal[] = "\xD5\xFD\xB3\xA3";
constexpr char kConfused[] = "\xBB\xEC\xC2\xD2";
constexpr char kParalyzed[] = "\xC2\xE9\xB1\xD4";
constexpr char kPoisoned[] = "\xD6\xD0\xB6\xBE";
constexpr char kSealed[] = "\xBD\xFB\xD6\xE4";
constexpr char kIncrease[] = "\xD4\xF6\xBC\xD3";
constexpr char kDecrease[] = "\xBC\xF5\xC9\xD9";
constexpr char kActionComplete[] = "\xD0\xD0\xB6\xAF\xCD\xEA\xB1\xCF";
constexpr char kAttack[] = "\xB9\xA5\xBB\xF7\xC1\xA6";
constexpr char kSpirit[] = "\xBE\xAB\xC9\xF1\xC1\xA6";
constexpr char kDefense[] = "\xB7\xC0\xD3\xF9\xC1\xA6";
constexpr char kBurst[] = "\xB1\xAC\xB7\xA2\xC1\xA6";
constexpr char kMorale[] = "\xCA\xBF\xC6\xF8";
constexpr char kSpace[] = " ";

int __stdcall default_set_window_text(
    void* window, const char* text) noexcept {
  return ::SetWindowTextA(static_cast<HWND>(window), text);
}

constexpr ActionStatusTextDependencies kDefaultDependencies = {
    &default_set_window_text,
};

ActionStatusTextDependencies dependencies = kDefaultDependencies;

void append(char* output, const char* text) noexcept {
  (void)append_zero_string_append(output, text);
}

void append_stat(char* output, const char* label,
                 std::uint8_t value) noexcept {
  if (value < 4U) {
    if (value < 3U) {
      append(output, label);
      append(output, kDecrease);
      append(output, kSpace);
    }
  } else {
    append(output, label);
    append(output, kIncrease);
    append(output, kSpace);
  }
}

}  // namespace

ActionStatusTextDependencies& action_status_text_dependencies() noexcept {
  return dependencies;
}

void reset_action_status_text_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl set_action_status_text(
    void* window, std::uint8_t unit_index) noexcept {
  auto& hooks = action_status_text_dependencies();
  if (unit_index == 0xffU) {
    (void)hooks.set_window_text(window, kNormal);
    return;
  }

  auto* const record = differential_unit_record(unit_index);
  std::array<char, 0x100> output{};
  char* const text = output.data();

  if (test_record_bits_1e(record, 8U) != 0U) {
    append(text, kConfused);
    append(text, kSpace);
  }
  if (test_record_bits_1e(record, 2U) != 0U) {
    append(text, kParalyzed);
    append(text, kSpace);
  }
  if (test_record_bits_1e(record, 0x10U) != 0U) {
    append(text, kPoisoned);
    append(text, kSpace);
  }
  if (test_record_bits_1e(record, 4U) != 0U) {
    append(text, kSealed);
    append(text, kSpace);
  }

  append_stat(text, kAttack, field_u8_default_field_18(record));
  append_stat(text, kSpirit, field_u8_default_byte_1a(record));
  append_stat(text, kDefense, field_u8_default_field_19(record));
  append_stat(text, kBurst, field_u8_default_byte_1b(record));
  append_stat(text, kMorale, field_u8_default_byte_1c(record));

  if (output[0] == '\0') append(text, kNormal);
  if (byte_mask_is_set(record, 2U) != 0U) {
    append(text, kSpace);
    append(text, kActionComplete);
  }
  (void)hooks.set_window_text(window, text);
}

}  // namespace caocao::native
