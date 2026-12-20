#include <caocao/native/action_window_constructors.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_control_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kWindowModuleVtable = 0x004875e0U;

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* offset_pointer(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

}  // namespace

void __fastcall dispatch_window_action_473080(
    void* object, void*, std::uint32_t action_record) noexcept {
  const auto action_index = static_cast<std::uint32_t>(
      notify_window_control_1004_41c3c0(object));
  (void)insert_action_request_463d83(
      object, nullptr, action_index,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(action_record)));
}

void* __fastcall initialize_window_module_475850(
    void* object, void*) noexcept {
  (void)initialize_vtable_40e3a0(object);
  (void)initialize_window_image_object_463322(offset_pointer(object, 0x20U));
  store_u32(object, 0x00U, kWindowModuleVtable);
  return object;
}

}  // namespace caocao::native
