#include <caocao/native/native_object_wrappers.hpp>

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

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* byte_offset(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

void __fastcall system_destroy_surface(void* object, void* unused) noexcept {
  destroy_surface_40b890(object, unused);
}

void __fastcall system_destroy_base(void* object, void*) noexcept {
  destroy_base_object_46279f(object);
}

constexpr NativeObjectWrapperDependencies kDefaultDependencies = {
    &system_destroy_surface,
    &system_destroy_base,
};

NativeObjectWrapperDependencies dependencies = kDefaultDependencies;

}  // namespace

NativeObjectWrapperDependencies&
native_object_wrapper_dependencies() noexcept {
  return dependencies;
}

void reset_native_object_wrapper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* __fastcall initialize_surface_holder_47b2d0(
    void* object, void*) noexcept {
  (void)initialize_native_object_462765(object);
  (void)initialize_seven_dwords_40b830(byte_offset(object, 0x18));
  store_u32(object, 0x00, kSurfaceHolderVtable);
  store_u32(object, 0x0C, 0);
  store_u32(object, 0x14, 0);
  return object;
}

void* __fastcall initialize_small_surface_holder_47b350(
    void* object, void*) noexcept {
  (void)initialize_native_object_462765(object);
  (void)initialize_seven_dwords_40b830(byte_offset(object, 0x10));
  store_u32(object, 0x00, kSmallSurfaceHolderVtable);
  store_u32(object, 0x0C, 0);
  return object;
}

void __fastcall destroy_surface_holder_47b120(void* object, void*) noexcept {
  auto& hooks = native_object_wrapper_dependencies();
  hooks.destroy_surface(byte_offset(object, 0x18), nullptr);
  hooks.destroy_base(object, nullptr);
}

void __fastcall destroy_small_surface_holder_47b170(
    void* object, void*) noexcept {
  auto& hooks = native_object_wrapper_dependencies();
  hooks.destroy_surface(byte_offset(object, 0x10), nullptr);
  hooks.destroy_base(object, nullptr);
}

}  // namespace caocao::native
