#include <caocao/native/exception_dispatch_entry.hpp>

#include <caocao/native/exception_frame_chain_cleanup.hpp>
#include <caocao/native/runtime_registered_termination.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

void __cdecl terminate_adapter() {
  (void)run_registered_runtime_termination();
}

void __cdecl cpp_dispatch_adapter(
    void*, void*, uintptr_t, uintptr_t, std::uint32_t*, std::uint32_t,
    void*, void*) {}

void __cdecl cleanup_chain_adapter(
    void* frame, uintptr_t state, std::uint32_t* metadata,
    std::int32_t stop) {
  cleanup_exception_frame_chain(
      frame, reinterpret_cast<void*>(state),
      reinterpret_cast<const ExceptionFrameChainTable*>(metadata), stop);
}

const ExceptionDispatchEntryDependencies kDefaultDependencies = {
    &terminate_adapter, &cpp_dispatch_adapter, &cleanup_chain_adapter};

ExceptionDispatchEntryDependencies dependencies = kDefaultDependencies;

std::uint32_t record_code(const void* record) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, record, sizeof(value));
  return value;
}

std::uint32_t record_flags(const void* record) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(record) + 4U,
              sizeof(value));
  return value;
}

std::uint32_t record_information(
    const void* record, std::size_t index) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(record) + 0x14U + index * 4U,
              sizeof(value));
  return value;
}

std::uint32_t read_word(std::uintptr_t address) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return value;
}

}  // namespace

ExceptionDispatchEntryDependencies&
exception_dispatch_entry_dependencies() noexcept {
  return dependencies;
}

void reset_exception_dispatch_entry_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_exception_entry(
    void* exception_record, void* frame_object, uintptr_t context,
    uintptr_t unwind_data, std::uint32_t* metadata, void* catch_object,
    void* original_frame, std::uint32_t exceptional_flag) {
  auto& hooks = dependencies;
  if (metadata[0] != 0x19930520U) hooks.terminate();

  if ((record_flags(exception_record) & 0x66U) == 0U) {
    if (metadata[3] == 0U) return 1U;
    if (record_code(exception_record) == 0xE06D7363U &&
        record_information(exception_record, 0) > 0x19930520U) {
      const auto handler = reinterpret_cast<NestedExceptionHandler>(
          static_cast<std::uintptr_t>(read_word(
              static_cast<std::uintptr_t>(
                  record_information(exception_record, 2)) +
              8U)));
      if (handler != nullptr) {
        return handler(exception_record, frame_object, context, unwind_data,
                       metadata, catch_object, original_frame,
                       exceptional_flag);
      }
    }
    hooks.dispatch_cpp(exception_record, frame_object, context, unwind_data,
                       metadata, exceptional_flag, catch_object, original_frame);
  } else if (metadata[1] != 0U && catch_object == nullptr) {
    hooks.cleanup_chain(frame_object, unwind_data, metadata, -1);
  }
  return 1U;
}

}  // namespace caocao::native
