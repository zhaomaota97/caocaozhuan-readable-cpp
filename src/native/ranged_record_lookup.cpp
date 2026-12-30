#include <caocao/native/ranged_record_lookup.hpp>

#include <caocao/native/runtime_primitives.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

void __cdecl default_invalid_parameter() noexcept {
  (void)abort_main_runtime();
}

InvalidParameterEntry invalid_parameter_entry = &default_invalid_parameter;

RangedRecord* record_at(
    RangedRecord* records, std::int32_t index) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(records) +
      static_cast<std::uint32_t>(index) * 0x14U;
  return reinterpret_cast<RangedRecord*>(address);
}

}  // namespace

InvalidParameterEntry& invalid_parameter_dependencies() noexcept {
  return invalid_parameter_entry;
}

void reset_invalid_parameter_dependencies() noexcept {
  invalid_parameter_entry = &default_invalid_parameter;
}

RangedRecord* __cdecl find_ranged_record(
    RangedRecordTable* table, std::int32_t remaining, std::int32_t value,
    std::int32_t* first_index, std::int32_t* boundary) noexcept {
  std::int32_t index = static_cast<std::int32_t>(table->count);
  std::int32_t previous_boundary = index;
  std::int32_t previous_index = index;

  if (remaining >= 0) {
    do {
      if (index == -1) {
        invalid_parameter_dependencies()();
      }
      --index;
      const RangedRecord* const record = record_at(table->records, index);
      if (record->lower < value && value <= record->upper) {
        previous_boundary = previous_index;
        --remaining;
        previous_index = index;
      }
    } while (remaining >= 0);
  }

  ++index;
  *first_index = index;
  *boundary = previous_boundary;
  if (static_cast<std::uint32_t>(previous_boundary) >
          static_cast<std::uint32_t>(table->count) ||
      static_cast<std::uint32_t>(index) >
          static_cast<std::uint32_t>(previous_boundary)) {
    invalid_parameter_dependencies()();
  }
  return record_at(table->records, index);
}

}  // namespace caocao::native
