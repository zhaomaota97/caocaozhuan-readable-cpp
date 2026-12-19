#include <caocao/native/action_selection.hpp>

#include <caocao/native/exact_helpers.hpp>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionStateBase = 0x004AF4C0U;
constexpr std::uint32_t kActionStateStride = 0x46U;

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

std::uint8_t __fastcall default_initial_branch_flag(
    const void* object, void*) noexcept {
  return field_u8_425b50(object);
}

constexpr ActionSelectionDependencies kDefaultDependencies = {
    &default_initial_branch_flag,
};

ActionSelectionDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionSelectionDependencies& action_selection_dependencies() noexcept {
  return dependencies;
}

void reset_action_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __cdecl action_initial_branch_439522(
    std::uint8_t action) noexcept {
  auto& hooks = action_selection_dependencies();
  const auto* const state_object = address_pointer(
      kActionStateBase + static_cast<std::uint32_t>(action) *
                             kActionStateStride);
  if (hooks.initial_branch_flag(state_object, nullptr) == 0U) return 0U;
  if (action < 0x27U || action > 0x39U) return 1U;
  return 2U;
}

}  // namespace caocao::native
