#include <caocao/native/initialize_action_slot_layout.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004B2C50U;
constexpr std::uint32_t kActionRecordStride = 0x24U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* load_pointer(const void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

const void* action_record(std::uint8_t action) noexcept {
  return reinterpret_cast<const void*>(
      kActionRecordBase + static_cast<std::uint32_t>(action) *
                              kActionRecordStride);
}

std::uint32_t __fastcall unavailable_selection(
    void*, void*, std::uint8_t, std::uint8_t, std::uint8_t,
    std::uint8_t) noexcept {
  return 0xFFU;
}

std::uint32_t __cdecl unavailable_validation(
    std::uint8_t, std::uint8_t, std::uint8_t, std::uint32_t) noexcept {
  return 0U;
}

void __fastcall unavailable_method(void*, void*) noexcept {}

void __fastcall unavailable_refresh(void*, void*, std::uint32_t) noexcept {}

std::uint32_t __fastcall unavailable_visual(
    void*, void*, const void*, std::uint32_t, std::uint8_t) noexcept {
  return 0U;
}

std::uint32_t __fastcall unavailable_query(
    void*, void*, std::uint8_t) noexcept {
  return 0U;
}

std::uint32_t __fastcall unavailable_plain_query(void*, void*) noexcept {
  return 0U;
}

constexpr ActionSlotLayoutDependencies kDefaultDependencies = {
    &unavailable_selection,
    &unavailable_validation,
    &unavailable_refresh,
    &unavailable_visual,
    &unavailable_query,
    &unavailable_plain_query,
    &unavailable_query,
    &unavailable_method,
    &unavailable_method,
};

ActionSlotLayoutDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionSlotLayoutDependencies& action_slot_layout_dependencies() noexcept {
  return dependencies;
}

void reset_action_slot_layout_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_action_slot_layout(void* object, void*) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  auto& hooks = dependencies;

  bytes[0x0C] = static_cast<std::uint8_t>(hooks.select_action(
      reinterpret_cast<void*>(0x004B4250U), nullptr, bytes[0x01],
      bytes[0x2C9], 3U, bytes[0x00]));
  if (bytes[0x0C] == 0xFFU) return;

  if (hooks.validate_action(bytes[0x00], bytes[0x01], bytes[0x0C],
                            load_u32(object, 0x4A8U)) == 0U) {
    return;
  }

  hooks.refresh_action_candidates(object, nullptr, 1U);
  std::uint8_t index = 0U;
  while (bytes[0x0D + index] != 0xFFU) {
    const auto action = bytes[0x0D + index];
    bytes[0x0C] = action;
    const auto visual_available = hooks.initialize_candidate_visual(
        load_pointer(object, 0x08U),
        nullptr, action_record(action), 2U, bytes[0x00]);
    bytes[0x255U + index] =
        visual_available == 0U ? 0U : static_cast<std::uint8_t>(0xB8U);

    auto delay = hooks.compute_delay_score(object, nullptr, index);
    if (load_u32(object, 0x2D0U) < delay) {
      delay = hooks.compute_delay_score(object, nullptr, index);
    } else {
      delay = load_u32(object, 0x2D0U);
    }
    store_u32(object, 0x2D0U, delay);

    auto selection = hooks.compute_selection_score(object, nullptr);
    if (load_u32(object, 0x2D4U) < selection) {
      selection = hooks.compute_selection_score(object, nullptr);
    } else {
      selection = load_u32(object, 0x2D4U);
    }
    store_u32(object, 0x2D4U, selection);

    store_u32(object, 0x2D8U + static_cast<std::size_t>(index) * 4U,
              hooks.compute_candidate_score(object, nullptr, index));
    ++index;
  }

  hooks.prepare_visual_state(object, nullptr);
  hooks.prepare_sequence_state(object, nullptr);
  store_u32(object, 0x4ACU, 1U);
}

}  // namespace caocao::native
