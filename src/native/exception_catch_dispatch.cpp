#include <caocao/native/exception_catch_dispatch.hpp>

#include <caocao/native/exception_catch_copy.hpp>
#include <caocao/native/exception_frame_chain_cleanup.hpp>
#include <caocao/native/exception_handler_cleanup.hpp>
#include <caocao/native/exception_unwind_restore.hpp>
#include <caocao/native/runtime_exception_resume.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

void __cdecl copy_object_adapter(
    void* record, void* frame, const void* handler,
    const void* descriptor) {
  copy_exception_catch_object(
      record, frame,
      static_cast<const ExceptionCatchHandlerDescriptor*>(handler),
      static_cast<const ExceptionCatchCopyDescriptor*>(descriptor));
}

void __stdcall unwind_adapter(void* frame, void* record) {
  unwind_exception_frame(frame, record);
}

void __cdecl cleanup_adapter(
    void* frame, void* state, const void* table, std::int32_t stop) {
  cleanup_exception_frame_chain(
      frame, state, static_cast<const ExceptionFrameChainTable*>(table), stop);
}

std::uint32_t __cdecl handler_adapter(
    void* record, void* frame, void* catch_type, void* handler_data,
    void* callback, std::uint32_t state, std::int32_t call_type) {
  return run_exception_handler_cleanup(
      record, frame, catch_type, handler_data, callback, state, call_type);
}

const ExceptionCatchDispatchDependencies kDefaultDependencies = {
    &copy_object_adapter, &unwind_adapter, &cleanup_adapter, &handler_adapter,
    &resume_native_exception_context};

ExceptionCatchDispatchDependencies dependencies = kDefaultDependencies;

std::uint32_t load_word(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

}  // namespace

ExceptionCatchDispatchDependencies&
exception_catch_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_exception_catch_dispatch_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl dispatch_exception_catch(
    void* exception_record, void* frame_object, void* catch_type,
    void* unwind_data, const void* chain_table, const void* handler_descriptor,
    const void* object_descriptor, const std::int32_t* chain_entry,
    std::uint32_t handler_state, void* unwind_frame) {
  auto& hooks = dependencies;
  if (object_descriptor != nullptr) {
    (void)hooks.copy_object(exception_record, frame_object,
                            handler_descriptor, object_descriptor);
  }
  if (unwind_frame == nullptr) unwind_frame = frame_object;
  hooks.unwind_frame(unwind_frame, exception_record);
  hooks.cleanup_chain(frame_object, unwind_data, chain_table, chain_entry[0]);
  *reinterpret_cast<std::int32_t*>(
      static_cast<std::uint8_t*>(frame_object) + 8U) = chain_entry[1] + 1;

  const auto result = hooks.run_handler(
      exception_record, frame_object, catch_type,
      const_cast<void*>(chain_table),
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(load_word(handler_descriptor, 0x0CU))),
      handler_state, 0x100);
  if (result != 0U) {
    hooks.resume(reinterpret_cast<void*>(static_cast<std::uintptr_t>(result)),
                 frame_object);
  }
}

}  // namespace caocao::native
