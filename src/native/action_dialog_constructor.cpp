#include <caocao/native/action_dialog_constructor.hpp>

#include <caocao/native/native_forwarders.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_forwarder_variants.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::size_t kPrimarySubobjectOffset = 0x08U;
constexpr std::size_t kSecondarySubobjectOffset = 0x6a0U;

void* __fastcall initialize_4730b0(void* subobject, void*) noexcept {
  return initialize_game_object_4730b0(subobject);
}

void* __fastcall initialize_4730d0(void* subobject, void*) noexcept {
  return initialize_vtable_4730d0(subobject, nullptr);
}

void __fastcall store_472a30(
    void* subobject, void*, std::uint32_t value) noexcept {
  store_u32_472a30(subobject, value);
}

void __fastcall store_472fd0(
    void* subobject, void*, std::uint32_t value) noexcept {
  store_u32_472fd0(subobject, value);
}

constexpr ActionDialogConstructorDependencies kDefaultDependencies = {
    &initialize_4730b0,
    &initialize_4730d0,
    &store_472a30,
    &store_472fd0,
};

ActionDialogConstructorDependencies dependencies = kDefaultDependencies;

template <typename T>
void store_value(void* object, std::size_t offset, T value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  for (std::size_t index = 0; index < sizeof(T); ++index) {
    bytes[offset + index] = reinterpret_cast<const std::uint8_t*>(&value)[index];
  }
}

std::uint32_t pointer_value(void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

}  // namespace

ActionDialogConstructorDependencies&
action_dialog_constructor_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_constructor_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* __fastcall construct_action_dialog_46bfa5(void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  auto* const primary = bytes + kPrimarySubobjectOffset;
  auto* const secondary = bytes + kSecondarySubobjectOffset;
  (void)hooks.initialize_4730b0(primary, nullptr);
  (void)hooks.initialize_4730d0(secondary, nullptr);
  store_value<std::uint32_t>(receiver, 0, 0);
  hooks.store_472a30(primary, nullptr, pointer_value(secondary));
  hooks.store_472fd0(secondary, nullptr, pointer_value(primary));
  return receiver;
}

}  // namespace caocao::native
