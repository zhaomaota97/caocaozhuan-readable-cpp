#include <caocao/native/native_object_wrappers.hpp>

#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kSurfaceHolderVtable = 0x004876D0U;
constexpr std::uint32_t kSmallSurfaceHolderVtable = 0x004876E0U;
constexpr std::uint32_t kSurfaceCompositeVtable = 0x00487658U;
constexpr std::uint32_t kMediumSurfaceCompositeVtable = 0x00487668U;

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* byte_offset(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

void __fastcall system_destroy_surface(void* object, void* unused) noexcept {
  destroy_surface_default_destroy_surface_slot_2(object, unused);
}

void __fastcall system_destroy_base(void* object, void*) noexcept {
  destroy_base_object(object);
}

constexpr NativeObjectWrapperDependencies kDefaultDependencies = {
    &system_destroy_surface,
    &system_destroy_base,
};

NativeObjectWrapperDependencies dependencies = kDefaultDependencies;

void __fastcall system_destroy_base_subobject(void* object, void*) noexcept {
  destroy_subobject(object);
}

constexpr NativeObjectCompositeDependencies kDefaultCompositeDependencies = {
    &system_destroy_base_subobject,
};

NativeObjectCompositeDependencies composite_dependencies =
    kDefaultCompositeDependencies;

alignas(4) std::uint8_t fixed_surface_storage[0x120];
alignas(4) std::uint8_t fixed_medium_storage[0xB4];

constexpr std::uintptr_t kNativeFixedSurface = 0x004B6A98U;
constexpr std::uintptr_t kNativeFixedMedium = 0x004B6BC0U;

std::uint8_t* fixed_surface_storage_entry() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(kNativeFixedSurface);
  }
  return fixed_surface_storage;
}

std::uint8_t* fixed_medium_storage_entry() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(kNativeFixedMedium);
  }
  return fixed_medium_storage;
}

void __cdecl system_initialize_surface() noexcept {
  initialize_fixed_surface_composite();
}

void __cdecl system_destroy_surface() noexcept {
  destroy_fixed_surface_composite();
}

void __cdecl system_initialize_medium() noexcept {
  initialize_fixed_medium_surface();
}

void __cdecl system_destroy_medium() noexcept {
  destroy_fixed_medium_surface();
}

constexpr NativeObjectFixedDependencies kDefaultFixedDependencies = {
    &system_initialize_surface,
    &system_destroy_surface,
    &register_fixed_exit_callback_slot_36,
    &system_initialize_medium,
    &system_destroy_medium,
    &register_fixed_exit_callback_slot_37,
};

NativeObjectFixedDependencies fixed_dependencies = kDefaultFixedDependencies;

}  // namespace

NativeObjectWrapperDependencies&
native_object_wrapper_dependencies() noexcept {
  return dependencies;
}

void reset_native_object_wrapper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

NativeObjectCompositeDependencies&
native_object_composite_dependencies() noexcept {
  return composite_dependencies;
}

void reset_native_object_composite_dependencies() noexcept {
  composite_dependencies = kDefaultCompositeDependencies;
}

NativeObjectFixedDependencies& native_object_fixed_dependencies() noexcept {
  return fixed_dependencies;
}

void reset_native_object_fixed_dependencies() noexcept {
  fixed_dependencies = kDefaultFixedDependencies;
}

void* __fastcall initialize_surface_composite(
    void* object, void*) noexcept {
  (void)initialize_native_object_initialize_surface_composite(object, nullptr);
  (void)initialize_surface_holder(byte_offset(object, 0x18), nullptr);
  (void)initialize_surface_holder(byte_offset(object, 0x4C), nullptr);
  (void)initialize_surface_holder(byte_offset(object, 0x80), nullptr);
  (void)initialize_small_surface_holder(
      byte_offset(object, 0xB4), nullptr);
  (void)initialize_small_surface_holder(
      byte_offset(object, 0xE0), nullptr);
  store_u32(object, 0x00, kSurfaceCompositeVtable);
  return object;
}

void __fastcall destroy_surface_composite(
    void* object, void*) noexcept {
  destroy_small_surface_holder(byte_offset(object, 0xE0), nullptr);
  destroy_small_surface_holder(byte_offset(object, 0xB4), nullptr);
  destroy_surface_holder(byte_offset(object, 0x80), nullptr);
  destroy_surface_holder(byte_offset(object, 0x4C), nullptr);
  destroy_surface_holder(byte_offset(object, 0x18), nullptr);
  native_object_composite_dependencies().destroy_base_subobject(object, nullptr);
}

void* __fastcall initialize_medium_surface_composite(
    void* object, void*) noexcept {
  (void)initialize_native_object_initialize_surface_composite(object, nullptr);
  (void)initialize_surface_holder(byte_offset(object, 0x18), nullptr);
  (void)initialize_surface_holder(byte_offset(object, 0x4C), nullptr);
  (void)initialize_surface_holder(byte_offset(object, 0x80), nullptr);
  store_u32(object, 0x00, kMediumSurfaceCompositeVtable);
  return object;
}

void __fastcall destroy_medium_surface_composite(
    void* object, void*) noexcept {
  destroy_surface_holder(byte_offset(object, 0x80), nullptr);
  destroy_surface_holder(byte_offset(object, 0x4C), nullptr);
  destroy_surface_holder(byte_offset(object, 0x18), nullptr);
  native_object_composite_dependencies().destroy_base_subobject(object, nullptr);
}

std::uint8_t* fixed_surface_composite_storage() noexcept {
  return fixed_surface_storage_entry();
}

std::uint8_t* fixed_medium_surface_storage() noexcept {
  return fixed_medium_storage_entry();
}

void __cdecl initialize_fixed_surface_composite() noexcept {
  (void)initialize_surface_composite(fixed_surface_storage_entry(), nullptr);
}

void __cdecl destroy_fixed_surface_composite() noexcept {
  destroy_surface_composite(fixed_surface_storage_entry(), nullptr);
}

void __cdecl initialize_fixed_medium_surface() noexcept {
  (void)initialize_medium_surface_composite(
      fixed_medium_storage_entry(), nullptr);
}

void __cdecl destroy_fixed_medium_surface() noexcept {
  destroy_medium_surface_composite(fixed_medium_storage_entry(), nullptr);
}

void __cdecl run_fixed_surface_lifecycle() noexcept {
  auto& hooks = native_object_fixed_dependencies();
  hooks.initialize_surface();
  (void)hooks.register_surface();
}

void __cdecl run_fixed_medium_lifecycle() noexcept {
  auto& hooks = native_object_fixed_dependencies();
  hooks.initialize_medium();
  (void)hooks.register_medium();
}

void* __fastcall initialize_surface_holder(
    void* object, void*) noexcept {
  (void)initialize_native_object_initialize_text_object(object);
  (void)initialize_seven_dwords(byte_offset(object, 0x18));
  store_u32(object, 0x00, kSurfaceHolderVtable);
  store_u32(object, 0x0C, 0);
  store_u32(object, 0x14, 0);
  return object;
}

void* __fastcall initialize_small_surface_holder(
    void* object, void*) noexcept {
  (void)initialize_native_object_initialize_text_object(object);
  (void)initialize_seven_dwords(byte_offset(object, 0x10));
  store_u32(object, 0x00, kSmallSurfaceHolderVtable);
  store_u32(object, 0x0C, 0);
  return object;
}

void __fastcall destroy_surface_holder(void* object, void*) noexcept {
  auto& hooks = native_object_wrapper_dependencies();
  hooks.destroy_surface(byte_offset(object, 0x18), nullptr);
  hooks.destroy_base(object, nullptr);
}

void __fastcall destroy_small_surface_holder(
    void* object, void*) noexcept {
  auto& hooks = native_object_wrapper_dependencies();
  hooks.destroy_surface(byte_offset(object, 0x10), nullptr);
  hooks.destroy_base(object, nullptr);
}

}  // namespace caocao::native
