#include <caocao/native/action_dialog_record_insert.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::size_t kRecordOffset = 0x58U;
constexpr std::size_t kCurrentOffset = 0x54U;
constexpr std::size_t kRecordCount = 200U;
constexpr std::size_t kRecordStride = 8U;

std::uint32_t __fastcall locate_468448(
    void* receiver, void*, const std::uint8_t* source) noexcept {
  using Entry = std::uint32_t(__fastcall*)(
      void*, void*, const std::uint8_t*);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00468448U))(
      receiver, nullptr, source);
}

std::uint32_t __fastcall current_41c3c0(void* receiver, void*) noexcept {
  using Entry = std::uint32_t(__fastcall*)(void*, void*);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041C3C0U))(
      receiver, nullptr);
}

void __fastcall submit_463d83(
    void* receiver, void*, std::uint32_t current, void* record) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint32_t, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00463D83U))(
      receiver, nullptr, current, record);
}

constexpr ActionDialogRecordInsertDependencies kDefaultDependencies = {
    &locate_468448,
    &current_41c3c0,
    &submit_463d83,
};

ActionDialogRecordInsertDependencies dependencies = kDefaultDependencies;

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

std::uint8_t __fastcall insert_action_dialog_record_46ba91(
    void* receiver, void*, const std::uint8_t* source) noexcept {
  auto& hooks = dependencies;
  const auto index = static_cast<std::uint8_t>(
      hooks.locate_468448(receiver, nullptr, source));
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
    current = hooks.current_41c3c0(receiver, nullptr);
    store_value<std::uint32_t>(receiver, kCurrentOffset, current);
  }
  hooks.submit_463d83(
      receiver, nullptr, current & 0xffU, bytes + offset);
  store_value<std::uint32_t>(receiver, kCurrentOffset, 0xffffffffU);
  return index;
}

}  // namespace caocao::native
