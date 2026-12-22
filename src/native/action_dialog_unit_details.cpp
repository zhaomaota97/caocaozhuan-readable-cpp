#include <caocao/native/action_dialog_unit_details.hpp>

#include <caocao/native/action_unit_label.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_client_rectangle.hpp>
#include <caocao/native/window_dialog_resize.hpp>
#include <caocao/native/window_transition.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kConditionTable = 0x004A1140U;
constexpr std::uint32_t kConditionStride = 0x19U;
constexpr std::size_t kDialogOffset = 0x04U;
constexpr std::size_t kControllerOffset = 0x20U;
constexpr std::size_t kFirstProgressOffset = 0x30U;
constexpr std::size_t kFirstImageOffset = 0x90U;
constexpr std::size_t kImageStride = 0x14U;

constexpr std::array<std::int32_t, 2> kMainTextControl = {0x58A, 0x58C};
constexpr std::array<std::int32_t, 2> kFormatControl = {0x570, 0x573};
constexpr std::array<std::int32_t, 2> kImageTextControl = {0x58B, 0x58D};
constexpr std::array<std::int32_t, 2> kLabelControl = {0x588, 0x589};
constexpr std::array<std::int32_t, 2> kRectangleControl = {0x58E, 0x58F};
constexpr std::array<std::int32_t, 2> kCommonFormatControl = {0x56F, 0x572};
constexpr std::array<std::int32_t, 2> kDetailControl = {0x579, 0x578};
constexpr std::array<std::uintptr_t, 2> kCommonFormat = {
    0x00486CD0U, 0x00486CE0U};

constexpr std::uintptr_t kTextCurrent = 0x00486AC4U;
constexpr std::uintptr_t kTextEmptyCurrent = 0x004B6914U;
constexpr std::uintptr_t kTextEmptyFormat = 0x004B6918U;
constexpr std::uintptr_t kTextEmptyImage = 0x004B691CU;
constexpr std::uintptr_t kTextEmptyLabel = 0x004B6920U;
constexpr std::uintptr_t kTextNoCondition = 0x004B6924U;
constexpr std::uintptr_t kFormatProgress = 0x0048E740U;
constexpr std::uintptr_t kTextProgress = 0x00486AD0U;
constexpr std::uintptr_t kNoConditionArgument = 0x00486CFCU;

std::uint8_t __fastcall default_lookup(
    void* controller, void*, std::uint32_t action) noexcept {
  return record_triple_2e(static_cast<const std::uint8_t*>(controller), action);
}

std::uint8_t __fastcall default_first(
    const void* controller, void*, std::uint32_t action) noexcept {
  return record_triple_2f(static_cast<const std::uint8_t*>(controller), action);
}

std::uint8_t __fastcall default_second(
    const void* controller, void*, std::uint32_t action) noexcept {
  return record_triple_30(static_cast<const std::uint8_t*>(controller), action);
}

void* __stdcall default_get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), control);
}

std::int32_t __stdcall default_set_window_text(
    void* window, const char* text) noexcept {
  return ::SetWindowTextA(static_cast<HWND>(window), text);
}

void __cdecl default_format_window_text(
    void* window, const char* format, std::uintptr_t argument) noexcept {
  format_window_text_461ddc(window, format, argument);
}

void __fastcall default_initialize_three(
    void* object, void*, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  (void)initialize_three_461448(object, first, second, third);
}

std::int32_t __cdecl default_get_rectangle(
    void* window, void* rectangle) noexcept {
  return get_client_rectangle_in_parent_461b6a(
      window, static_cast<NativeClientRectangle*>(rectangle));
}

std::int32_t __stdcall default_invalidate_rectangle(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  return ::InvalidateRect(static_cast<HWND>(window),
                          static_cast<const RECT*>(rectangle), erase);
}

std::int32_t __stdcall default_update_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
}

void __cdecl default_format_unit_label(
    char* output, std::int32_t unit) noexcept {
  format_action_unit_label_462174(output, unit);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void __fastcall default_set_window_image(
    void* object, void*, std::uint32_t image) noexcept {
  set_window_image_4633cf(object, nullptr, image);
}

std::uint8_t __fastcall default_condition_image(
    const void* condition, void*) noexcept {
  return field_u8_472c70(condition);
}

std::uintptr_t __fastcall default_identity(
    const void* pointer, void*) noexcept {
  return pointer_self_45f710(pointer);
}

void __cdecl default_format_detail(
    char* output, std::uint32_t unit, std::uint8_t field) noexcept {
  using Entry = void(__cdecl*)(char*, std::uint32_t, std::uint8_t);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00462005U))(
      output, unit, field);
}

constexpr ActionDialogUnitDetailsDependencies kDefaultDependencies = {
    &default_lookup,
    &default_first,
    &default_second,
    &default_get_dialog_item,
    &default_set_window_text,
    &default_format_window_text,
    &default_initialize_three,
    &default_get_rectangle,
    &default_invalidate_rectangle,
    &default_update_window,
    &default_format_unit_label,
    &default_show_window,
    &default_set_window_image,
    &default_condition_image,
    &default_identity,
    &default_format_detail,
};

ActionDialogUnitDetailsDependencies dependencies = kDefaultDependencies;

void* load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return reinterpret_cast<void*>(value);
}

std::uint8_t* byte_pointer(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

void* condition_record(std::uint8_t lookup) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      kConditionTable + static_cast<std::uint32_t>(lookup) *
                            kConditionStride));
}

const char* text(std::uintptr_t address) noexcept {
  return reinterpret_cast<const char*>(address);
}

}  // namespace

ActionDialogUnitDetailsDependencies&
action_dialog_unit_details_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_unit_details_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall update_action_dialog_unit_details_46942a(
    void* receiver, void*, std::uint32_t action) noexcept {
  auto& hooks = dependencies;
  const auto action_byte = static_cast<std::uint8_t>(action);
  const auto action_value = static_cast<std::uint32_t>(action_byte);
  void* const controller = load_pointer(receiver, kControllerOffset);
  const auto lookup = hooks.lookup_4065f0(
      controller, nullptr, action_value);
  void* const dialog = load_pointer(receiver, kDialogOffset);
  std::uint8_t first = 1;
  std::uint8_t second = 0;

  if (action_value < 2U) {
    if (lookup != 0xFFU) {
      first = hooks.first_4095e0(controller, nullptr, action_value);
      second = hooks.second_409680(controller, nullptr, action_value);
      hooks.set_window_text(
          hooks.get_dialog_item(dialog, kMainTextControl[action_value]),
          text(kTextCurrent));
      hooks.format_window_text_461ddc(
          hooks.get_dialog_item(dialog, kFormatControl[action_value]),
          text(kFormatProgress), first);
      hooks.set_window_text(
          hooks.get_dialog_item(dialog, kImageTextControl[action_value]),
          text(kTextProgress));
      hooks.initialize_three_461448(
          byte_pointer(receiver, kFirstProgressOffset + action_value * 0x20U),
          nullptr, second, 100U, 0U);
      NativeClientRectangle rectangle{};
      (void)hooks.get_rectangle_461b6a(
          hooks.get_dialog_item(dialog, kRectangleControl[action_value]),
          &rectangle);
      (void)hooks.invalidate_rectangle(dialog, &rectangle, 0);
      (void)hooks.update_window(dialog);

      char label[32]{};
      hooks.format_unit_label_462174(label, lookup);
      hooks.set_window_text(
          hooks.get_dialog_item(dialog, kLabelControl[action_value]), label);
      (void)hooks.show_window(
          hooks.get_dialog_item(dialog, kRectangleControl[action_value]), 5);
    } else {
      hooks.set_window_text(
          hooks.get_dialog_item(dialog, kMainTextControl[action_value]),
          text(kTextEmptyCurrent));
      hooks.set_window_text(
          hooks.get_dialog_item(dialog, kFormatControl[action_value]),
          text(kTextEmptyFormat));
      hooks.set_window_text(
          hooks.get_dialog_item(dialog, kImageTextControl[action_value]),
          text(kTextEmptyImage));
      hooks.set_window_text(
          hooks.get_dialog_item(dialog, kLabelControl[action_value]),
          text(kTextEmptyLabel));
      (void)hooks.show_window(
          hooks.get_dialog_item(dialog, kRectangleControl[action_value]), 0);
    }
  }

  void* const image_object = byte_pointer(
      receiver, kFirstImageOffset + action_value * kImageStride);
  if (lookup == 0xFFU) {
    hooks.set_window_image_4633cf(image_object, nullptr, 0x68U);
    hooks.format_window_text_461ddc(
        hooks.get_dialog_item(dialog, kCommonFormatControl[action_value]),
        text(kCommonFormat[action_value]), kNoConditionArgument);
    hooks.set_window_text(
        hooks.get_dialog_item(dialog, kDetailControl[action_value]),
        text(kTextNoCondition));
    return;
  }

  void* const condition = condition_record(lookup);
  const auto image = hooks.condition_image_472c70(condition, nullptr);
  hooks.set_window_image_4633cf(image_object, nullptr, image);
  hooks.format_window_text_461ddc(
      hooks.get_dialog_item(dialog, kCommonFormatControl[action_value]),
      text(kCommonFormat[action_value]),
      hooks.identity_45f710(condition, nullptr));
  char detail[32]{};
  hooks.format_detail_462005(detail, lookup, first);
  hooks.set_window_text(
      hooks.get_dialog_item(dialog, kDetailControl[action_value]), detail);
}

}  // namespace caocao::native
