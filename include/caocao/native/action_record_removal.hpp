#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRecordRemovalGetterEntry =
    std::uint8_t (*)(const void* object, std::uint32_t action) noexcept;
using ActionRecordRemovalScanEntry =
    std::uint8_t (*)(void* controller, const std::uint8_t* fields) noexcept;
using ActionRecordRemovalStoreEntry = void (*)(
    void* object, std::uint32_t action, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;

struct ActionRecordRemovalDependencies {
  ActionRecordRemovalGetterEntry get_first_4065f0;
  ActionRecordRemovalGetterEntry get_second_4095e0;
  ActionRecordRemovalGetterEntry get_third_409680;
  ActionRecordRemovalScanEntry scan_controller_vtable58;
  ActionRecordRemovalStoreEntry store_407d78;
};

ActionRecordRemovalDependencies&
action_record_removal_dependencies() noexcept;
void reset_action_record_removal_dependencies() noexcept;

// Native function 0x00468CDC. Remove an action when its first indexed byte is
// not 0xFF and the controller's vtable+0x58 scan returns at most 199. The scan
// receives a four-byte stack block whose first, third and fourth bytes are the
// three indexed getters; the second byte retains the original stack contents.
std::uint32_t __fastcall remove_action_record_468cdc(
    void* receiver, void*, std::uint32_t action) noexcept;

}  // namespace caocao::native
