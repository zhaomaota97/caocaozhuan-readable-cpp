#include <caocao/native/action_record_refresh.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

void __fastcall reset_465392(void* receiver, void*) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00465392U))(
      receiver, nullptr);
}

void* __fastcall select_463f9c(
    void* receiver, void*, std::int32_t index) noexcept {
  using Entry = void*(__fastcall*)(void*, void*, std::int32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00463F9CU))(
      receiver, nullptr, index);
}

void __fastcall apply_4688eb(
    void* receiver, void*, void* record) noexcept {
  using Entry = void(__fastcall*)(void*, void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x004688EBU))(
      receiver, nullptr, record);
}

constexpr ActionRecordRefreshDependencies kDefaultDependencies = {
    &reset_465392,
    &select_463f9c,
    &apply_4688eb,
};

ActionRecordRefreshDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRecordRefreshDependencies& action_record_refresh_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_refresh_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall action_record_refresh_468bd1(
    void* receiver, void*,
    std::int32_t index) noexcept {
  if (index < 0) return;
  auto& hooks = action_record_refresh_dependencies();
  hooks.reset_465392(receiver, nullptr);
  void* const record = hooks.select_463f9c(receiver, nullptr, index);
  hooks.apply_4688eb(receiver, nullptr, record);
}

}  // namespace caocao::native
