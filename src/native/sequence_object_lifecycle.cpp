#include <caocao/native/sequence_object_lifecycle.hpp>

#include <caocao/native/native_object.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kSequenceStorageVtable = 0x00486610U;
constexpr std::uint32_t kSequenceStorageBaseVtable = 0x00486628U;
constexpr std::size_t kSequenceRecordBase = 0x2044U;
constexpr std::size_t kSequenceRecordStride = 0x40U;
constexpr std::size_t kSequenceRecordCount = 0x73U;

void __cdecl default_free(std::uint32_t block) noexcept {
  free_heap_block_default_free_heap_block(block);
}

void __fastcall default_destroy_tail(void* object, void*) noexcept {
  (void)object;
}

constexpr SequenceStorageLifecycleDependencies kDefaultDependencies = {
    &default_free,
    &default_destroy_tail,
};

SequenceStorageLifecycleDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void trace_storage(int stage, const void* object) noexcept {
  if (!readable_runtime_trace_enabled()) return;
  std::fprintf(stderr, "storage:%d:%08lx:%08lx:%08lx:%08lx\n", stage,
               static_cast<unsigned long>(reinterpret_cast<std::uintptr_t>(object)),
               static_cast<unsigned long>(load_u32(object, 0)),
               static_cast<unsigned long>(load_u32(object, 0x0c)),
               static_cast<unsigned long>(load_u32(object, 0x20)));
  std::fflush(stderr);
}

}  // namespace

SequenceStorageLifecycleDependencies&
sequence_storage_lifecycle_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_storage_lifecycle_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* __fastcall initialize_sequence_storage(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  trace_storage(1, object);
  (void)initialize_control_window(object);
  auto* record = static_cast<std::uint8_t*>(object) + kSequenceRecordBase;
  for (std::size_t index = 0; index < kSequenceRecordCount; ++index) {
    (void)identity_object(record + index * kSequenceRecordStride);
  }
  store_u32(object, 0U, kSequenceStorageVtable);
  trace_storage(2, object);
  return object;
}

void __fastcall destroy_sequence_storage(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  trace_storage(3, object);
  auto& hooks = sequence_storage_lifecycle_dependencies();
  store_u32(object, 0U, kSequenceStorageBaseVtable);

  const auto count = static_cast<std::int32_t>(load_u32(object, 0x18U));
  const auto pointer_array = load_u32(object, 0x1CU);
  for (std::int32_t index = 0; index < count; ++index) {
    std::uint32_t pointer = 0;
    std::memcpy(&pointer,
                reinterpret_cast<const void*>(
                    static_cast<std::uintptr_t>(pointer_array) +
                    index * sizeof(std::uint32_t)),
                sizeof(pointer));
    hooks.free_heap_block_default_free_heap_block(pointer);
  }
  hooks.free_heap_block_default_free_heap_block(pointer_array);
  hooks.free_heap_block_default_free_heap_block(load_u32(object, 0x20U));
  hooks.destroy_tail(
      static_cast<std::uint8_t*>(object) + 0x04U, nullptr);
}

}  // namespace caocao::native
