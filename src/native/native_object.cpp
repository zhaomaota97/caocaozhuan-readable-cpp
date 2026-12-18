#include <caocao/native/native_object.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kObjectCountAddress = 0x004b68c8U;
constexpr std::uint32_t kBaseVtable = 0x00486f00U;
constexpr std::uint32_t kTextObjectVtable = 0x00486580U;

std::uint32_t object_count_4b68c8 = 0;

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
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

void set_differential_native_object_value(std::uint32_t address,
                                          std::uint32_t value) noexcept {
  if (address == kObjectCountAddress) object_count_4b68c8 = value;
}

}  // namespace caocao::native
