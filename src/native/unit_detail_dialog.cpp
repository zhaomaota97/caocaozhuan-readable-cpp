#include <caocao/native/unit_detail_dialog.hpp>

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kClassIndexOffset = 0x0cU;
constexpr std::size_t kCountOffset = 0x0dU;
constexpr std::size_t kSelectionXOffset = 0x0eU;
constexpr std::size_t kSelectionYOffset = 0x0fU;
constexpr std::size_t kModeOffset = 0x10U;
constexpr std::size_t kEntrySize = 0x19U;
constexpr std::size_t kEntryCount = 0x100U;
constexpr std::uintptr_t kNativeEntryTable = 0x004A1140U;

std::array<std::uint8_t, kEntrySize * kEntryCount> entries{};

std::uint8_t __fastcall read_band(const void* object) noexcept {
  return nested_state_band(object);
}

std::intptr_t __fastcall open_dialog(
    void* receiver, void* unused_edx, std::uint32_t resource,
    void* parent) noexcept {
  return open_dynamic_dialog(receiver, unused_edx, resource, parent);
}

constexpr UnitDetailDialogDependencies kDefaultDependencies = {
    &read_band,
    &open_dialog,
};

UnitDetailDialogDependencies dependencies = kDefaultDependencies;

void store_u8(void* object, std::size_t offset, std::uint8_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

UnitDetailDialogDependencies& unit_detail_dialog_dependencies() noexcept {
  return dependencies;
}

void reset_unit_detail_dialog_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t* unit_detail_entry_table() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(kNativeEntryTable);
  }
  return entries.data();
}

void __fastcall initialize_unit_detail_dialog(
    void* receiver, void* unused_edx, std::uint32_t class_index,
    std::uint32_t selection_x, std::uint32_t selection_y) noexcept {
  auto& hooks = dependencies;
  const auto* const entry_table = unit_detail_entry_table();
  store_u8(receiver, kClassIndexOffset,
           static_cast<std::uint8_t>(class_index));
  const auto* const entry = entry_table + class_index * kEntrySize;
  if ((hooks.read_band(entry) & 0xffU) < 2U) {
    store_u8(receiver, kSelectionXOffset,
             static_cast<std::uint8_t>(selection_x));
    store_u8(receiver, kSelectionYOffset,
             static_cast<std::uint8_t>(selection_y));
  } else {
    store_u8(receiver, kSelectionXOffset, 0xffU);
    store_u8(receiver, kSelectionYOffset, 0xffU);
  }
  store_u8(receiver, kCountOffset, 200U);
  store_u32(receiver, kModeOffset, 1U);
  (void)hooks.open_dialog(
      receiver, unused_edx, 0x149U,
      reinterpret_cast<void*>(game_window_handle()));
}

}  // namespace caocao::native
