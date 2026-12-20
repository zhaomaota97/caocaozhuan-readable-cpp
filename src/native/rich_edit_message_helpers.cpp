#include <caocao/native/rich_edit_message_helpers.hpp>

#include <caocao/native/direct_sound.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kFixedSoundState = 0x004B69B0U;
constexpr std::uint32_t kChoiceArrayOffset = 0x18U;
constexpr std::uint32_t kWindowOffset = 0x10U;
constexpr std::uint32_t kNoBoldFormat = 0x00486C28U;
constexpr std::uint32_t kFirstFormat = 0x00486C38U;
constexpr std::uint32_t kSecondFormat = 0x00486C44U;
constexpr std::uint32_t kSetCharacterFormat = 0x1011U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void __fastcall system_play_forced_sound(
    void* sound_state, void* unused, std::int32_t sound) noexcept {
  play_direct_sound_forced_4746ad(
      static_cast<DirectSoundState*>(sound_state), unused, sound);
}

std::uint32_t __cdecl system_read_choice(
    const void* object, std::int32_t index) noexcept {
  const auto array_address = load_u32(object, kChoiceArrayOffset);
  const auto value_address = static_cast<std::uint32_t>(
      array_address + static_cast<std::uint32_t>(index) * 4U);
  std::uint32_t value = 0;
  std::memcpy(&value,
              reinterpret_cast<const void*>(
                  static_cast<std::uintptr_t>(value_address)),
              sizeof(value));
  return value;
}

std::int32_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::int32_t lparam) noexcept {
  return static_cast<std::int32_t>(::SendMessageA(
      static_cast<HWND>(window), message, wparam,
      static_cast<LPARAM>(lparam)));
}

constexpr RichEditMessageDependencies kDefaultDependencies = {
    &system_play_forced_sound,
    &system_read_choice,
    &system_send_message,
};

RichEditMessageDependencies dependencies = kDefaultDependencies;

void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

std::int32_t send_format(
    RichEditSendMessageEntry send, const void* object,
    std::uint32_t format, std::int32_t bias) noexcept {
  const auto window = load_u32(object, kWindowOffset);
  const auto result = send(address_pointer(window), kSetCharacterFormat, 0,
                           static_cast<std::int32_t>(format));
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(result) + static_cast<std::uint32_t>(bias));
}

}  // namespace

RichEditMessageDependencies& rich_edit_message_dependencies() noexcept {
  return dependencies;
}

void reset_rich_edit_message_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl update_fixed_rich_edit_bold_465392() noexcept {
  auto& hooks = rich_edit_message_dependencies();
  hooks.play_forced_sound(address_pointer(kFixedSoundState), nullptr, 0);
}

std::int32_t __fastcall rich_edit_choice_bias_465453(
    const void* object, void*, std::int32_t index) noexcept {
  auto& hooks = rich_edit_message_dependencies();
  switch (hooks.read_choice(object, index)) {
    case 0: return send_format(hooks.send_message, object, kNoBoldFormat,
                               static_cast<std::int32_t>(0x16U));
    case 1: return send_format(hooks.send_message, object, kFirstFormat, 0xC);
    case 2: return send_format(hooks.send_message, object, kSecondFormat, 0xC);
    default: return 0;
  }
}

}  // namespace caocao::native
