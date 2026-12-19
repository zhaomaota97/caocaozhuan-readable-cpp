#include <caocao/native/dialog_support.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>

#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kDialogActionRecord = 0x004B0770U;

std::uint8_t __cdecl action_record_byte_11() noexcept {
  return record_byte_11(reinterpret_cast<const std::uint8_t*>(
      kDialogActionRecord));
}

std::uint8_t __cdecl action_record_byte_06() noexcept {
  return record_byte_06(reinterpret_cast<const std::uint8_t*>(
      kDialogActionRecord));
}

void __fastcall unresolved_prepare_window(
    void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept {}

void __fastcall unresolved_draw_window(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept {}

DialogSupportDependencies dependencies = {
    &configure_selected_primary_surface_47d1f1,
    &draw_surface_rectangle_47dbc3,
    &reverse_copy_u16_41edf7,
    &unresolved_prepare_window,
    &unresolved_draw_window,
    &action_record_byte_11,
    &action_record_byte_06,
};

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t inclusive_end(std::int32_t origin,
                           std::int32_t extent) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(origin) +
      static_cast<std::uint32_t>(extent) - 1U);
}

}  // namespace

DialogSupportDependencies& dialog_support_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_support_dependencies() noexcept {
  dependencies = {
      &configure_selected_primary_surface_47d1f1,
      &draw_surface_rectangle_47dbc3,
      &reverse_copy_u16_41edf7,
      &unresolved_prepare_window,
      &unresolved_draw_window,
      &action_record_byte_11,
      &action_record_byte_06,
  };
}

void __cdecl fill_dialog_rectangle_41e6a3(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept {
  const auto& current = dialog_support_dependencies();
  current.configure_surface(0U, color, 0U);
  current.draw_rectangle(x, y, inclusive_end(x, width),
                         inclusive_end(y, height), mode);
}

void __cdecl reverse_dialog_rows_41ee53(
    std::uint16_t width, std::int32_t rows,
    std::uintptr_t source, std::uintptr_t destination) noexcept {
  for (std::uint16_t row = 0;
       static_cast<std::int32_t>(row) < rows; ++row) {
    const std::uintptr_t offset =
        static_cast<std::uintptr_t>(width) * row;
    dialog_support_dependencies().reverse_row(
        reinterpret_cast<const std::uint8_t*>(source + offset),
        reinterpret_cast<std::uint8_t*>(destination + offset), width);
  }
}

void __fastcall draw_dialog_window_4735bb(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style) noexcept {
  const auto& current = dialog_support_dependencies();
  current.prepare_window(object, nullptr, x, y, width, height);
  current.draw_window(object, nullptr, x, y, width, height, style, 0U);
}

std::int32_t __fastcall dialog_record_width_4075a7(
    const void* record, void*) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(record);
  const std::uint32_t identifier = record_word_mask_0fff(bytes);
  std::uint32_t flags = dialog_support_dependencies().action_record_byte_11();
  if (identifier == 0U) {
    const auto mode = dialog_support_dependencies().action_record_byte_06();
    const auto low = flags & 0x0FU;
    if (mode < 2U) return low == 1U ? 1 : low == 2U ? 2 : low == 3U ? 3 : 0;
    return low == 1U ? 5 : low == 2U ? 6 : low == 3U ? 7 : 4;
  }
  if (identifier == 1U) {
    if ((flags & 0x0FU) == 4U) return 0xE0;
    if ((flags & 0x80U) == 0U) return 0xDF;
    return static_cast<std::int32_t>(load_u32(record, 4U) + 7U);
  }
  if (identifier == 0x23U) {
    return (flags & 0x10U) != 0U
        ? 0xD6 : static_cast<std::int32_t>(load_u32(record, 4U) + 7U);
  }
  if (identifier == 8U) {
    return (flags & 0x20U) != 0U
        ? 0xE2 : static_cast<std::int32_t>(load_u32(record, 4U) + 7U);
  }
  if (identifier == 4U) {
    return (flags & 0x40U) != 0U
        ? 0xE3 : static_cast<std::int32_t>(load_u32(record, 4U) + 7U);
  }
  return static_cast<std::int32_t>(load_u32(record, 4U) + 7U);
}

}  // namespace caocao::native
