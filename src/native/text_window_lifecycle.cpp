#include <caocao/native/text_window_lifecycle.hpp>

#include <caocao/native/native_object.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t __fastcall construct_base_adapter(void* receiver, void*) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      initialize_text_window_base(receiver)));
}

std::uint32_t __fastcall construct_member_adapter(
    void* receiver, void*) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      initialize_window_image_object(receiver)));
}

std::uint32_t __fastcall destroy_member_adapter(void* receiver, void*) noexcept {
  destroy_subobject(receiver);
  return 0U;
}

std::uint32_t __fastcall destroy_base_adapter(
    void* receiver, void* edx) noexcept {
  return destroy_destroy_lambda_members(receiver, edx);
}

constexpr TextWindowLifecycleDependencies kDefaultDependencies = {
    &construct_base_adapter,
    &construct_member_adapter,
    &destroy_member_adapter,
    &destroy_base_adapter,
};

TextWindowLifecycleDependencies dependencies = kDefaultDependencies;

void* offset_pointer(void* receiver, std::uintptr_t offset) noexcept {
  return reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(receiver) + offset);
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

}  // namespace

TextWindowLifecycleDependencies&
text_window_lifecycle_dependencies() noexcept {
  return dependencies;
}

void reset_text_window_lifecycle_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* __fastcall construct_text_window_default_construct_text_window(
    void* receiver, void*) noexcept {
  auto& current = text_window_lifecycle_dependencies();
  (void)current.construct_base(receiver, nullptr);
  (void)current.construct_member(
      offset_pointer(receiver, 0x2CU), nullptr);
  store_u32(receiver, 0x00486458U);
  return receiver;
}

std::uint32_t __fastcall destroy_text_window(
    void* receiver, void*) noexcept {
  auto& current = text_window_lifecycle_dependencies();
  (void)current.destroy_member(
      offset_pointer(receiver, 0x2CU), nullptr);
  return current.destroy_base_text_dialog_dispatch_dependencies(receiver, nullptr);
}

}  // namespace caocao::native
