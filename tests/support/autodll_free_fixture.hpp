#pragma once

#include <caocao/native/autodll_free.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllFreeVector {
  std::string name;
  std::uint32_t startup_mode;
  bool block_present;
  bool owner_present;
  std::string expected;
};

namespace autodll_free_test_support {

inline std::vector<AutoDllFreeVector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open AutoDLL free vectors");
  std::vector<AutoDllFreeVector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 5> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    vectors.push_back({
        fields[0],
        static_cast<std::uint32_t>(std::stoul(fields[1], nullptr, 16)),
        fields[2] == "present",
        fields[3] == "present",
        fields[4],
    });
  }
  return vectors;
}

namespace detail {

inline std::array<std::uint8_t, 1> block_storage{};
inline caocao::native::AutoDllRuntimeRecord owner_storage{};
inline std::string events;
inline bool owner_present = false;

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline void __cdecl enter_lock(std::uint32_t index) noexcept {
  events += "enter:" + hex32(index) + ';';
}

inline void __cdecl release_lock(std::uint32_t index) noexcept {
  events += "release:" + hex32(index) + ';';
}

inline caocao::native::AutoDllRuntimeRecord* __cdecl find_containing_record(
    std::uint32_t address) noexcept {
  const auto block_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(block_storage.data()));
  events += std::string("find:") +
            (address == block_address ? "block" : "other") + ':' +
            (owner_present ? "hit" : "miss") + ';';
  return owner_present ? &owner_storage : nullptr;
}

inline void __cdecl free_special_block(
    caocao::native::AutoDllRuntimeRecord* owner, void* block) noexcept {
  events += "free-special:" +
            std::string(owner == &owner_storage ? "owner" : "other") + ':' +
            (block == block_storage.data() ? "block" : "other") + ';';
}

inline std::uint32_t __stdcall heap_free(
    void* heap, std::uint32_t flags, void* block) noexcept {
  events += "heap-free:" + hex32(static_cast<std::uint32_t>(
                  reinterpret_cast<std::uintptr_t>(heap))) + ':' +
            hex32(flags) + ':' +
            (block == block_storage.data() ? "block" : "other") + ';';
  return 1U;
}

}  // namespace detail

inline std::string run(const AutoDllFreeVector& vector) {
  using namespace caocao::native;
  detail::events.clear();
  detail::owner_present = vector.owner_present;

  AutoDllRuntimeAllocatorState state{};
  state.startup_mode = vector.startup_mode;
  state.heap = reinterpret_cast<void*>(std::uintptr_t{0x3000U});
  AutoDllRuntimeAllocatorDependencies allocator{};
  allocator.state = &state;
  allocator.enter_lock = &detail::enter_lock;
  allocator.special_allocate = nullptr;
  allocator.heap_allocate = nullptr;
  allocator.release_lock = &detail::release_lock;

  reset_autodll_free_dependencies();
  auto& hooks = autodll_free_dependencies();
  hooks.allocator = &allocator;
  hooks.find_containing_record = &detail::find_containing_record;
  hooks.free_special_block = &detail::free_special_block;
  hooks.heap_free = &detail::heap_free;

  free_autodll_block(vector.block_present ? detail::block_storage.data()
                                          : nullptr);
  reset_autodll_free_dependencies();
  return vector.name + " events=" + detail::events;
}

}  // namespace autodll_free_test_support
