#include <caocao/native/autodll_locks.hpp>

namespace caocao::native {
namespace {

AutoDllLockState default_state{};

void __stdcall default_leave_critical_section(void*) noexcept {}

void __stdcall default_rtl_unwind(
    void*, void*, void*, void*) noexcept {}

const AutoDllLockDependencies kDefaultDependencies = {
    &default_state,
    &default_leave_critical_section,
    &default_rtl_unwind,
};

AutoDllLockDependencies dependencies = kDefaultDependencies;

}  // namespace

AutoDllLockDependencies& autodll_lock_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_lock_dependencies() noexcept {
  default_state.entries.fill(AutoDllLockTableEntry{});
  dependencies = kDefaultDependencies;
}

void __cdecl release_autodll_lock(std::uint32_t index) noexcept {
  dependencies.leave_critical_section(
      dependencies.state->entries[index].section);
}

void release_autodll_lock_8() noexcept {
  release_autodll_lock(8);
}

void release_autodll_lock_13() noexcept {
  release_autodll_lock(13);
}

void release_autodll_lock_12() noexcept {
  release_autodll_lock(12);
}

void release_autodll_lock_4_variant_a() noexcept {
  release_autodll_lock(4);
}

void release_autodll_lock_4_variant_b() noexcept {
  release_autodll_lock(4);
}

void release_autodll_lock_10() noexcept {
  release_autodll_lock(10);
}

void release_autodll_lock_8_variant_b() noexcept {
  release_autodll_lock(8);
}

void release_autodll_lock_12_variant_b() noexcept {
  release_autodll_lock(12);
}

void release_autodll_lock_13_variant_b() noexcept {
  release_autodll_lock(13);
}

void release_autodll_lock_4_variant_c() noexcept {
  release_autodll_lock(4);
}

void release_autodll_lock_4_variant_d() noexcept {
  release_autodll_lock(4);
}

void release_autodll_lock_4_variant_e() noexcept {
  release_autodll_lock(4);
}

void __cdecl autodll_dummy_export() noexcept {}

void __stdcall autodll_rtl_unwind(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept {
  if (dependencies.rtl_unwind != nullptr) {
    dependencies.rtl_unwind(target_frame, target_ip, exception_record,
                             return_value);
  }
}

}  // namespace caocao::native
