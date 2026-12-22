#include <caocao/native/quantity_dialog_initialization.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::int32_t __fastcall default_initialize(
    void* receiver, void*, std::uint32_t command, void* window,
    const std::uint16_t* text, std::uint32_t flag) noexcept {
  using Entry = std::int32_t(__fastcall*)(
      void*, void*, std::uint32_t, void*, const std::uint16_t*,
      std::uint32_t);
  return reinterpret_cast<Entry>(
      static_cast<std::uintptr_t>(0x0046DC1CU))(
      receiver, nullptr, command, window, text, flag);
}

constexpr QuantityDialogInitializationDependencies kDefaultDependencies = {
    &default_initialize,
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
