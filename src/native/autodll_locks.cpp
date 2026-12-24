#include <caocao/native/autodll_locks.hpp>

namespace caocao::native {
namespace {

AutoDllLockState default_state{};

void __cdecl default_acquire_critical_section(std::uint32_t) noexcept {}

void __stdcall default_leave_critical_section(void*) noexcept {}

std::uint32_t __cdecl default_initialize_critical_section(
    void*, std::uint32_t) noexcept {
  return 1;
}

void __stdcall default_delete_critical_section(void*) noexcept {}

void __cdecl default_free_lock_storage(void*) noexcept {}

void __stdcall default_rtl_unwind(
    void*, void*, void*, void*) noexcept {}

const AutoDllLockDependencies kDefaultDependencies = {
    &default_state,
    &default_acquire_critical_section,
    &default_leave_critical_section,
    &default_initialize_critical_section,
    &default_delete_critical_section,
    &default_free_lock_storage,
    &default_rtl_unwind,
};

AutoDllLockDependencies dependencies = kDefaultDependencies;

}  // namespace

AutoDllLockDependencies& autodll_lock_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_lock_dependencies() noexcept {
  default_state.entries.fill(AutoDllLockTableEntry{});
  for (auto& storage : default_state.section_storage) storage.fill(0);
  dependencies = kDefaultDependencies;
}

void __cdecl acquire_autodll_lock(std::uint32_t index) noexcept {
  dependencies.acquire_critical_section(index);
}

void acquire_autodll_lock_8() noexcept {
  acquire_autodll_lock(8);
}

void __cdecl release_autodll_lock(std::uint32_t index) noexcept {
  dependencies.leave_critical_section(
      dependencies.state->entries[index].section);
}

std::uint32_t initialize_autodll_lock_table() noexcept {
  auto& state = *dependencies.state;
  std::size_t storage_index = 0;
  for (auto& entry : state.entries) {
    if (entry.flags != 1) continue;
    auto& storage = state.section_storage[storage_index++];
    entry.section = storage.data();
    if (dependencies.initialize_critical_section(entry.section, 0xFA0U) == 0) {
      entry.section = nullptr;
      return 0;
    }
  }
  return 1;
}

void destroy_autodll_lock_table() noexcept {
  auto& state = *dependencies.state;
  for (auto& entry : state.entries) {
    if (entry.section == nullptr || entry.flags == 1) continue;
    dependencies.delete_critical_section(entry.section);
    dependencies.free_lock_storage(entry.section);
    entry.section = nullptr;
  }
  for (auto& entry : state.entries) {
    if (entry.section == nullptr || entry.flags != 1) continue;
    dependencies.delete_critical_section(entry.section);
  }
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
