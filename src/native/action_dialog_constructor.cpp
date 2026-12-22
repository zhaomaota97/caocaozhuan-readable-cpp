#include <caocao/native/action_dialog_constructor.hpp>

#include <caocao/native/composite_constructors.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/native_forwarders.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_forwarder_variants.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::size_t kPrimarySubobjectOffset = 0x08U;
constexpr std::size_t kSecondarySubobjectOffset = 0x6a0U;
constexpr std::size_t kContainerWindowOffset = 0x0cU;
constexpr std::size_t kContainerLayoutOffset = 0xe0U;
constexpr std::size_t kContainerActionOffset = 0x1b0U;
constexpr std::size_t kContainerTextOffset = 0x27cU;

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

void* __fastcall initialize_473010(void* subobject, void*) noexcept {
  return initialize_game_object_473010(subobject);
}

void* __fastcall initialize_473060(void* subobject, void*) noexcept {
  return initialize_text_layout_object_473060(subobject);
}

void* __fastcall initialize_472f50(void* subobject, void*) noexcept {
  return construct_render_table_472f50(subobject, nullptr);
}

void* __fastcall initialize_40e290(void* subobject, void*) noexcept {
  return initialize_text_object_40e290(subobject);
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

constexpr ActionDialogContainerDependencies kDefaultContainerDependencies = {
    &initialize_473010,
    &initialize_473060,
    &initialize_472f50,
    &initialize_40e290,
    &store_472a30,
    &store_472fd0,
};

ActionDialogContainerDependencies container_dependencies =
    kDefaultContainerDependencies;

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

ActionDialogContainerDependencies&
action_dialog_container_dependencies() noexcept {
  return container_dependencies;
}

void reset_action_dialog_container_dependencies() noexcept {
  container_dependencies = kDefaultContainerDependencies;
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

void* __fastcall construct_action_dialog_container_46a917(
    void* receiver, void*) noexcept {
  auto& hooks = container_dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  auto* const window = bytes + kContainerWindowOffset;
  auto* const layout = bytes + kContainerLayoutOffset;
  auto* const action = bytes + kContainerActionOffset;
  auto* const text = bytes + kContainerTextOffset;
  (void)hooks.initialize_473010(window, nullptr);
  (void)hooks.initialize_473060(layout, nullptr);
  (void)hooks.initialize_472f50(action, nullptr);
  (void)hooks.initialize_40e290(text, nullptr);
  store_value<std::uint32_t>(receiver, 0, 0);
  store_value<std::uint8_t>(receiver, 8, 0);
  hooks.store_472a30(window, nullptr, pointer_value(action));
  hooks.store_472fd0(action, nullptr, pointer_value(window));
  return receiver;
}

}  // namespace caocao::native
