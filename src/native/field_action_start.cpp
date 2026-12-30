#include <caocao/native/field_action_start.hpp>

#include <caocao/native/action_transition_dispatch.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {

namespace {

std::uint32_t __fastcall default_begin_transition(
    void* state, void* unused_edx, std::uint8_t action,
    std::uint8_t source) noexcept {
  return dispatch_action_transition(state, unused_edx, action, source);
}

void __fastcall default_set_object_bits(
    void* object, void*, std::uint32_t bits) noexcept {
  set_byte_bits(object, bits);
}

void __fastcall default_refresh_global_events(
    void* map, void*, std::uint32_t value) noexcept {
  store_u8_invoke_slot_13(map, value);
}

constexpr FieldActionDependencies kDefaultDependencies = {
    &default_begin_transition,
    &default_set_object_bits,
    &default_refresh_global_events,
};

FieldActionDependencies dependencies = kDefaultDependencies;

}  // namespace

FieldActionDependencies& field_action_dependencies() noexcept {
  return dependencies;
}

void reset_field_action_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall start_field_action(
    FieldActionState* state, void*, std::uint8_t action) noexcept {
  auto& hooks = field_action_dependencies();
  if (!hooks.begin_transition(
          reinterpret_cast<void*>(0x00497AF8U), nullptr,
          action, state->source_mode)) {
    return;
  }

  hooks.set_object_bits(state, nullptr, 6U);
  hooks.refresh_global_events(
      reinterpret_cast<void*>(0x004B4250U), nullptr, 0U);
}

}  // namespace caocao::native
