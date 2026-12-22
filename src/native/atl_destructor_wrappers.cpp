#include <caocao/native/atl_destructor_wrappers.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

void* field_address(void* object, std::size_t offset) noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uint8_t*>(object) + offset);
}

}  // namespace

void __fastcall destroy_lambda(void* object, void*) noexcept {
  destroy_lambda_members(object, nullptr);
}

void __fastcall destroy_lambda_members(void* object, void*) noexcept {
  (void)destroy_destroy_lambda_members(field_address(object, 0xcU), nullptr);
}

void __fastcall destroy_atl_window_module(void* object, void*) noexcept {
  destroy_subobject(field_address(object, 0x20U));
}

}  // namespace caocao::native
