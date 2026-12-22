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

void* __fastcall initialize_action_dialog_constructor_dependencies_slot_1(void* subobject, void*) noexcept {
  return initialize_game_object_initialize_slot_2(subobject);
}

void* __fastcall initialize_action_dialog_constructor_dependencies_slot_2(void* subobject, void*) noexcept {
  return initialize_vtable_initialize(subobject, nullptr);
}

void __fastcall store_action_dialog_constructor_dependencies_slot_1(
    void* subobject, void*, std::uint32_t value) noexcept {
  store_u32_default_store_slot_2(subobject, value);
}

void* __fastcall initialize_action_dialog_container_dependencies_slot_1(void* subobject, void*) noexcept {
  return initialize_game_object_initialize_slot_1(subobject);
}

void* __fastcall initialize_action_dialog_container_dependencies_slot_2(void* subobject, void*) noexcept {
  return initialize_text_layout_object_initialize(subobject);
}

void* __fastcall initialize_action_dialog_container_dependencies_slot_3(void* subobject, void*) noexcept {
  return construct_render_table(subobject, nullptr);
}

void* __fastcall initialize_action_dialog_container_dependencies_slot_4(void* subobject, void*) noexcept {
  return initialize_text_object(subobject);
}

void __fastcall store_action_dialog_constructor_dependencies_slot_2(
    void* subobject, void*, std::uint32_t value) noexcept {
  store_u32_store(subobject, value);
}

constexpr ActionDialogConstructorDependencies kDefaultDependencies = {
    &initialize_action_dialog_constructor_dependencies_slot_1,
    &initialize_action_dialog_constructor_dependencies_slot_2,
    &store_action_dialog_constructor_dependencies_slot_1,
    &store_action_dialog_constructor_dependencies_slot_2,
};

ActionDialogConstructorDependencies dependencies = kDefaultDependencies;

constexpr ActionDialogContainerDependencies kDefaultContainerDependencies = {
    &initialize_action_dialog_container_dependencies_slot_1,
    &initialize_action_dialog_container_dependencies_slot_2,
    &initialize_action_dialog_container_dependencies_slot_3,
    &initialize_action_dialog_container_dependencies_slot_4,
    &store_action_dialog_constructor_dependencies_slot_1,
    &store_action_dialog_constructor_dependencies_slot_2,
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

void* __fastcall construct_action_dialog(void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  auto* const primary = bytes + kPrimarySubobjectOffset;
  auto* const secondary = bytes + kSecondarySubobjectOffset;
  (void)hooks.initialize_action_dialog_constructor_dependencies_slot_1(primary, nullptr);
  (void)hooks.initialize_action_dialog_constructor_dependencies_slot_2(secondary, nullptr);
  store_value<std::uint32_t>(receiver, 0, 0);
  hooks.store_action_dialog_constructor_dependencies_slot_1(primary, nullptr, pointer_value(secondary));
  hooks.store_action_dialog_constructor_dependencies_slot_2(secondary, nullptr, pointer_value(primary));
  return receiver;
}

void* __fastcall construct_action_dialog_container(
    void* receiver, void*) noexcept {
  auto& hooks = container_dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  auto* const window = bytes + kContainerWindowOffset;
  auto* const layout = bytes + kContainerLayoutOffset;
  auto* const action = bytes + kContainerActionOffset;
  auto* const text = bytes + kContainerTextOffset;
  (void)hooks.initialize_action_dialog_container_dependencies_slot_1(window, nullptr);
  (void)hooks.initialize_action_dialog_container_dependencies_slot_2(layout, nullptr);
  (void)hooks.initialize_action_dialog_container_dependencies_slot_3(action, nullptr);
  (void)hooks.initialize_action_dialog_container_dependencies_slot_4(text, nullptr);
  store_value<std::uint32_t>(receiver, 0, 0);
  store_value<std::uint8_t>(receiver, 8, 0);
  hooks.store_action_dialog_constructor_dependencies_slot_1(window, nullptr, pointer_value(action));
  hooks.store_action_dialog_constructor_dependencies_slot_2(action, nullptr, pointer_value(window));
  return receiver;
}

}  // namespace caocao::native
