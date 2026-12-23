#include <caocao/native/unit_order_sort.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecordTable = 0x004B2C50U;
constexpr std::size_t kUnitRecordStride = 0x24U;
constexpr std::size_t kOrderOffset = 0x0cU;
constexpr std::size_t kAuxiliaryOffset = 0x254U;
constexpr std::size_t kFirstWordArray = 0x80U;
constexpr std::size_t kSecondWordArray = 0x2d4U;

std::uintptr_t __fastcall default_initialize_coordinate(
    const void* coordinate, void*) noexcept {
  return pointer_self(coordinate);
}

std::uint8_t* __fastcall default_copy_coordinate(
    void* destination, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(static_cast<std::uint8_t*>(destination), source);
}

std::uint8_t* __fastcall default_record_position(
    void* record, void*) noexcept {
  return static_cast<std::uint8_t*>(record) + 0x06U;
}

constexpr UnitOrderSortDependencies kDefaultDependencies = {
    &default_initialize_coordinate,
    &default_copy_coordinate,
    &default_record_position,
};

UnitOrderSortDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(void* receiver, std::size_t offset) noexcept {
  return *reinterpret_cast<const std::uint32_t*>(
      static_cast<const std::uint8_t*>(receiver) + offset);
}

void store_u32(void* receiver, std::size_t offset,
               std::uint32_t value) noexcept {
  *reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(receiver) + offset) = value;
}

}  // namespace

UnitOrderSortDependencies& unit_order_sort_dependencies() noexcept {
  return dependencies;
}

void reset_unit_order_sort_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall sort_unit_order_by_position(
    void* receiver, void* unused_edx) noexcept {
  sort_unit_order_by_position_with_hooks(receiver, unused_edx, dependencies);
}

void __fastcall sort_unit_order_by_position_with_hooks(
    void* receiver, void* unused_edx,
    const UnitOrderSortDependencies& hooks) noexcept {
  (void)unused_edx;
  std::array<std::uint8_t, 2> left;
  std::array<std::uint8_t, 2> right;
  (void)hooks.initialize_coordinate(left.data(), nullptr);
  (void)hooks.initialize_coordinate(right.data(), nullptr);

  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  for (std::size_t outer = 1U;; ++outer) {
    if (bytes[kOrderOffset + outer + 1U] == 0xffU) return;

    for (std::size_t inner = outer; inner > 0U; --inner) {
      auto* const left_record = reinterpret_cast<void*>(
          kUnitRecordTable +
          static_cast<std::uintptr_t>(bytes[kOrderOffset + inner]) *
              kUnitRecordStride);
      auto* const right_record = reinterpret_cast<void*>(
          kUnitRecordTable +
          static_cast<std::uintptr_t>(bytes[kOrderOffset + inner + 1U]) *
              kUnitRecordStride);
      (void)hooks.copy_coordinate(
          left.data(), nullptr, hooks.record_position(left_record, nullptr));
      (void)hooks.copy_coordinate(
          right.data(), nullptr, hooks.record_position(right_record, nullptr));

      if (left[1] < right[1]) break;
      if (left[1] == right[1] && left[0] <= right[0]) break;

      std::swap(
          bytes[kOrderOffset + inner],
          bytes[kOrderOffset + inner + 1U]);
      std::swap(
          bytes[kAuxiliaryOffset + inner],
          bytes[kAuxiliaryOffset + inner + 1U]);

      const auto first = load_u32(
          receiver, kFirstWordArray + inner * sizeof(std::uint32_t));
      store_u32(
          receiver, kFirstWordArray + inner * sizeof(std::uint32_t),
          load_u32(receiver, kFirstWordArray +
                                (inner + 1U) * sizeof(std::uint32_t)));
      store_u32(
          receiver, kFirstWordArray +
                        (inner + 1U) * sizeof(std::uint32_t),
          first);

      const auto second = load_u32(
          receiver, kSecondWordArray + inner * sizeof(std::uint32_t));
      store_u32(
          receiver, kSecondWordArray + inner * sizeof(std::uint32_t),
          load_u32(receiver, kSecondWordArray +
                                (inner + 1U) * sizeof(std::uint32_t)));
      store_u32(
          receiver, kSecondWordArray +
                        (inner + 1U) * sizeof(std::uint32_t),
          second);
    }
  }
}

}  // namespace caocao::native
