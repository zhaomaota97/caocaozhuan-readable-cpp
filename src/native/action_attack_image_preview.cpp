#include <caocao/native/action_attack_image_preview.hpp>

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
constexpr const char kUnitAttackPath[] = "UNIT_ATK.E5";

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint8_t __fastcall default_icon(
    const void* record, void* unused_edx, std::uint32_t selector) noexcept {
  return record_action_icon_43fc48(
      static_cast<const std::uint32_t*>(record), unused_edx, selector);
}

std::uint8_t __fastcall default_state(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_43e320(record);
}

std::uint32_t __fastcall default_lookup(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      container, offset, first_index, count);
}

void* __fastcall default_construct(
    void* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  return clear_first_u32_and_return_4032b0(resource);
}

bool __fastcall default_open(
    void* resource, void* unused_edx, const char* path) noexcept {
  (void)unused_edx;
  return read_lzss_resource_41fb35(resource, path);
}

std::uint32_t __fastcall default_decode(
    void* resource, void* unused_edx, std::int32_t index,
    void* output) noexcept {
  (void)unused_edx;
  return decompress_lzss_resource_41fc89(
      resource, index, static_cast<std::uint8_t*>(output));
}

void __cdecl default_copy(
    void* destination, const void* source, std::uint32_t size) noexcept {
  copy_bytes_47fcfd(source, destination, size);
}

std::uint32_t __fastcall default_close(
    void* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  return close_owned_handle_4192c5(static_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_destroy(
    void* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  return destroy_action_record_4032d0(static_cast<std::uint32_t*>(resource));
}

const ActionAttackImagePreviewDependencies kDefaultDependencies = {
    &default_icon,
    &default_state,
    &default_lookup,
    &default_construct,
    &default_open,
    &default_decode,
    &default_close,
    reverse_dialog_rows_41ee53,
    &default_copy,
    &default_destroy,
    kUnitAttackPath,
};

ActionAttackImagePreviewDependencies dependencies = kDefaultDependencies;

std::uintptr_t lookup(
    ActionAttackImagePreviewDependencies& hooks,
    std::uint32_t offset) noexcept {
  return static_cast<std::uintptr_t>(hooks.lookup_container_47fa40(
      reinterpret_cast<void*>(kImageContainer), offset, 0U, 4U));
}

}  // namespace

ActionAttackImagePreviewDependencies&
action_attack_image_preview_dependencies() noexcept {
  return dependencies;
}

void reset_action_attack_image_preview_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall preview_action_attack_image_403b8f(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = action_attack_image_preview_dependencies();
  const auto* const record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(load_u32(receiver, 0x0C)));
  const auto selector = static_cast<std::uint32_t>(
      static_cast<const std::uint8_t*>(receiver)[0]);
  const auto icon = hooks.action_icon_43fc48(record, nullptr, selector);
  const auto mode = hooks.state_43e320(record, nullptr);
  const auto source = lookup(hooks, 0U);

  std::array<std::uint32_t, 65> resource{};
  (void)hooks.construct_resource_4032b0(resource.data(), nullptr);
  (void)hooks.open_resource_41fb35(
      resource.data(), nullptr, hooks.unit_attack_path);
  const auto decoded = lookup(hooks, 0x6900U);
  (void)hooks.decode_resource_41fc89(
      resource.data(), nullptr, icon, reinterpret_cast<void*>(decoded));
  (void)hooks.close_resource_4192c5(resource.data(), nullptr);

  switch (mode) {
    case 0:
      hooks.copy_47fcfd(
          reinterpret_cast<void*>(lookup(hooks, 0xA900U)),
          reinterpret_cast<const void*>(source), 0x4000U);
      break;
    case 1:
      hooks.reverse_rows_41ee53(
          0x40U, 0x100, lookup(hooks, 0xE900U), source);
      break;
    case 2:
      hooks.copy_47fcfd(
          reinterpret_cast<void*>(lookup(hooks, 0x6900U)),
          reinterpret_cast<const void*>(source), 0x4000U);
      break;
    case 3:
      hooks.copy_47fcfd(
          reinterpret_cast<void*>(lookup(hooks, 0xE900U)),
          reinterpret_cast<const void*>(source), 0x4000U);
      break;
    default:
      break;
  }

  (void)hooks.destroy_resource_4032d0(resource.data(), nullptr);
}

}  // namespace caocao::native
