#include <caocao/native/autodll_record_arena.hpp>

namespace caocao::native {
namespace {

AutoDllRecordArenaState default_state{};
AutoDllRecordArenaDependencies dependencies{&default_state, nullptr};

}  // namespace

AutoDllRecordArenaDependencies&
autodll_record_arena_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_record_arena_dependencies() noexcept {
  default_state = {};
  dependencies = {&default_state, nullptr};
}

std::uint32_t __cdecl initialize_autodll_record_arena(
    std::uint32_t allocation_limit) noexcept {
  auto& state = *dependencies.state;
  state.records = dependencies.heap_allocate(state.heap, 0, 0x140);
  if (state.records == nullptr) return 0;
  state.field_0 = 0;
  state.record_count = 0;
  state.allocation_mirror = state.records;
  state.allocation_limit = allocation_limit;
  state.record_stride = 0x10;
  return 1;
}

}  // namespace caocao::native
