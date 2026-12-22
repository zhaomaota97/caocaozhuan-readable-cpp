#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitRecordLookupEntry = const std::uint8_t* (__cdecl*)(
    std::uint8_t unit_index) noexcept;
using ActionUnitRecordPredicateEntry = std::uint8_t (__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionUnitRecordByteEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitRecordIdentityEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitRecordCoordinatesEntry = const std::uint8_t* (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitRecordCopyEntry = std::uint8_t* (__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using ActionUnitRecordQueueEntry = void (__fastcall*)(
    void* queue, void* unused_edx, std::uint32_t identity,
    std::uint32_t x, std::uint32_t y) noexcept;
using ActionUnitRecordDrainEntry = void (__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionUnitRecordActionStateEntry = std::uint8_t (__fastcall*)(
    const std::uint8_t* action_record, void* unused_edx) noexcept;
using ActionUnitRecordInitializeEntry = std::uintptr_t (__cdecl*)(
    const void* object) noexcept;

struct ActionUnitRecordDependencies {
  ActionUnitRecordInitializeEntry initialize_pair;
  ActionUnitRecordLookupEntry unit_record;
  ActionUnitRecordPredicateEntry suppressed;
  ActionUnitRecordByteEntry unit_state;
  ActionUnitRecordIdentityEntry unit_identity;
  ActionUnitRecordCoordinatesEntry unit_coordinates;
  ActionUnitRecordCopyEntry copy_coordinates;
  ActionUnitRecordQueueEntry queue_notification;
  ActionUnitRecordDrainEntry drain_notifications;
  ActionUnitRecordPredicateEntry record_is_below_23;
  ActionUnitRecordActionStateEntry action_record_state;
};

ActionUnitRecordDependencies& action_unit_record_dependencies() noexcept;
void reset_action_unit_record_dependencies() noexcept;

// Native function 0x0045B5FE. For a configured, available unit whose action
// suppression gate is clear, queue the unit identity and packed map position,
// then service the notification queue. The unit index is truncated to one byte.
void __fastcall queue_unit_action_notification(
    void* receiver, void* unused_edx, std::uint32_t unit_index) noexcept;

// Native function 0x0045B700. Copy a 0x24-byte action-unit record in native
// store order. The status at +0x0E is selected after the first ten fields are
// copied, using the destination's own +4 class predicate and leading action
// identity. Return the destination pointer.
void* __fastcall copy_action_unit_record(
    void* destination, void* unused_edx, const void* source) noexcept;

}  // namespace caocao::native
