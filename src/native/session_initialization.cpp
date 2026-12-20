#include <caocao/native/session_initialization.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <caocao/native/dialog_session.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004a1b68U;
constexpr std::uintptr_t kActionRecordStride = 0x48U;
constexpr std::uintptr_t kColorPaletteBase = 0x00497770U;
constexpr std::uintptr_t kColorMappingBase = 0x004b1b28U;
constexpr std::uintptr_t kResourceContainerBase = 0x004ae4c8U;
constexpr std::uintptr_t kUnitMovementResource = 0x0048bbe0U;
constexpr std::uintptr_t kUnitWordsBase = 0x004b6cf0U;
constexpr std::uintptr_t kBuildOrderMode = 0x0048e3b4U;
constexpr std::uintptr_t kActiveOrderMode = 0x0048e3a8U;

const void* __cdecl default_select_action_record(
    std::uint32_t index) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kActionRecordBase + static_cast<std::uintptr_t>(index) *
                             kActionRecordStride));
}

int __stdcall default_close_handle(void* handle) noexcept {
  return CloseHandle(static_cast<HANDLE>(handle));
}

const SessionInitializationDependencies kDefaultDependencies = {
    &default_select_action_record,
    &default_close_handle,
    reinterpret_cast<const std::uint8_t*>(kColorPaletteBase),
    reinterpret_cast<const std::uint8_t*>(kColorMappingBase),
    &byte_saturating_subtract_47fad0,
};

void* __fastcall default_reset_resource(void* resource) noexcept {
  return clear_first_u32_and_return_4032b0(resource);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource_41fb35(resource, path);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  return decompress_lzss_resource_41fc89(
      resource, index, static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_container_extent(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      object, offset, first_index, count);
}

void __cdecl default_copy_bytes(
    const void* source, void* destination, std::uint32_t size) noexcept {
  copy_bytes_47fcfd(source, destination, size);
}

void __cdecl default_pump_messages() noexcept {
  pump_window_message_47eac4();
}

std::uint32_t __fastcall default_close_resource(
    std::uint32_t* resource) noexcept {
  return close_owned_handle_4192c5(resource);
}

void __fastcall default_clear_unit_list(void* object) noexcept {
  clear_list_state_45d7f4(object);
}

void __fastcall default_order_units(
    void* object, void*, std::uint32_t mode) noexcept {
  order_session_45de9c(object, nullptr, mode);
}

void __fastcall default_refresh_unit_order(void* object) noexcept {
  refresh_session_order_45f7d0(object);
}

std::uint16_t __fastcall default_unit_word(
    const void* unit, void*) noexcept {
  return record_word_mask_0fff(static_cast<const std::uint8_t*>(unit));
}

std::uint8_t __fastcall default_unit_icon(
    const void* unit, void*) noexcept {
  return unit_action_icon_406947(unit, nullptr);
}

void __cdecl default_fill_image(
    std::uint8_t* pixels, int width, int height,
    std::uint8_t shade) noexcept {
  tint_session_image_430480(pixels, width, height, shade);
}

SessionImageInitializationDependencies current_image_dependencies = {
    &default_reset_resource,
    &default_open_resource,
    &default_decode_resource,
    &default_container_extent,
    &default_copy_bytes,
    &default_pump_messages,
    &default_close_resource,
    &default_clear_unit_list,
    &default_order_units,
    &default_refresh_unit_order,
    &default_unit_word,
    &default_unit_icon,
    &default_fill_image,
    reinterpret_cast<const char*>(kUnitMovementResource),
    reinterpret_cast<void*>(kResourceContainerBase),
    reinterpret_cast<std::uint32_t*>(kUnitWordsBase),
    reinterpret_cast<std::uint32_t*>(kBuildOrderMode),
    reinterpret_cast<std::uint32_t*>(kActiveOrderMode),
};

SessionInitializationDependencies current_dependencies =
    kDefaultDependencies;

}  // namespace

SessionInitializationDependencies&
session_initialization_dependencies() noexcept {
  return current_dependencies;
}

void reset_session_initialization_dependencies() noexcept {
  current_dependencies = kDefaultDependencies;
}

SessionImageInitializationDependencies&
session_image_initialization_dependencies() noexcept {
  return current_image_dependencies;
}

void reset_session_image_initialization_dependencies() noexcept {
  current_image_dependencies = {
      &default_reset_resource,
      &default_open_resource,
      &default_decode_resource,
      &default_container_extent,
      &default_copy_bytes,
      &default_pump_messages,
      &default_close_resource,
      &default_clear_unit_list,
      &default_order_units,
      &default_refresh_unit_order,
      &default_unit_word,
      &default_unit_icon,
      &default_fill_image,
      reinterpret_cast<const char*>(kUnitMovementResource),
      reinterpret_cast<void*>(kResourceContainerBase),
      reinterpret_cast<std::uint32_t*>(kUnitWordsBase),
      reinterpret_cast<std::uint32_t*>(kBuildOrderMode),
      reinterpret_cast<std::uint32_t*>(kActiveOrderMode),
  };
}

std::int8_t __cdecl action_icon_code_406a75(
    std::uint32_t action_index) noexcept {
  if (action_index >= 0x200U) return static_cast<std::int8_t>(-1);

  const auto* const record = static_cast<const std::uint8_t*>(
      current_dependencies.select_action_record(action_index));
  const auto value = static_cast<std::uint32_t>(record_byte_2b(record));
  const auto remainder = value % 3U;
  std::int8_t result = static_cast<std::int8_t>(-1);
  switch (action_index) {
    case 0x00U: result = static_cast<std::int8_t>(remainder + 0x28U); break;
    case 0x01U: result = static_cast<std::int8_t>(remainder + 0x2bU); break;
    case 0x02U: result = static_cast<std::int8_t>(remainder + 0x2eU); break;
    case 0x03U:
      result = static_cast<std::int8_t>(0x39U + (remainder != 0U ? 0x14U : 0U));
      break;
    case 0x0fU: result = static_cast<std::int8_t>(remainder + 0x49U); break;
    case 0x10U: result = static_cast<std::int8_t>(remainder + 0x46U); break;
    case 0x11U: result = static_cast<std::int8_t>(remainder + 0x31U); break;
    case 0x13U: result = static_cast<std::int8_t>(remainder + 0x34U); break;
    case 0x20U:
      result = static_cast<std::int8_t>(0x4cU + (remainder != 0U ? 0xebU : 0U));
      break;
    case 0x21U:
      result = static_cast<std::int8_t>(0x3aU + (remainder != 0U ? 0x14U : 0U));
      break;
    case 0x22U: result = 0x3b; break;
    case 0x23U:
    case 0xaaU:
    case 0xabU:
    case 0xacU:
    case 0xadU: result = 0x38; break;
    case 0x48U: result = 0x4f; break;
    case 0x4cU: result = 0x3c; break;
    case 0x4dU: result = 0x3f; break;
    case 0x51U: result = 0x41; break;
    case 99U: result = 0x3c; break;
    case 100U: result = 0x3c; break;
    case 0x65U: result = 0x43; break;
    case 0x77U: result = 0x42; break;
    case 0x95U: result = 0x44; break;
    case 0xa2U:
    case 0xa9U: result = 0x52; break;
    case 0xa3U: result = 0x50; break;
    case 0xa4U: result = 0x51; break;
    case 0xa5U: result = 0x40; break;
    case 0xa6U:
    case 0xa7U:
    case 0xa8U: result = 0x3d; break;
    default: break;
  }
  return result;
}

std::uint8_t __fastcall unit_action_icon_406947(
    const void* unit, void*) noexcept {
  constexpr std::array<std::uint8_t, 53> fallback_icons = {
      0x05U, 0x05U, 0x05U, 0x00U, 0x01U, 0x02U,
      0x06U, 0x07U, 0x08U, 0x03U, 0x04U, 0x05U,
      0x09U, 0x0aU, 0x0bU, 0x12U, 0x13U, 0x14U,
      0x0cU, 0x0dU, 0x0eU, 0x0fU, 0x10U, 0x11U,
      0x15U, 0x16U, 0x17U, 0x18U, 0x19U, 0x1aU,
      0x1bU, 0x1cU, 0x1dU, 0x17U, 0x17U, 0x17U,
      0x0eU, 0x0eU, 0x0eU, 0x21U, 0x22U, 0x20U,
      0x1fU, 0x1eU, 0x17U, 0x17U, 0x27U, 0x23U,
      0x24U, 0x25U, 0x26U, 0x44U, 0x45U,
  };

  const auto* const bytes = static_cast<const std::uint8_t*>(unit);
  const auto icon = static_cast<std::uint8_t>(action_icon_code_406a75(
      record_word_mask_0fff(bytes)));
  if (icon != 0xffU) return icon;
  const auto type = record_byte_2b(bytes);
  return type < fallback_icons.size() ? fallback_icons[type] : 0x45U;
}

std::uint8_t __fastcall record_action_icon_43fc48(
    const std::uint32_t* record, void*, std::uint32_t) noexcept {
  const auto selected = static_cast<const std::uint8_t*>(
      current_dependencies.select_action_record(record[0]));
  const auto icon = unit_action_icon_406947(selected, nullptr);
  if (icon >= 0x22U) return static_cast<std::uint8_t>(icon + 0x44U);

  const auto adjustment =
      reinterpret_cast<const std::uint8_t*>(record)[5];
  const auto bounded_adjustment =
      static_cast<std::uint8_t>(adjustment <= 2U ? adjustment : 2U);
  return static_cast<std::uint8_t>(icon * 3U + bounded_adjustment);
}

void __cdecl tint_session_image_430480(
    std::uint8_t* pixels, int width, int height,
    std::uint8_t shade) noexcept {
  auto& dependencies = current_dependencies;
  const auto count = static_cast<std::uint32_t>(width) *
                     static_cast<std::uint32_t>(height);
  for (std::uint32_t index = 0; index < count; ++index) {
    const auto palette_index = pixels[index];
    if (palette_index == 0U) continue;

    const auto* const palette = dependencies.color_palette +
                                static_cast<std::size_t>(palette_index) * 3U;
    const auto first = dependencies.subtract_color(palette[0], shade);
    const auto second = dependencies.subtract_color(palette[1], shade);
    const auto third = dependencies.subtract_color(palette[2], shade);
    const auto mapped = static_cast<std::uint32_t>(first) * 0x100U +
                        static_cast<std::uint32_t>(second) * 0x10U + third;
    pixels[index] = dependencies.color_mapping[mapped];
  }
}

void __fastcall initialize_session_images_45c119(
    void* object, void*, const void* const* units,
    std::uint32_t drawable_count, std::int32_t unit_limit) noexcept {
  auto& dependencies = current_image_dependencies;
  auto* const base = static_cast<std::uint8_t*>(object);

  base[0x08] = 0U;
  base[0x09] = 0xffU;
  std::memset(base + 0x88, 0, sizeof(std::uint32_t));
  auto* const unit_slot = reinterpret_cast<const void**>(base);
  *unit_slot = units;

  std::array<std::uint32_t, 65> resource{};
  (void)dependencies.reset_resource(resource.data());
  (void)dependencies.open_resource(
      resource.data(), nullptr, dependencies.movement_resource);

  std::uint32_t loaded_count = 0;
  while (units[loaded_count] != nullptr) {
    const auto icon = dependencies.unit_icon(units[loaded_count], nullptr);
    const auto image_index = static_cast<std::uint8_t>(
        icon < 0x22U ? icon * 3U : icon + 0x44U);
    const auto decoded_output = dependencies.container(
        dependencies.resource_container, nullptr, 0U, 0U, 4U);
    (void)dependencies.decode_resource(
        resource.data(), nullptr, image_index,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            decoded_output)));

    const auto destination = dependencies.container(
        base + 0x38, nullptr, loaded_count * 0x900U, 0U, 4U);
    const auto source = dependencies.container(
        dependencies.resource_container, nullptr, 0x3600U, 0U, 4U);
    dependencies.copy_bytes(
        reinterpret_cast<const void*>(static_cast<std::uintptr_t>(source)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(destination)),
        0x900U);

    if (loaded_count < drawable_count) {
      const auto tint_target = dependencies.container(
          base + 0x38, nullptr, loaded_count * 0x900U, 0U, 4U);
      dependencies.fill_image(
          reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
              tint_target)),
          0x30, 0x30, 6U);
    }
    ++loaded_count;
    dependencies.pump_messages();
  }

  (void)dependencies.close_resource(resource.data());
  std::memcpy(base + 0x04, &loaded_count, sizeof(loaded_count));
  dependencies.clear_list(object);

  for (std::uint32_t index = 0; index < 0x1eU; ++index) {
    base[0x0aU + index] = index < loaded_count
                              ? static_cast<std::uint8_t>(index)
                              : 0xffU;
  }
  for (std::uint32_t index = 0; index < 0x0fU; ++index) {
    base[0x28U + index] = index < drawable_count
                              ? static_cast<std::uint8_t>(index)
                              : 0xffU;
  }

  dependencies.order_units(
      object, nullptr, *dependencies.build_order_mode);
  if (*dependencies.active_order_mode != *dependencies.build_order_mode) {
    dependencies.refresh_order(object);
  }

  std::memcpy(base + 0x10c, &unit_limit, sizeof(unit_limit));
  std::memcpy(base + 0x110, &drawable_count, sizeof(drawable_count));
  if (loaded_count < static_cast<std::uint32_t>(unit_limit)) {
    std::memcpy(base + 0x10c, &loaded_count, sizeof(loaded_count));
  }
  for (std::uint32_t index = 0; index < drawable_count; ++index) {
    constexpr std::uint32_t one = 1U;
    std::memcpy(base + 0x8cU + index * 4U, &one, sizeof(one));
  }
  std::memcpy(base + 0x108, &drawable_count, sizeof(drawable_count));

  for (std::uint32_t index = 0; index < loaded_count; ++index) {
    const auto word = static_cast<std::uint32_t>(
        dependencies.unit_word(units[index], nullptr));
    std::memcpy(
        dependencies.unit_words + index, &word, sizeof(word));
  }
  for (std::uint32_t index = loaded_count; index < 0x200U; ++index) {
    constexpr std::uint32_t sentinel = 0xffffU;
    std::memcpy(
        dependencies.unit_words + index, &sentinel, sizeof(sentinel));
  }
  (void)dependencies.close_resource(resource.data());
}

std::uint32_t __fastcall destroy_action_record_4032d0(
    std::uint32_t* handle) noexcept {
  return release_owned_handle_418f49(handle);
}

std::uint32_t __fastcall release_owned_handle_418f49(
    std::uint32_t* handle) noexcept {
  return close_owned_handle_4192c5(handle);
}

std::uint32_t __fastcall close_owned_handle_4192c5(
    std::uint32_t* handle) noexcept {
  if (*handle == 0U) return 1U;
  const auto result = current_dependencies.close_handle(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(*handle)));
  if (result == 0) return 0U;
  *handle = 0U;
  return 1U;
}

}  // namespace caocao::native
