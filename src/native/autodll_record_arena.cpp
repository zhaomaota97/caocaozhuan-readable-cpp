#include <caocao/native/autodll_record_arena.hpp>

namespace caocao::native {
namespace {

AutoDllRecordArenaState default_state{};
AutoDllRecordArenaDependencies dependencies{&default_state, nullptr, nullptr};

}  // namespace

AutoDllRecordArenaDependencies&
autodll_record_arena_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_record_arena_dependencies() noexcept {
  default_state = {};
  dependencies = {&default_state, nullptr, nullptr};
}

std::uint32_t __cdecl initialize_autodll_record_arena(
    std::uint32_t allocation_limit) noexcept {
  auto& state = *dependencies.state;
  state.allocation = dependencies.heap_allocate(dependencies.heap, 0, 0x140);
  if (state.allocation == nullptr) return 0;
  state.first_group = nullptr;
  state.region_count = 0;
  state.current_group = state.allocation;
  state.region_size = allocation_limit;
  state.group_capacity = 0x10;
  return 1;
}

}  // namespace caocao::native
