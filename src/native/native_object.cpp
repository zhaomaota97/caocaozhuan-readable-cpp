#include <caocao/native/native_object.hpp>
#include <caocao/native/draw_state_wrappers.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kObjectCountAddress = 0x004b68c8U;
constexpr std::uint32_t kBaseVtable = 0x00486f00U;
constexpr std::uint32_t kTextObjectVtable = 0x00486580U;
constexpr std::uint32_t kSubobjectVtable = 0x00486f78U;
constexpr std::uint32_t kLayoutVtable = 0x00486f20U;
constexpr std::uint32_t kWindowImageVtable = 0x00486f10U;
constexpr std::uint32_t kTextLayoutVtable = 0x00486528U;
constexpr std::uint32_t kTextBaseVtable = 0x004864d0U;
constexpr std::uint32_t kTextSubobjectVtable = 0x004865e0U;
constexpr std::uint32_t kTextCompositeVtable = 0x004865b8U;
constexpr std::uint32_t kControlWindowVtable = 0x00486628U;
constexpr std::uint32_t kTextWindowBaseVtable = 0x00486480U;
constexpr std::uint32_t kTextWindowVtable = 0x004864a8U;
constexpr std::uint32_t kTextLayout472940Vtable = 0x00486f90U;
constexpr std::uint32_t kLayout472b40Vtable = 0x00487090U;
constexpr std::uint32_t kTextComposite472ed0Vtable = 0x00487250U;
constexpr std::uint32_t kTextLayout473060Vtable = 0x00487348U;
constexpr std::uint32_t kVtable475600 = 0x00487410U;
constexpr std::uint32_t kLayout475750Vtable = 0x00487488U;
constexpr std::uint32_t kLayout475770Vtable = 0x004874e8U;
constexpr std::uint32_t kLayout475810Vtable = 0x00487580U;
constexpr std::uint32_t kTextLayout43e410Vtable = 0x00486738U;
constexpr std::uint32_t kTextComposite43e340Vtable = 0x00486710U;
constexpr std::uint32_t kTextComposite5f6b0Vtable = 0x004867c8U;
constexpr std::uint32_t kTextLayout473030Vtable = 0x004872e8U;

std::uint32_t object_count_4b68c8 = 0;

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

std::uintptr_t load_pointer(const void* address) noexcept {
  std::uintptr_t pointer = 0;
  std::memcpy(&pointer, address, sizeof(pointer));
  return pointer;
}

}  // namespace

std::uint32_t global_object_count_4b68c8() noexcept {
  return object_count_4b68c8;
}

void set_native_object_count_4b68c8(std::uint32_t value) noexcept {
  object_count_4b68c8 = value;
}

void decrement_native_object_count_4b68c8() noexcept {
  --object_count_4b68c8;
}

void* initialize_native_object_462765(void* object) noexcept {
  store_u32(object, 0, kBaseVtable);
  ++object_count_4b68c8;
  store_u32(object, 4, 0);
  store_u32(object, 8, 0);
  return object;
}

std::uint32_t lookup_linked_list_value_462650(
    const void* head, std::uint32_t key, std::uint32_t* output) noexcept {
  auto node = reinterpret_cast<const std::uint8_t*>(head);
  while (node != nullptr) {
    std::uint32_t node_key = 0;
    std::memcpy(&node_key, node + sizeof(std::uintptr_t), sizeof(node_key));
    if (node_key == key) {
      std::memcpy(output, node + sizeof(std::uintptr_t) + sizeof(node_key),
                  sizeof(*output));
      return 1;
    }
    node = reinterpret_cast<const std::uint8_t*>(load_pointer(node));
  }
  return 0;
}

void* initialize_text_object_40e290(void* object) noexcept {
  initialize_native_object_462765(object);
  store_u32(object, 0, kTextObjectVtable);
  return object;
}

void* initialize_native_subobject_472820(void* object) noexcept {
  initialize_native_object_462765(object);
  store_u32(object, 0, kSubobjectVtable);
  return object;
}

void* initialize_native_layout_object_463bad(void* object) noexcept {
  initialize_native_object_462765(object);
  auto* subobject = static_cast<std::uint8_t*>(object) + 0x40;
  initialize_native_subobject_472820(subobject);
  store_u32(object, 0x00, kLayoutVtable);
  store_u32(object, 0x0c, 0);
  store_u32(object, 0x10, 0);
  static_cast<std::uint8_t*>(object)[0x14] = 0;
  store_u32(object, 0x18, 0);
  store_u32(object, 0x1c, 0xffffffffU);
  store_u32(object, 0x20, 0);
  store_u32(object, 0x24, 0);
  store_u32(object, 0x28, 0x01000013U);
  store_u32(object, 0x2c, 0x01000015U);
  store_u32(object, 0x30, 0x0100001eU);
  store_u32(object, 0x34, 0);
  store_u32(object, 0x38, 0x010000aaU);
  store_u32(object, 0x4c, 0);
  return object;
}

void* initialize_window_image_object_463322(void* object) noexcept {
  initialize_native_object_462765(object);
  initialize_u32_pair_40b73e(
      static_cast<std::uint8_t*>(object) + 0x0c, 0, 0);
  store_u32(object, 0x00, kWindowImageVtable);
  return object;
}

void* initialize_text_layout_object_40e250(void* object) noexcept {
  initialize_native_layout_object_463bad(object);
  store_u32(object, 0x00, kTextLayoutVtable);
  store_u32(object, 0x2c, load_u32(object, 0x28));
  store_u32(object, 0x34, load_u32(object, 0x30));
  return object;
}

void* initialize_text_base_object_40e210(void* object) noexcept {
  initialize_text_layout_object_40e250(object);
  store_u32(object, 0x00, kTextBaseVtable);
  return object;
}

void* initialize_text_subobject_40e410(void* object) noexcept {
  initialize_native_object_462765(object);
  store_u32(object, 0x00, kTextSubobjectVtable);
  store_u32(object, 0x0c, 0);
  store_u32(object, 0x10, 0);
  store_u32(object, 0x14, 0);
  return object;
}

void* initialize_text_composite_40e3e0(void* object) noexcept {
  initialize_vtable_40e3a0(object);
  initialize_text_subobject_40e410(static_cast<std::uint8_t*>(object) + 0x0c);
  store_u32(object, 0x00, kTextCompositeVtable);
  return object;
}

void* initialize_control_window_418ae0(void* object) noexcept {
  (void)initialize_fields_410910(
      static_cast<std::uint8_t*>(object) + 0x04U);
  for (std::size_t offset = 0x18U; offset <= 0x2cU; offset += 4U) {
    store_u32(object, offset, 0U);
  }
  store_u32(object, 0x00U, kControlWindowVtable);
  return object;
}

void* initialize_text_window_base_40df70(void* object) noexcept {
  initialize_text_composite_40e3e0(object);
  store_u32(object, 0x00, kTextWindowBaseVtable);
  return object;
}

void* initialize_text_window_object_40e0b0(void* object) noexcept {
  initialize_vtable_40e3a0(object);
  initialize_text_base_object_40e210(static_cast<std::uint8_t*>(object) + 0x14);
  initialize_text_object_40e290(static_cast<std::uint8_t*>(object) + 0x6a8);
  store_u32(object, 0x00, kTextWindowVtable);
  return object;
}

void* initialize_text_layout_object_472940(void* object) noexcept {
  initialize_text_layout_object_40e250(object);
  store_u32(object, 0x00, kTextLayout472940Vtable);
  return object;
}

void* initialize_layout_object_472b40(void* object) noexcept {
  initialize_native_layout_object_463bad(object);
  store_u32(object, 0x00, kLayout472b40Vtable);
  return object;
}

void* initialize_text_composite_472ed0(void* object) noexcept {
  initialize_text_composite_40e3e0(object);
  store_u32(object, 0x00, kTextComposite472ed0Vtable);
  return object;
}

void* initialize_text_layout_object_473060(void* object) noexcept {
  initialize_text_layout_object_40e250(object);
  store_u32(object, 0x00, kTextLayout473060Vtable);
  return object;
}

void* initialize_vtable_object_475600(void* object) noexcept {
  initialize_vtable_40e3a0(object);
  store_u32(object, 0x00, kVtable475600);
  return object;
}

void* initialize_layout_object_475750(void* object) noexcept {
  initialize_layout_object_475810(object);
  store_u32(object, 0x00, kLayout475750Vtable);
  return object;
}

void* initialize_layout_object_475770(void* object) noexcept {
  initialize_layout_object_475810(object);
  store_u32(object, 0x00, kLayout475770Vtable);
  return object;
}

void* initialize_layout_object_475810(void* object) noexcept {
  initialize_native_layout_object_463bad(object);
  store_u32(object, 0x00, kLayout475810Vtable);
  return object;
}

void* initialize_text_layout_object_43e410(void* object) noexcept {
  initialize_text_layout_object_40e250(object);
  store_u32(object, 0x00, kTextLayout43e410Vtable);
  store_u32(object, 0x50, 0);
  return object;
}

void* initialize_text_composite_43e340(void* object) noexcept {
  initialize_text_composite_40e3e0(object);
  initialize_text_layout_object_43e410(
      static_cast<std::uint8_t*>(object) + 0x24);
  store_u32(object, 0x00, kTextComposite43e340Vtable);
  return object;
}

void* initialize_text_composite_5f6b0(void* object) noexcept {
  (void)pointer_self_45f710(static_cast<std::uint8_t*>(object) + 0x09U);
  initialize_text_composite_40e3e0(object);
  store_u32(object, 0x00, kTextComposite5f6b0Vtable);
  return object;
}

void __fastcall destroy_text_composite_5f720(void* object) noexcept {
  store_u32(object, 0x00, kTextComposite5f6b0Vtable);
  (void)cleanup_subobject_40e460(object, nullptr);
  empty_thiscall_42b510(object);
}

void* initialize_text_layout_object_473030(void* object) noexcept {
  initialize_text_layout_object_40e250(object);
  store_u32(object, 0x00, kTextLayout473030Vtable);
  store_u32(object, 0x50, 0);
  return object;
}

void set_differential_native_object_value(std::uint32_t address,
                                          std::uint32_t value) noexcept {
  if (address == kObjectCountAddress) object_count_4b68c8 = value;
}

}  // namespace caocao::native
