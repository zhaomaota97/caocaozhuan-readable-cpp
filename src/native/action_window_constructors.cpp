#include <caocao/native/action_window_constructors.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/atl_destructor_wrappers.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_control_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kTextLayoutPairVtable475620 = 0x00487438U;
constexpr std::uint32_t kNestedWindowModuleTableVtable475700 = 0x00487460U;
constexpr std::uint32_t kWindowModuleTableVtable4757b0 = 0x00487548U;
constexpr std::uint32_t kWindowModuleVtable = 0x004875e0U;

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* offset_pointer(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

void* __fastcall construct_window_module_entry(void* object) noexcept {
  return initialize_window_module(object, nullptr);
}

void __fastcall destroy_window_module_entry(void* object) noexcept {
  destroy_atl_window_module(object, nullptr);
}

}  // namespace

void* __fastcall construct_text_layout_pair(
    void* object, void*) noexcept {
  (void)initialize_vtable_construct_text_layout_pair(object);
  (void)initialize_text_object(offset_pointer(object, 0x0cU));
  (void)initialize_layout_object_construct_text_layout_pair_slot_1(offset_pointer(object, 0x18U));
  (void)initialize_layout_object_construct_text_layout_pair_slot_2(offset_pointer(object, 0x68U));
  store_u32(object, 0x00U, kTextLayoutPairVtable475620);
  return object;
}

void* __fastcall construct_nested_window_module_table(
    void* object, void*) noexcept {
  (void)initialize_vtable_construct_text_layout_pair(object);
  (void)construct_window_module_table(
      offset_pointer(object, 0x0cU), nullptr);
  store_u32(object, 0x00U, kNestedWindowModuleTableVtable475700);
  return object;
}

void* __fastcall construct_window_module_table(
    void* object, void*) noexcept {
  (void)initialize_vtable_construct_text_layout_pair(object);
  construct_object_range_forward(
      offset_pointer(object, 0x1cU), 0x34U, 0x32,
      &construct_window_module_entry,
      &destroy_window_module_entry);
  store_u32(object, 0x00U, kWindowModuleTableVtable4757b0);
  return object;
}

void __fastcall dispatch_window_action(
    void* object, void*, std::uint32_t action_record) noexcept {
  const auto action_index = static_cast<std::uint32_t>(
      notify_window_control_1004(object));
  (void)insert_action_request(
      object, nullptr, action_index,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(action_record)));
}

void* __fastcall initialize_window_module(
    void* object, void*) noexcept {
  (void)initialize_vtable_construct_text_layout_pair(object);
  (void)initialize_window_image_object(offset_pointer(object, 0x20U));
  store_u32(object, 0x00U, kWindowModuleVtable);
  return object;
}

}  // namespace caocao::native
