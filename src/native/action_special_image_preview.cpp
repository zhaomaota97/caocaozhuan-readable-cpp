#include <caocao/native/action_special_image_preview.hpp>

#include <caocao/native/dialog_support.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr const char kUnitSpecialPath[] = "UNIT_SPC.E5";

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint8_t __fastcall default_icon(
    const void* record, void* unused_edx, std::uint32_t selector) noexcept {
  return record_action_icon(
      static_cast<const std::uint32_t*>(record), unused_edx, selector);
}

std::uint8_t __fastcall default_state(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_state(record);
}

std::uint32_t __fastcall default_lookup(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(
      container, offset, first_index, count);
}

void* __fastcall default_construct(
    void* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  return clear_first_u32_and_return(resource);
}

bool __fastcall default_open(
    void* resource, void* unused_edx, const char* path) noexcept {
  (void)unused_edx;
  return read_lzss_resource(resource, path);
}

std::uint32_t __fastcall default_decode(
    void* resource, void* unused_edx, std::int32_t index,
    void* output) noexcept {
  (void)unused_edx;
  return decompress_lzss_resource(
      resource, index, static_cast<std::uint8_t*>(output));
}

void __cdecl default_copy(
    void* destination, const void* source, std::uint32_t size) noexcept {
  copy_bytes(source, destination, size);
}

std::uint32_t __fastcall default_close(
    void* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  return close_owned_handle(static_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_destroy(
    void* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  return destroy_action_record(static_cast<std::uint32_t*>(resource));
}

const ActionSpecialImagePreviewDependencies kDefaultDependencies = {
    &default_icon,
    &default_state,
    &default_lookup,
    &default_construct,
    &default_open,
    &default_decode,
    &default_close,
    reverse_dialog_rows,
    &default_copy,
    &default_destroy,
    kUnitSpecialPath,
};

ActionSpecialImagePreviewDependencies dependencies = kDefaultDependencies;

std::uintptr_t lookup(
    ActionSpecialImagePreviewDependencies& hooks,
    std::uint32_t offset) noexcept {
  return static_cast<std::uintptr_t>(hooks.lookup_container_render_map_region(
      reinterpret_cast<void*>(kImageContainer), offset, 0U, 4U));
}

void set_offsets(void* receiver, std::uint32_t x,
                 std::uint32_t y) noexcept {
  store_u32(receiver, 0x60C, x);
  store_u32(receiver, 0x610, y);
}

}  // namespace

ActionSpecialImagePreviewDependencies&
action_special_image_preview_dependencies() noexcept {
  return dependencies;
}

void reset_action_special_image_preview_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall preview_action_special_image(
    void* receiver, void* unused_edx, std::uint32_t selected_index) noexcept {
  (void)unused_edx;
  auto& hooks = action_special_image_preview_dependencies();
  const auto selector = static_cast<std::uint32_t>(load_u8(receiver, 1));
  const auto* const record = reinterpret_cast<const void*>(
      kUnitRecords + selector * kUnitRecordStride);
  const auto icon = hooks.action_icon_action_attack_image_preview_dependencies(record, nullptr, selector);
  const auto mode = hooks.state_evaluate_unit_relative_direction(record, nullptr);
  const auto source = lookup(hooks, 0x4000U);

  std::array<std::uint32_t, 65> resource{};
  (void)hooks.construct_resource(resource.data(), nullptr);
  (void)hooks.open_resource(
      resource.data(), nullptr, hooks.unit_special_path);
  (void)hooks.decode_resource_initialize_status_record_slot(
      resource.data(), nullptr, icon,
      reinterpret_cast<void*>(lookup(hooks, 0x6900U)));
  (void)hooks.close_resource(resource.data(), nullptr);

  const auto selected = selected_index & 0xFFU;
  if (load_u32(receiver, 0x84U + selected * 4U) == 0U &&
      load_u32(receiver, 0x254U + selected * 4U) == 0U) {
    switch (mode) {
      case 0:
        hooks.copy_preview_action_special_image(
            reinterpret_cast<void*>(lookup(hooks, 0x7200U)),
            reinterpret_cast<const void*>(source), 0x900U);
        set_offsets(receiver, 0U, 8U);
        break;
      case 1:
        hooks.reverse_rows_render_unit_image(
            0x30U, 0x30, lookup(hooks, 0x7B00U), source);
        set_offsets(receiver, 0xFFFFFFF8U, 0U);
        break;
      case 2:
        hooks.copy_preview_action_special_image(
            reinterpret_cast<void*>(lookup(hooks, 0x6900U)),
            reinterpret_cast<const void*>(source), 0x900U);
        set_offsets(receiver, 0U, 0xFFFFFFF8U);
        break;
      case 3:
        hooks.copy_preview_action_special_image(
            reinterpret_cast<void*>(lookup(hooks, 0x7B00U)),
            reinterpret_cast<const void*>(source), 0x900U);
        set_offsets(receiver, 8U, 0U);
        break;
      default:
        break;
    }
  } else {
    const auto displacement =
        (load_u32(receiver, 0x604U) != 0U ? 8U : 4U);
    hooks.copy_preview_action_special_image(
        reinterpret_cast<void*>(lookup(hooks, 0x8400U)),
        reinterpret_cast<const void*>(source), 0x900U);
    switch (mode) {
      case 0:
        set_offsets(receiver, 0U, displacement);
        break;
      case 1:
        set_offsets(receiver, 0U - displacement, 0U);
        break;
      case 2:
        set_offsets(receiver, 0U, 0U - displacement);
        break;
      case 3:
        set_offsets(receiver, displacement, 0U);
        break;
      default:
        break;
    }
  }

  (void)hooks.destroy_resource(resource.data(), nullptr);
}

}  // namespace caocao::native
