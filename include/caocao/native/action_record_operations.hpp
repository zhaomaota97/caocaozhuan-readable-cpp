#pragma once

#include <cstdint>

namespace caocao::native {

using RecordOperationMaskEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept;
using RecordOperationScoreEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using RecordOperationLimit500Entry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using RecordOperationRecordScoreEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using RecordOperationLimitScoreEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t class_code) noexcept;
using RecordOperationByteMathEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using RecordOperationSaturatingSumEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept;
struct ActionRecordOperationDependencies {
  RecordOperationRecordScoreEntry record_class_byte;
  RecordOperationSaturatingSumEntry saturating_sum;
  RecordOperationLimitScoreEntry record_score;
  RecordOperationScoreEntry score_limit;
  RecordOperationRecordScoreEntry record_score_40727b;
  RecordOperationMaskEntry test_mask;
  RecordOperationByteMathEntry saturating_subtract;
  RecordOperationLimit500Entry score_limit_500;
};

ActionRecordOperationDependencies&
action_record_operation_dependencies() noexcept;
void reset_action_record_operation_dependencies() noexcept;

// Native function 0x0040727B. Add the class-table first byte to action-record
// score class 7, saturating at 0xFF.
std::uint8_t __fastcall action_record_score_40727b(
    const void* record, void* unused_edx) noexcept;

// Native function 0x0043F6CD. Store the smaller of the class-five score limit
// and the caller-supplied unsigned limit at object offset 0x10.
void __fastcall action_record_apply_score_cap_500_43f6cd(
    std::uint32_t* object, void* unused_edx, std::uint32_t limit) noexcept;

// Native function 0x0043F70E. Store the smaller of the class-six score limit
// and the caller-supplied unsigned limit at object offset 0x14.
void __fastcall action_record_apply_score_cap_43f70e(
    std::uint32_t* object, void* unused_edx, std::uint32_t limit) noexcept;

// Native function 0x0043F74F. Return zero when object flag bit 2 is set;
// otherwise adjust the record score by object state byte 0x1D.
std::uint8_t __fastcall action_record_adjusted_score_43f74f(
    const std::uint32_t* object) noexcept;

}  // namespace caocao::native
