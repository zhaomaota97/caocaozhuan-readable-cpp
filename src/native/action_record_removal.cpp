#include <caocao/native/action_record_removal.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_record_commit.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint8_t default_first(const void* object, std::uint32_t action) noexcept {
  return record_triple_2e(static_cast<const std::uint8_t*>(object), action);
}

std::uint8_t default_second(const void* object, std::uint32_t action) noexcept {
  return record_triple_2f(static_cast<const std::uint8_t*>(object), action);
}

std::uint8_t default_third(const void* object, std::uint32_t action) noexcept {
  return record_triple_30(static_cast<const std::uint8_t*>(object), action);
}

std::uint8_t default_scan(
    void* controller, const std::uint8_t* fields) noexcept {
  void* const* const vtable = *reinterpret_cast<void* const* const*>(controller);
  const auto slot = reinterpret_cast<std::uintptr_t>(vtable) + 0x58U;
  using Entry = std::uint8_t(__fastcall*)(
      void*, void*, const std::uint8_t*);
  const auto target = *reinterpret_cast<const std::uintptr_t*>(slot);
  return reinterpret_cast<Entry>(target)(controller, nullptr, fields);
}

void default_store(
    void* object, std::uint32_t action, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  store_indexed_triplet_407d78(object, action, first, second, third);
}

const std::uint8_t* __fastcall default_resolve(
    void* receiver, void*, std::int32_t index) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(
          query_action_identity_463f9c(receiver, nullptr, index)));
}

std::uint32_t __fastcall default_validate(
    void*, void*, const std::uint8_t*) noexcept {
  // 0x004684CC is not yet reconstructed. Its caller is still independently
  // differential-tested through this dependency seam.
  return 0U;
}

std::uint32_t __fastcall default_commit(
    void* receiver, void*, const std::uint8_t* record) noexcept {
  return commit_action_record_468d7e(receiver, nullptr, record);
}

constexpr ActionRecordRemovalDependencies kDefaultDependencies = {
    &default_first,
    &default_second,
    &default_third,
    &default_scan,
    &default_store,
    &default_resolve,
    &default_validate,
    &default_commit,
};

ActionRecordRemovalDependencies dependencies = kDefaultDependencies;

std::uintptr_t read_pointer(const std::uint8_t* object,
                            std::uint32_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, object + offset, sizeof(value));
  return value;
}

}  // namespace

ActionRecordRemovalDependencies&
action_record_removal_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_removal_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall remove_action_record_468cdc(
    void* receiver, void*, std::uint32_t action) noexcept {
  auto& hooks = action_record_removal_dependencies();
  const auto* const bytes = static_cast<const std::uint8_t*>(receiver);
  auto* const source = reinterpret_cast<void*>(read_pointer(bytes, 0x20));
  auto* const controller = reinterpret_cast<void*>(read_pointer(bytes, 0x24));
  if (hooks.get_first_4065f0(source, action) != 0xFFU) {
    struct ScanFields {
      std::uint8_t first;
      std::uint8_t reserved;
      std::uint8_t second;
      std::uint8_t third;
    } fields;
    fields.first = hooks.get_first_4065f0(source, action);
    fields.second = hooks.get_second_4095e0(source, action);
    fields.third = hooks.get_third_409680(source, action);
    if (hooks.scan_controller_vtable58(controller,
                                       reinterpret_cast<const std::uint8_t*>(
                                           &fields)) > 199U) {
      return 0U;
    }
    hooks.store_407d78(source, action, 0xFFU, 0U, 0U);
  }
  return 1U;
}

void __fastcall submit_action_record_468834(
    void* receiver, void*, std::int32_t index) noexcept {
  if (index < 0) return;
  auto& hooks = action_record_removal_dependencies();
  const auto* const record = hooks.resolve_463f9c(receiver, nullptr, index);
  if (hooks.validate_4684cc(receiver, nullptr, record) == 0U) return;
  auto* const controller = reinterpret_cast<void*>(read_pointer(
      static_cast<const std::uint8_t*>(receiver), 0x50));
  (void)hooks.commit_468d7e(controller, nullptr, record);
}

}  // namespace caocao::native
