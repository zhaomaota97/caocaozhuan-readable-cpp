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
using ActionRecordRemovalResolveEntry = const std::uint8_t* (__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;
using ActionRecordRemovalValidateEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, const std::uint8_t* record) noexcept;
using ActionRecordRemovalCommitEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, const std::uint8_t* record) noexcept;

struct ActionRecordRemovalDependencies {
  ActionRecordRemovalGetterEntry get_first_4065f0;
  ActionRecordRemovalGetterEntry get_second_4095e0;
  ActionRecordRemovalGetterEntry get_third_409680;
  ActionRecordRemovalScanEntry scan_controller_vtable58;
  ActionRecordRemovalStoreEntry store_407d78;
  ActionRecordRemovalResolveEntry resolve_463f9c;
  ActionRecordRemovalValidateEntry validate_4684cc;
  ActionRecordRemovalCommitEntry commit_468d7e;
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

// Native function 0x00468834. Reject negative indices immediately; otherwise
// resolve the selected action record, run the 0x004684CC validation, and only
// after success load the receiver's +0x50 controller and submit the record
// through 0x00468D7E.
void __fastcall submit_action_record_468834(
    void* receiver, void*, std::int32_t index) noexcept;

}  // namespace caocao::native
