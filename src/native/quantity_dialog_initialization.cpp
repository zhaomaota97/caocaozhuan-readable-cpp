#include <caocao/native/quantity_dialog_initialization.hpp>

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/dialog_fragment_render.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/list_control_runtime.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::int32_t __fastcall default_initialize(
    void* receiver, void*, std::uint32_t command, void* window,
    const std::uint16_t* text, std::uint32_t flag) noexcept {
  return initialize_quantity_dialog_46dc1c(
      receiver, nullptr, command, window,
      reinterpret_cast<const std::uint8_t*>(text), flag);
}

std::uint32_t __cdecl default_class_half(const void* state) noexcept {
  return unsigned_byte_half_40d28f(state);
}

std::uint32_t __cdecl default_field(const void* entry) noexcept {
  return field_u32_41a170(entry);
}

void* __fastcall default_create(
    void* receiver, void*, void* parent, void* field_24) noexcept {
  return reinterpret_cast<void*>(open_dialog_46d3d2(
      receiver, nullptr, parent, field_24));
}

void __cdecl default_render_text(const std::uint8_t* text) noexcept {
  render_dialog_fragment_46d43a(nullptr, nullptr, text);
}

std::int32_t __fastcall default_open(
    void* object, void*, std::uint32_t resource, void* parent) noexcept {
  return static_cast<std::int32_t>(open_dynamic_dialog_46d098(
      object, nullptr, resource, parent));
}

void __fastcall default_pump(void* object) noexcept {
  using Entry = void(__fastcall*)(void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0046D4D7U))(object);
}

void __fastcall default_destroy(void* object) noexcept {
  destroy_list_control_window_46d3f9(object);
}

constexpr QuantityDialogInitializationDependencies kDefaultDependencies = {
    &default_initialize,
    &default_class_half,
    &default_field,
    &default_create,
    &default_render_text,
    &default_open,
    &default_pump,
    &default_destroy,
};

QuantityDialogInitializationDependencies dependencies = kDefaultDependencies;

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u8(void* object, std::size_t offset,
              std::uint8_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  std::uint8_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

}  // namespace

QuantityDialogInitializationDependencies&
quantity_dialog_initialization_dependencies() noexcept {
  return dependencies;
}

void reset_quantity_dialog_initialization_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __fastcall initialize_quantity_dialog_46dc1c(
    void* object, void* unused_edx, std::uint32_t resource, void* parent,
    const std::uint8_t* text, std::uint32_t flag) noexcept {
  auto& hooks = dependencies;
  auto* const child = static_cast<std::uint8_t*>(object) + 0x0CU;
  store_u32(object, 0x3CU, flag);
  const auto class_value = hooks.class_half_40d28f(
      reinterpret_cast<const void*>(static_cast<std::uintptr_t>(0x004B0770U)));
  const auto table_offset = (class_value & 0xFFU) * 0x28U;
  const auto field = hooks.field_41a170(
      reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
          0x004AEB68U + table_offset)));
  auto* const child_window = hooks.create_46d3d2(
      child, nullptr, parent,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(field)));
  if (text != nullptr) hooks.render_text_46d43a(text);
  const auto result = hooks.open_46d098(
      object, unused_edx, resource, child_window);
  if (load_u32(object, 0x38U) != 0U) {
    hooks.pump_46d4d7(child);
    store_u32(object, 0x38U, 0U);
  }
  hooks.destroy_46d3f9(child);
  return result;
}

std::int32_t __fastcall initialize_quantity_dialog_46dd57(
    void* object, void* unused_edx, void* window, std::uint32_t action,
    std::uint32_t factor, std::uint32_t flag) noexcept {
  const auto factor_byte = static_cast<std::uint8_t>(factor & 0xFFU);
  store_u32(object, 0x44U, action);
  store_u8(object, 0x40U, 1U);
  store_u32(object, 0x3CU, flag);
  store_u8(object, 0x41U, factor_byte);
  store_u32(object, 0x48U, 10U);
  store_u8(object, 0x4CU, 1U);
  while (load_u32(object, 0x48U) <= factor_byte) {
    store_u32(object, 0x48U, load_u32(object, 0x48U) * 10U);
    store_u8(object, 0x4CU, static_cast<std::uint8_t>(
        load_u8(object, 0x4CU) + 1U));
  }
  return dependencies.initialize_46dc1c(
      object, unused_edx, 0x140U, window, nullptr, flag);
}

}  // namespace caocao::native
