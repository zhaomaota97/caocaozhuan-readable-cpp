#include <caocao/native/exception_catch_search.hpp>

#include <caocao/native/exception_catch_dispatch.hpp>
#include <caocao/native/exception_translation.hpp>
#include <caocao/native/runtime_primitives.hpp>
#include <caocao/native/runtime_registered_termination.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

void __cdecl terminate_adapter() {
  (void)run_registered_runtime_termination();
}

std::uint32_t __cdecl destruct_adapter(void* record) {
  return destruct_cpp_exception_object(
      static_cast<CppExceptionRecord*>(record));
}

ExceptionHandlerGlobals __cdecl handler_globals_adapter() {
  return exception_handler_globals_snapshot();
}

void __cdecl dispatch_catch_adapter(
    void* record, void* frame, void* catch_type, void* unwind_data,
    const void* table, const void* handler, const void* object,
    const std::int32_t* chain_entry, std::uint32_t state,
    void* unwind_frame) {
  dispatch_exception_catch(record, frame, catch_type, unwind_data, table,
                           handler, object, chain_entry, state, unwind_frame);
}

ExceptionCatchSearchTranslationEntry __cdecl
translation_entry_provider_adapter() {
  return reinterpret_cast<ExceptionCatchSearchTranslationEntry>(
      exception_catch_translation_entry());
}

std::uint32_t __cdecl unavailable_translation(
    void*, void*, uintptr_t, uintptr_t, RangedRecordTable*, void*, void*) {
  return 0U;
}

const ExceptionCatchSearchDependencies kDefaultDependencies = {
    &terminate_adapter,
    &abort_main_runtime,
    &destruct_adapter,
    &is_readable,
    &handler_globals_adapter,
    &find_ranged_record,
    &dispatch_catch_adapter,
    &search_secondary_exception_catches,
    nullptr,
    &translation_entry_provider_adapter,
    &unavailable_translation,
};

ExceptionCatchSearchDependencies dependencies = kDefaultDependencies;

std::uint32_t load_word(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t load_signed_word(
    const void* object, std::size_t offset) noexcept {
  std::int32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

const void* load_pointer(const void* object, std::size_t offset) noexcept {
  const auto value = load_word(object, offset);
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(value));
}

std::int32_t frame_index(void* frame_object) noexcept {
  return load_signed_word(frame_object, 8U);
}

bool is_primary_cpp_exception(const void* record) noexcept {
  return load_word(record, 0U) == 0xE06D7363U &&
         load_word(record, 0x10U) == 3U &&
         load_word(record, 0x14U) == 0x19930520U;
}

const char* type_name(const void* type_info) noexcept {
  return type_info == nullptr
             ? nullptr
             : static_cast<const char*>(type_info) + 8U;
}

bool type_names_equal(
    const void* left_type, const void* right_type) noexcept {
  const char* left = type_name(left_type);
  const char* right = type_name(right_type);
  if (left == right) return true;
  if (left == nullptr || right == nullptr) return false;
  while (*left != '\0' && *left == *right) {
    ++left;
    ++right;
  }
  return *left == *right;
}

bool catch_type_matches(
    const ExceptionCatchMetadata* metadata,
    const ExceptionCatchHandlerDescriptor& handler,
    const ExceptionCatchType& catch_type) noexcept {
  if (handler.type_info == nullptr || *type_name(handler.type_info) == '\0') {
    return true;
  }
  if (!type_names_equal(handler.type_info, catch_type.type_info)) return false;
  if ((catch_type.flags & 2U) != 0U && (handler.flags & 8U) == 0U) {
    return false;
  }
  if ((metadata->flags & 1U) != 0U && (handler.flags & 1U) == 0U) {
    return false;
  }
  if ((metadata->flags & 2U) != 0U && (handler.flags & 2U) == 0U) {
    return false;
  }
  return true;
}

}  // namespace

ExceptionCatchSearchDependencies&
exception_catch_search_dependencies() noexcept {
  return dependencies;
}

void reset_exception_catch_search_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl search_exception_catches(
    void* exception_record, void* frame_object, uintptr_t context,
    uintptr_t unwind_data, RangedRecordTable* table,
    std::uint8_t exceptional_flag, void* handler_state, void* unwind_frame) {
  auto& hooks = dependencies;
  std::int32_t current = frame_index(frame_object);
  if (current < -1 ||
      load_signed_word(table, 4U) <= current) {
    hooks.terminate();
  }

  const auto globals = hooks.handler_globals();
  if (is_primary_cpp_exception(exception_record) &&
      load_word(exception_record, 0x1CU) == 0U) {
    if (globals.exception_record == nullptr) return;
    exception_record = globals.exception_record;
    context = reinterpret_cast<uintptr_t>(globals.catch_type);
    if (hooks.is_readable(exception_record, 1U) == 0U) hooks.terminate();
    if (!is_primary_cpp_exception(exception_record)) {
      if (exceptional_flag != 0U) {
        (void)hooks.abort_unexpected();
        return;
      }
      hooks.dispatch_secondary(exception_record, frame_object, context,
                               unwind_data, table, current, handler_state,
                               unwind_frame);
      return;
    }
    if (load_word(exception_record, 0x1CU) == 0U) hooks.terminate();
  }

  if (!is_primary_cpp_exception(exception_record)) {
    if (exceptional_flag != 0U) {
      (void)hooks.abort_unexpected();
    } else {
      hooks.dispatch_secondary(exception_record, frame_object, context,
                               unwind_data, table, current, handler_state,
                               unwind_frame);
    }
    return;
  }

  std::int32_t first = 0;
  std::int32_t boundary = 0;
  auto* record = reinterpret_cast<ExceptionCatchChainRecord*>(
      hooks.find_chain(table, static_cast<std::int32_t>(
                                  reinterpret_cast<uintptr_t>(handler_state)),
                       current, &first, &boundary));
  for (; first < boundary; ++first, ++record) {
    if (record->state_lower > current || current > record->state_upper) {
      continue;
    }
    if (record->handler_count <= 0) continue;

    const auto* metadata = reinterpret_cast<const ExceptionCatchMetadata*>(
        static_cast<uintptr_t>(load_word(exception_record, 0x1CU)));
    const auto* catch_list = reinterpret_cast<const ExceptionCatchTypeList*>(
        static_cast<uintptr_t>(load_word(metadata, 0x0CU)));
    const auto catch_count = catch_list->count;
    const auto* catch_types = reinterpret_cast<const ExceptionCatchType* const*>(
        catch_list + 1);
    if (catch_count <= 0) continue;

    for (std::int32_t handler_index = 0;
         handler_index < record->handler_count; ++handler_index) {
      const auto& handler = record->handlers[handler_index];
      for (std::int32_t type_index = 0; type_index < catch_count;
           ++type_index) {
        const auto* catch_type = catch_types[type_index];
        if (!catch_type_matches(metadata, handler, *catch_type)) continue;
        hooks.dispatch_catch(
            exception_record, frame_object,
            const_cast<ExceptionCatchType*>(catch_type),
            reinterpret_cast<void*>(unwind_data), table,
            &handler, catch_type, reinterpret_cast<const std::int32_t*>(record),
            static_cast<std::uint32_t>(
                reinterpret_cast<uintptr_t>(handler_state)),
            unwind_frame);
        break;
      }
    }
  }

  if (exceptional_flag != 0U) (void)hooks.destruct_exception(exception_record);
}

void __cdecl search_secondary_exception_catches(
    void* exception_record, void* frame_object, uintptr_t context,
    uintptr_t unwind_data, RangedRecordTable* table, std::int32_t current,
    void* handler_state, void* unwind_frame) {
  auto& hooks = dependencies;
  const auto translation_entry = hooks.translation_entry != nullptr
                                     ? hooks.translation_entry
                                     : hooks.translation_entry_provider();
  if (translation_entry != nullptr &&
      hooks.run_translation(exception_record, frame_object, context,
                            unwind_data, table, handler_state,
                            unwind_frame) != 0U) {
    return;
  }

  std::int32_t first = 0;
  std::int32_t boundary = 0;
  auto* record = reinterpret_cast<ExceptionCatchChainRecord*>(
      hooks.find_chain(table, static_cast<std::int32_t>(
                                  reinterpret_cast<uintptr_t>(handler_state)),
                       current, &first, &boundary));
  for (; first < boundary; ++first, ++record) {
    if (record->state_lower > current || current > record->state_upper) {
      continue;
    }
    const auto handler_address = reinterpret_cast<std::uintptr_t>(
        record->handlers) +
        static_cast<std::uint32_t>(record->handler_count) * 0x10U;
    const auto* const handler =
        reinterpret_cast<const ExceptionCatchHandlerDescriptor*>(
            handler_address - 0x10U);
    const char* const name = type_name(handler->type_info);
    if (name != nullptr && *name != '\0') continue;
    hooks.dispatch_catch(
        exception_record, frame_object, nullptr,
        reinterpret_cast<void*>(unwind_data), table, handler,
        nullptr, reinterpret_cast<const std::int32_t*>(record),
        static_cast<std::uint32_t>(
            reinterpret_cast<uintptr_t>(handler_state)),
        unwind_frame);
  }
}

}  // namespace caocao::native
