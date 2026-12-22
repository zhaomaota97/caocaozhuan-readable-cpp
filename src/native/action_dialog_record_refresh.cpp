#include <caocao/native/action_dialog_record_refresh.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::size_t kHolderOffset = 0x50U;
constexpr std::size_t kRecordOffset = 0x58U;
constexpr std::size_t kRecordCount = 200U;
constexpr std::size_t kRecordStride = 8U;
constexpr std::size_t kValueOffset = 4U;

std::uint32_t __fastcall field_action_dialog_record_refresh_dependencies(
    const void* holder, void*) noexcept {
  using Entry = std::uint32_t(__fastcall*)(const void*, void*);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00472F30U))(
      holder, nullptr);
}

std::uint32_t __fastcall predicate_action_dialog_record_refresh_dependencies(
    void* controller, void*, std::uint32_t action) noexcept {
  using Entry = std::uint32_t(__fastcall*)(void*, void*, std::uint32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00407907U))(
      controller, nullptr, action);
}

void __fastcall refresh_action_dialog_record_refresh_dependencies(void* receiver, void*) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0046403FU))(
      receiver, nullptr);
}

constexpr ActionDialogRecordRefreshDependencies kDefaultDependencies = {
    &field_action_dialog_record_refresh_dependencies,
    &predicate_action_dialog_record_refresh_dependencies,
    &refresh_action_dialog_record_refresh_dependencies,
};

ActionDialogRecordRefreshDependencies dependencies = kDefaultDependencies;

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

ActionDialogRecordRefreshDependencies&
action_dialog_record_refresh_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_record_refresh_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall refresh_action_dialog_records(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  const auto holder = load_value<const void*>(receiver, kHolderOffset);
  auto* const controller = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      hooks.field_action_dialog_record_refresh_dependencies(holder, nullptr)));
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  for (std::int32_t index = 0; index < static_cast<std::int32_t>(kRecordCount);
       ++index) {
    const auto offset = kRecordOffset +
        static_cast<std::size_t>(index) * kRecordStride;
    const auto action = static_cast<std::uint32_t>(bytes[offset]);
    if (action != 0xffU) {
      store_value<std::uint32_t>(
          receiver, offset + kValueOffset,
          hooks.predicate_action_dialog_record_refresh_dependencies(controller, nullptr, action));
    }
  }
  hooks.refresh_action_dialog_record_refresh_dependencies(receiver, nullptr);
}

}  // namespace caocao::native
