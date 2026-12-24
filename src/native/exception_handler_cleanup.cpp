#include <caocao/native/exception_handler_cleanup.hpp>

#include <caocao/native/exception_call_frame.hpp>
#include <caocao/native/runtime_primitives.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

ExceptionHandlerGlobals globals{};

void restore_context(void* frame_object, std::int32_t saved_frame_word,
                     const ExceptionHandlerGlobals& saved) noexcept {
  auto* const frame_slot = reinterpret_cast<std::int32_t*>(
      static_cast<std::uint8_t*>(frame_object) - sizeof(std::int32_t));
  *frame_slot = saved_frame_word;
  globals = saved;
}

bool is_uncaught_cpp_exception(void* exception_record) noexcept {
  if (exception_record == nullptr) return false;
  const auto* const record = static_cast<const CppExceptionRecord*>(
      exception_record);
  return record->exception_code == 0xE06D7363U &&
         record->parameter_count == 3U &&
         record->exception_information[0] == 0x19930520U &&
         record->exception_information[2] == 0U;
}

}  // namespace

ExceptionHandlerGlobals exception_handler_globals_snapshot() noexcept {
  return globals;
}

void reset_exception_handler_globals() noexcept {
  globals = {};
}

std::uint32_t __cdecl run_exception_handler_cleanup(
    void* exception_record, void* frame_object, void* catch_type,
    void* handler_data, void* callback, std::uint32_t state_seed,
    std::int32_t call_type) {
  const auto saved_globals = globals;
  auto* const frame_slot = reinterpret_cast<std::int32_t*>(
      static_cast<std::uint8_t*>(frame_object) - sizeof(std::int32_t));
  const auto saved_frame_word = *frame_slot;
  globals.exception_record = exception_record;
  globals.catch_type = catch_type;

  std::uint32_t result = 0U;
  try {
    result = call_frame_with_exception_handler(
        frame_object, handler_data, callback, state_seed, call_type);
  } catch (...) {
    restore_context(frame_object, saved_frame_word, saved_globals);
    throw;
  }

  restore_context(frame_object, saved_frame_word, saved_globals);
  if (result != 0U && is_uncaught_cpp_exception(exception_record)) {
    (void)destruct_cpp_exception_object(
        static_cast<CppExceptionRecord*>(exception_record));
  }
  return result;
}

}  // namespace caocao::native
