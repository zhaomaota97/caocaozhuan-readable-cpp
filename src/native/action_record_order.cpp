#include <caocao/native/action_record_order.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstddef>

namespace caocao::native {
namespace {

constexpr std::size_t kOrderCount = 0x19U;
constexpr std::size_t kRecordStride = 0x48U;
constexpr std::size_t kRankOffset = 0x27U;
constexpr std::uintptr_t kNativeOrder = 0x004B2B30U;
constexpr std::uintptr_t kNativeStartSentinel = 0x004B2B28U;
constexpr std::uintptr_t kNativeEndSentinel = 0x004B2B94U;

std::array<std::uint32_t, kOrderCount> order_storage{};
std::uint32_t start_sentinel_storage = 0U;
std::uint32_t end_sentinel_storage = 0U;
ActionRecordOrderDependencies dependencies{nullptr, nullptr, nullptr, nullptr};

ActionRecordOrderDependencies& resolved_dependencies() noexcept {
  if (dependencies.records == nullptr) {
    dependencies.records = differential_action_record(0U);
  }
  if (dependencies.order == nullptr) {
    dependencies.order = native_image_is_mapped()
                             ? reinterpret_cast<std::uint32_t*>(kNativeOrder)
                             : order_storage.data();
  }
  if (dependencies.start_sentinel == nullptr) {
    dependencies.start_sentinel =
        native_image_is_mapped()
            ? reinterpret_cast<std::uint32_t*>(kNativeStartSentinel)
            : &start_sentinel_storage;
  }
  if (dependencies.end_sentinel == nullptr) {
    dependencies.end_sentinel =
        native_image_is_mapped()
            ? reinterpret_cast<std::uint32_t*>(kNativeEndSentinel)
            : &end_sentinel_storage;
  }
  return dependencies;
}

}  // namespace

ActionRecordOrderDependencies&
action_record_order_dependencies() noexcept {
  return resolved_dependencies();
}

void reset_action_record_order_dependencies() noexcept {
  order_storage.fill(0U);
  start_sentinel_storage = 0U;
  end_sentinel_storage = 0U;
  dependencies = {nullptr, nullptr, nullptr, nullptr};
}

void sort_action_record_order() noexcept {
  auto& hooks = resolved_dependencies();
  *hooks.start_sentinel = 0U;
  for (std::uint32_t index = 0U; index < kOrderCount; ++index) {
    hooks.order[index] = index + 1U;
  }
  for (std::uint32_t pass = 0U; pass < kOrderCount; ++pass) {
    for (std::uint32_t index = 0U; index + 1U < kOrderCount; ++index) {
      const auto first_index = hooks.order[index];
      const auto second_index = hooks.order[index + 1U];
      const auto first_rank = field_u8_sort_action_record_order(
          hooks.records + first_index * kRecordStride);
      const auto second_rank = field_u8_sort_action_record_order(
          hooks.records + second_index * kRecordStride);
      if (first_rank < second_rank) {
        hooks.order[index] = second_index;
        hooks.order[index + 1U] = first_index;
      }
    }
  }
  *hooks.end_sentinel = 0U;
}

}  // namespace caocao::native
