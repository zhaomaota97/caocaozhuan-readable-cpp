#include <caocao/native/action_dialog_record_insert.hpp>

#include <caocao/native/campaign_transition_followup_actions.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_dialog_dispatch.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::size_t kRecordOffset = 0x58U;
constexpr std::size_t kCurrentOffset = 0x54U;
constexpr std::size_t kRecordCount = 200U;
constexpr std::size_t kRecordStride = 8U;
constexpr std::size_t kWindowOffset = 0x0CU;
constexpr std::uintptr_t kRequestTable = 0x004B0770U;
constexpr std::uintptr_t kUnitRecordBase = 0x004AEB68U;
constexpr std::uint32_t kUnitRecordStride = 0x28U;
constexpr std::uintptr_t kNoticeText = 0x0048E708U;

std::uint32_t __fastcall current_action_dialog_record_insert_dependencies(void* receiver, void*) noexcept {
  using Entry = std::uint32_t(__fastcall*)(void*, void*);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041C3C0U))(
      receiver, nullptr);
}

void __fastcall submit(
    void* receiver, void*, std::uint32_t current, void* record) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint32_t, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00463D83U))(
      receiver, nullptr, current, record);
}

std::uint8_t __fastcall default_count_entries(
    const void* table, void*) noexcept {
  return count_non_ff_entries(table);
}

std::uint8_t __fastcall default_insert_request(
    void* table, void*, std::uint8_t class_index, std::uint8_t selection_x,
    std::uint8_t selection_y) noexcept {
  return insert_campaign_transition_request(
      table, nullptr, class_index, selection_x, selection_y);
}

std::uint32_t __fastcall default_state_half(
    const void* table, void*) noexcept {
  return unsigned_byte_half(table);
}

std::uint32_t __fastcall default_record_identity(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

std::uint32_t __cdecl default_dispatch_dialog(
    void* window, std::uint32_t identity, const std::uint16_t* text,
    std::int32_t mode) noexcept {
  return dispatch_text_dialog(window, identity, text, mode);
}

constexpr ActionDialogRecordInsertDependencies kDefaultDependencies = {
    &locate_action_record_slot,
    &current_action_dialog_record_insert_dependencies,
    &submit,
};

constexpr ActionDialogSlotLocateDependencies kDefaultSlotDependencies = {
    &default_count_entries,
    &default_insert_request,
    &default_state_half,
    &default_record_identity,
    &default_dispatch_dialog,
};

ActionDialogRecordInsertDependencies dependencies = kDefaultDependencies;
ActionDialogSlotLocateDependencies slot_dependencies =
    kDefaultSlotDependencies;

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  for (std::size_t index = 0; index < sizeof(T); ++index) {
    reinterpret_cast<std::uint8_t*>(&value)[index] = bytes[offset + index];
  }
  return value;
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  for (std::size_t index = 0; index < sizeof(T); ++index) {
    bytes[offset + index] = reinterpret_cast<const std::uint8_t*>(&value)[index];
  }
}

}  // namespace

ActionDialogRecordInsertDependencies&
action_dialog_record_insert_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_record_insert_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ActionDialogSlotLocateDependencies&
action_dialog_slot_locate_dependencies() noexcept {
  return slot_dependencies;
}

void reset_action_dialog_slot_locate_dependencies() noexcept {
  slot_dependencies = kDefaultSlotDependencies;
}

std::uint8_t __fastcall locate_action_record_slot(
    void* receiver, void*, const std::uint8_t* source) noexcept {
  auto& hooks = slot_dependencies;
  const auto* const table = reinterpret_cast<const void*>(kRequestTable);
  if (hooks.count_entries(table, nullptr) < kRecordCount) {
    return hooks.insert_request(
        const_cast<void*>(table), nullptr, source[0], source[2], source[3]);
  }

  const auto unit_index = static_cast<std::uint8_t>(
      hooks.state_half(table, nullptr));
  const auto* const unit_record = reinterpret_cast<const void*>(
      kUnitRecordBase + static_cast<std::uint32_t>(unit_index) *
          kUnitRecordStride);
  const auto identity = hooks.record_identity(unit_record, nullptr);
  (void)hooks.dispatch_dialog(
      load_value<void*>(receiver, kWindowOffset), identity,
      reinterpret_cast<const std::uint16_t*>(kNoticeText), 0);
  return static_cast<std::uint8_t>(kRecordCount);
}

std::uint8_t __fastcall insert_action_dialog_record(
    void* receiver, void*, const std::uint8_t* source) noexcept {
  auto& hooks = dependencies;
  const auto index = static_cast<std::uint8_t>(
      hooks.locate_action_record_slot(receiver, nullptr, source));
  if (index >= kRecordCount) return index;

  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const auto offset = kRecordOffset +
      static_cast<std::size_t>(index) * kRecordStride;
  bytes[offset] = source[0];
  bytes[offset + 1U] = index;
  bytes[offset + 2U] = source[2];
  bytes[offset + 3U] = source[3];
  store_value<std::uint32_t>(receiver, offset + 4U, 1U);

  auto current = load_value<std::uint32_t>(receiver, kCurrentOffset);
  if (current == 0xffffffffU) {
    current = hooks.current_action_dialog_record_insert_dependencies(receiver, nullptr);
    store_value<std::uint32_t>(receiver, kCurrentOffset, current);
  }
  hooks.submit(
      receiver, nullptr, current & 0xffU, bytes + offset);
  store_value<std::uint32_t>(receiver, kCurrentOffset, 0xffffffffU);
  return index;
}

}  // namespace caocao::native
