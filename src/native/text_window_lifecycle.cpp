#include <caocao/native/text_window_lifecycle.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t __fastcall unavailable_method(void*, void*) noexcept {
  return 0;
}

constexpr TextWindowLifecycleDependencies kDefaultDependencies = {
    &unavailable_method,
    &unavailable_method,
    &unavailable_method,
    &unavailable_method,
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

void* __fastcall construct_text_window_40dec0(
    void* receiver, void*) noexcept {
  auto& current = text_window_lifecycle_dependencies();
  (void)current.construct_base_40df70(receiver, nullptr);
  (void)current.construct_member_463322(
      offset_pointer(receiver, 0x2CU), nullptr);
  store_u32(receiver, 0x00486458U);
  return receiver;
}

std::uint32_t __fastcall destroy_text_window_40df20(
    void* receiver, void*) noexcept {
  auto& current = text_window_lifecycle_dependencies();
  (void)current.destroy_member_40e1f0(
      offset_pointer(receiver, 0x2CU), nullptr);
  return current.destroy_base_40df90(receiver, nullptr);
}

}  // namespace caocao::native
