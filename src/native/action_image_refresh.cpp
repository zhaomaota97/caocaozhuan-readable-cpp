#include <caocao/native/action_image_refresh.hpp>

#include <caocao/native/dialog_support.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitImages = 0x004AAB80U;
constexpr std::uintptr_t kScratchImages = 0x004AF490U;
constexpr std::uintptr_t kMovementImages = 0x004AE4C8U;
constexpr std::uintptr_t kMovementPath = 0x0048BBE0U;

std::uint32_t __fastcall default_state(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept {
  (void)unused_edx;
  return byte_mask_is_set(object, mask);
}

std::uint32_t __fastcall default_container_at(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(
      object, offset, first_index, count);
}

std::uint32_t __fastcall default_probe(void* object) noexcept {
  return container_initial_probe(object);
}

void __fastcall default_clear_bits(
    void* object, void* unused_edx, std::uint32_t bits) noexcept {
  (void)unused_edx;
  clear_record_bits_0d(static_cast<std::uint8_t*>(object), bits);
}

void __fastcall default_set_bits(
    void* object, void* unused_edx, std::uint32_t bits) noexcept {
  (void)unused_edx;
  set_byte_bits(object, bits);
}

void __cdecl default_copy(
    const void* source, void* destination, std::uint32_t size) noexcept {
  copy_bytes(source, destination, size);
}

std::uint8_t __fastcall default_record_icon(
    const void* object, void* unused_edx, std::uint32_t unit_class) noexcept {
  (void)unused_edx;
  return record_action_icon(
      static_cast<const std::uint32_t*>(object), nullptr, unit_class);
}

void __fastcall default_reset_resource(
    void* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  (void)clear_first_u32_and_return(resource);
}

bool __fastcall default_open_resource(
    void* resource, void* unused_edx, const char* path) noexcept {
  (void)unused_edx;
  return read_lzss_resource(resource, path);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void* unused_edx, std::int32_t index,
    void* output) noexcept {
  (void)unused_edx;
  return decompress_lzss_resource(
      resource, index, static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_close_resource(
    void* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  return close_owned_handle(
      static_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_destroy_resource(
    void* resource, void* unused_edx) noexcept {
  (void)unused_edx;
  return destroy_action_record(
      static_cast<std::uint32_t*>(resource));
}

const ActionImageRefreshDependencies kDefaultDependencies = {
    &default_state,
    &default_container_at,
    &default_probe,
    &reverse_dialog_rows,
    &default_copy,
    &default_clear_bits,
    &default_set_bits,
    &default_record_icon,
    &default_reset_resource,
    &default_open_resource,
    &default_decode_resource,
    &default_close_resource,
    &default_destroy_resource,
    reinterpret_cast<const char*>(kMovementPath),
};

ActionImageRefreshDependencies dependencies = kDefaultDependencies;

std::uint32_t container_offset(
    const void* object, std::uint32_t base) noexcept {
  const auto unit_class = static_cast<std::uint32_t>(
      static_cast<const std::uint8_t*>(object)[4]);
  return unit_class * 0x6300U + base;
}

std::uintptr_t image_source(
    const void* object, std::uint32_t base) noexcept {
  return static_cast<std::uintptr_t>(
      action_image_refresh_dependencies().container_at(
          reinterpret_cast<void*>(kUnitImages), container_offset(object, base),
          0U, 4U));
}

std::uintptr_t image_destination() noexcept {
  return static_cast<std::uintptr_t>(
      action_image_refresh_dependencies().probe(
          reinterpret_cast<void*>(kScratchImages)));
}

}  // namespace

ActionImageRefreshDependencies& action_image_refresh_dependencies() noexcept {
  return dependencies;
}

void reset_action_image_refresh_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall refresh_action_image(
    void* object, void* unused_edx, std::uint32_t requested_state) noexcept {
  (void)unused_edx;
  auto& hooks = action_image_refresh_dependencies();
  const auto reported_state = hooks.state(object, nullptr, 8U);
  if (requested_state == reported_state) return;

  auto source = image_source(object, 0x2400U);
  auto destination = image_destination();
  hooks.reverse_rows(0x30U, 0x60, source, destination);
  destination = image_destination();
  hooks.copy(
      reinterpret_cast<const void*>(destination),
      reinterpret_cast<void*>(source), 0x1200U);

  source = image_source(object, 0x4800U);
  destination = image_destination();
  hooks.reverse_rows(0x30U, 0x30, source, destination);
  destination = image_destination();
  hooks.copy(
      reinterpret_cast<const void*>(destination),
      reinterpret_cast<void*>(source), 0x900U);

  if (requested_state == 0U) {
    hooks.clear_bits(object, nullptr, 8U);
  } else {
    hooks.set_bits(object, nullptr, 8U);
  }
}

void __fastcall prepare_action_movement_image(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = action_image_refresh_dependencies();
  const auto unit_class = static_cast<std::uint32_t>(
      static_cast<const std::uint8_t*>(object)[4]);
  std::array<std::uint32_t, 65> resource{};
  hooks.reset_resource(resource.data(), nullptr);
  const auto icon = hooks.record_icon(object, nullptr, unit_class);
  (void)hooks.open_resource(resource.data(), nullptr, hooks.movement_resource);
  auto destination = hooks.container_at(
      reinterpret_cast<void*>(kMovementImages), 0U, 0U, 4U);
  (void)hooks.decode_resource(
      resource.data(), nullptr, static_cast<std::int32_t>(icon),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(destination)));
  (void)hooks.close_resource(resource.data(), nullptr);

  const auto unit_images = hooks.container_at(
      reinterpret_cast<void*>(kUnitImages),
      static_cast<std::uint32_t>(unit_class) * 0x6300U, 0U, 4U);
  const auto decoded_images = hooks.probe(
      reinterpret_cast<void*>(kMovementImages));
  // Native 0x0047FCFD takes source first and destination second. Its wrapper
  // forwards the pair to the native memmove helper in that exact order.
  hooks.copy(
      reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
          decoded_images)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(unit_images)),
      0x6300U);

  const auto reported_state = hooks.state(object, nullptr, 8U);
  hooks.clear_bits(object, nullptr, 8U);
  refresh_action_image(object, nullptr, reported_state);
  (void)hooks.destroy_resource(resource.data(), nullptr);
}

}  // namespace caocao::native
