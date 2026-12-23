#include <caocao/native/special_action_selection.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionTable = 0x004a1b68U;
constexpr std::uintptr_t kUnitTable = 0x004b2c50U;
constexpr std::uintptr_t kSelectionTable = 0x004927f0U;
constexpr std::uintptr_t kSelectionBufferOwner = 0x004aeb38U;
constexpr std::uintptr_t kMap = 0x004b4250U;
constexpr std::uint32_t kActionStride = 0x48U;
constexpr std::uint32_t kUnitStride = 0x24U;
constexpr std::uint32_t kSelectionMapOffset = 0x12c0U;
constexpr std::uint32_t kSelectionMapLength = 0x640U;
constexpr std::uint8_t kNoSelection = 0xffU;
constexpr std::uint32_t kFinalMask = 6U;

void __fastcall unavailable_unit(void*, void*) noexcept {}
std::uint8_t __fastcall unavailable_mode(void*, void*) noexcept { return kNoSelection; }
std::uint8_t __fastcall unavailable_range(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept { return kNoSelection; }
void __cdecl unavailable_pair(std::uint8_t, std::uint8_t) noexcept {}
void __fastcall unavailable_selection(
    void*, void*, std::uint8_t, std::uint8_t) noexcept {}
std::uint32_t __fastcall unavailable_available(const void*, void*) noexcept { return 1U; }
std::uint32_t __fastcall unavailable_marker(
    const void*, void*, char) noexcept { return 0U; }
void* __fastcall unavailable_buffer(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept {
  return nullptr;
}
void __cdecl unavailable_fill(void*, std::uint32_t, std::uint8_t) noexcept {}
std::uint8_t __fastcall unavailable_click(
    void*, void*, const std::uint8_t*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept { return kNoSelection; }
void __fastcall unavailable_mask(void*, void*, std::uint32_t) noexcept {}
void __fastcall unavailable_map(void*, void*) noexcept {}

constexpr SpecialActionSelectionDependencies kDefaultDependencies = {
    &unavailable_unit, &unavailable_mode, &unavailable_range,
    &unavailable_pair, &unavailable_selection, &unavailable_available,
    &unavailable_marker, &unavailable_buffer, &unavailable_fill,
    &unavailable_click, &unavailable_mask, &unavailable_map,
};

SpecialActionSelectionDependencies dependencies = kDefaultDependencies;

std::uint32_t action_index(const void* unit) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, unit, sizeof(value));
  return value;
}

std::uint8_t byte_at(const void* unit, std::uint32_t offset) noexcept {
  return *(static_cast<const std::uint8_t*>(unit) + offset);
}

std::uint8_t* byte_pointer(void* unit, std::uint32_t offset) noexcept {
  return static_cast<std::uint8_t*>(unit) + offset;
}

}  // namespace

SpecialActionSelectionDependencies&
special_action_selection_dependencies() noexcept {
  return dependencies;
}

void reset_special_action_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall run_special_action_selection(void* unit, void*) noexcept {
  auto& hooks = special_action_selection_dependencies();
  hooks.prepare(unit, nullptr);

  const auto unit_index = byte_at(unit, 4U);
  auto mode = hooks.read_mode(unit, nullptr);
  auto selection = hooks.select_range(
      reinterpret_cast<void*>(kMap), nullptr, unit_index, mode, 1U, 0xffU);
  if (selection == kNoSelection) return;

  hooks.set_selection(unit_index, selection);
  hooks.apply_selection(
      reinterpret_cast<void*>(kSelectionTable), nullptr, unit_index, selection);

  const auto* const selected_record = reinterpret_cast<const void*>(
      kUnitTable + static_cast<std::uintptr_t>(selection) * kUnitStride);
  if (hooks.is_available(selected_record, nullptr) != 0U) {
    hooks.set_mask(unit, nullptr, kFinalMask);
    hooks.refresh_map(reinterpret_cast<void*>(kMap), nullptr);
    return;
  }

  const auto index = action_index(unit);
  const auto* const action_record = reinterpret_cast<const void*>(
      kActionTable + static_cast<std::uintptr_t>(index) * kActionStride);
  if (hooks.has_marker(action_record, nullptr, '.') == 0U) {
    hooks.set_mask(unit, nullptr, kFinalMask);
    hooks.refresh_map(reinterpret_cast<void*>(kMap), nullptr);
    return;
  }

  auto* const selection_buffer = hooks.resolve_selection_buffer(
      reinterpret_cast<void*>(kSelectionBufferOwner), nullptr,
      kSelectionMapOffset, 0U, 4U);
  hooks.fill_selection_map(
      selection_buffer, kSelectionMapLength, kNoSelection);
  mode = hooks.read_mode(unit, nullptr);
  selection = hooks.click(
      unit, nullptr, byte_pointer(unit, 6U), mode, 0U, 0U);
  if (selection != kNoSelection) {
    hooks.set_selection(unit_index, selection);
    hooks.apply_selection(
        reinterpret_cast<void*>(kSelectionTable), nullptr, unit_index,
        selection);
  }

  hooks.set_mask(unit, nullptr, kFinalMask);
  hooks.refresh_map(reinterpret_cast<void*>(kMap), nullptr);
}

}  // namespace caocao::native
