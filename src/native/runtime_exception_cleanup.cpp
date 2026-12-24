#include <caocao/native/runtime_exception_cleanup.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

void __stdcall destroy_exception_object_range(
    void* base_end, std::uint32_t stride, std::int32_t count,
    ObjectDestructor destroy) noexcept {
  destroy_object_range_reverse_construct_object_range_forward(
      base_end, stride, count, destroy);
}

constexpr ExceptionRangeCleanupDependencies kDefaultDependencies = {
    &destroy_exception_object_range,
};

ExceptionRangeCleanupDependencies dependencies = kDefaultDependencies;

std::uint32_t load_frame_word(
    const std::uint32_t* frame, std::int32_t byte_offset) noexcept {
  return frame[byte_offset / static_cast<std::int32_t>(sizeof(*frame))];
}

}  // namespace

ExceptionRangeCleanupDependencies&
exception_range_cleanup_dependencies() noexcept {
  return dependencies;
}

void reset_exception_range_cleanup_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl cleanup_objects_before_base(
    const std::uint32_t* caller_frame, std::uint32_t base,
    std::uint32_t stride, std::uint32_t count,
    std::uint32_t destroy_address) noexcept {
  if (load_frame_word(caller_frame, -0x20) != 0U) return;
  exception_range_cleanup_dependencies().destroy_range(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(base)), stride,
      static_cast<std::int32_t>(count),
      reinterpret_cast<ObjectDestructor>(
          static_cast<std::uintptr_t>(destroy_address)));
}

void __cdecl cleanup_objects_after_base(
    const std::uint32_t* caller_frame, std::uint32_t base,
    std::uint32_t destroy_address) noexcept {
  if (load_frame_word(caller_frame, -0x1C) != 0U) return;
  exception_range_cleanup_dependencies().destroy_range(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(base)),
      load_frame_word(caller_frame, 0x0C),
      static_cast<std::int32_t>(load_frame_word(caller_frame, 0x10)),
      reinterpret_cast<ObjectDestructor>(
          static_cast<std::uintptr_t>(destroy_address)));
}

}  // namespace caocao::native
