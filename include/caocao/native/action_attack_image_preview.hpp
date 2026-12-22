#pragma once

#include <cstdint>

namespace caocao::native {

using ActionAttackIconEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t selector) noexcept;
using ActionAttackStateEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionAttackLookupEntry = std::uint32_t(__fastcall*)(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using ActionAttackResourceConstructEntry = void*(__fastcall*)(
    void* resource, void* unused_edx) noexcept;
using ActionAttackResourceOpenEntry = bool(__fastcall*)(
    void* resource, void* unused_edx, const char* path) noexcept;
using ActionAttackResourceDecodeEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    void* output) noexcept;
using ActionAttackResourceResultEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx) noexcept;
using ActionAttackReverseEntry = void(__cdecl*)(
    std::uint16_t width, std::int32_t rows,
    std::uintptr_t source, std::uintptr_t destination) noexcept;
using ActionAttackCopyEntry = void(__cdecl*)(
    void* destination, const void* source, std::uint32_t size) noexcept;

struct ActionAttackImagePreviewDependencies {
  ActionAttackIconEntry action_icon_43fc48;
  ActionAttackStateEntry state_43e320;
  ActionAttackLookupEntry lookup_container_47fa40;
  ActionAttackResourceConstructEntry construct_resource_4032b0;
  ActionAttackResourceOpenEntry open_resource_41fb35;
  ActionAttackResourceDecodeEntry decode_resource_41fc89;
  ActionAttackResourceResultEntry close_resource_4192c5;
  ActionAttackReverseEntry reverse_rows_41ee53;
  ActionAttackCopyEntry copy_47fcfd;
  ActionAttackResourceResultEntry destroy_resource_4032d0;
  const char* unit_attack_path;
};

ActionAttackImagePreviewDependencies&
action_attack_image_preview_dependencies() noexcept;
void reset_action_attack_image_preview_dependencies() noexcept;

// Native function 0x00403B8F. Decode the selected UNIT_ATK.E5 icon, then copy
// or row-reverse the fixed attack image region selected by record byte +0xF.
void __fastcall preview_action_attack_image_403b8f(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
