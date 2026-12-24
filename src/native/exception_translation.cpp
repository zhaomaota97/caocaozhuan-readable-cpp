#include <caocao/native/exception_translation.hpp>

#include <caocao/native/exception_frame_handler.hpp>

#include <cstdint>
#include <cstring>
#include <excpt.h>

namespace caocao::native {
namespace {

ExceptionCatchTranslationEntry translation_entry = nullptr;

std::uint32_t __cdecl invoke_translation(
    ExceptionCatchTranslationEntry entry, std::uint32_t exception_code,
    ExceptionTranslationFrame* frame) {
  std::uint32_t result = 1U;
#if defined(_MSC_VER)
  __try {
    (void)entry(exception_code, frame);
    result = 0U;
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    frame->unwind_state = 1U;
    result = 1U;
  }
#else
  try {
    (void)entry(exception_code, frame);
    result = 0U;
  } catch (...) {
    frame->unwind_state = 1U;
    result = 1U;
  }
#endif
  return result;
}

const ExceptionTranslationDependencies kDefaultDependencies = {
    &translation_entry, &invoke_translation};

ExceptionTranslationDependencies dependencies = kDefaultDependencies;

std::uint32_t load_word(const void* object) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, object, sizeof(value));
  return value;
}

}  // namespace

ExceptionTranslationDependencies&
exception_translation_dependencies() noexcept {
  return dependencies;
}

void reset_exception_translation_dependencies() noexcept {
  translation_entry = nullptr;
  dependencies = kDefaultDependencies;
}

ExceptionCatchTranslationEntry exception_catch_translation_entry() noexcept {
  return *dependencies.callback_slot;
}

std::uint32_t __cdecl dispatch_exception_translation(
    void* exception_record, void* frame_object, uintptr_t context,
    uintptr_t, RangedRecordTable* table, void* handler_state,
    void* unwind_frame) {
  ExceptionTranslationFrame frame{};
  frame.exception_code_pointer = exception_record;
  frame.caller_context = context;
  frame.exception_handler =
      reinterpret_cast<void*>(&handle_exception_frame);
  frame.dispatch_table = table;
  frame.exception_object = frame_object;
  frame.continuation = handler_state;
  frame.frame_parameter = unwind_frame;
  frame.fixed_continuation =
      reinterpret_cast<void*>(static_cast<uintptr_t>(0x00480DAAU));

  auto& hooks = dependencies;
  const auto entry = *hooks.callback_slot;
  return hooks.invoke(entry, load_word(exception_record), &frame);
}

}  // namespace caocao::native
