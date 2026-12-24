#include <caocao/native/exception_catch_copy.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/runtime_primitives.hpp>
#include <caocao/native/runtime_registered_termination.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

#if defined(_M_IX86)
extern "C" __declspec(naked) std::uint32_t __stdcall
invoke_exception_copy_constructor(
    void*, void*, void*) noexcept {
  __asm {
    pop eax
    pop ecx
    xchg dword ptr [esp], eax
    jmp eax
  }
}
#else
extern "C" std::uint32_t __stdcall invoke_exception_copy_constructor(
    void*, void*, void*) noexcept {
  return 0U;
}
#endif

void* exception_object(void* exception_record) noexcept {
  void* object = nullptr;
  std::memcpy(&object,
              static_cast<std::uint8_t*>(exception_record) + 0x18U,
              sizeof(object));
  return object;
}

[[noreturn]] void copy_validation_failed() noexcept {
  (void)run_registered_runtime_termination();
  for (;;) {
  }
}

void require_readable_writeable(const void* source, void* destination) {
  if (!is_readable(source, 1U)) copy_validation_failed();
  if (!is_writable(destination, 1U)) copy_validation_failed();
}

}  // namespace

void __cdecl copy_exception_catch_object(
    void* exception_record, void* frame_object,
    const ExceptionCatchHandlerDescriptor* handler,
    const ExceptionCatchCopyDescriptor* copy) noexcept {
  if (handler->type_descriptor == nullptr ||
      handler->type_descriptor->active == 0U ||
      handler->destination_offset == 0U) {
    return;
  }

  auto* const destination = static_cast<std::uint8_t*>(frame_object) +
                            0x0CU + handler->destination_offset;
  const auto source_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(exception_object(exception_record)));

  if ((handler->flags & 8U) != 0U) {
    require_readable_writeable(reinterpret_cast<void*>(source_address),
                               destination);
    const auto adjusted = indexed_member_address(
        source_address,
        reinterpret_cast<const std::uint8_t*>(copy->adjustment));
    std::memcpy(destination, &adjusted, sizeof(adjusted));
    return;
  }

  if ((copy->flags & 1U) != 0U) {
    require_readable_writeable(reinterpret_cast<void*>(source_address),
                               destination);
    move_bytes_copy_bytes(destination, reinterpret_cast<void*>(source_address),
                          copy->size);
    if (copy->size == 4U) {
      std::uint32_t value = 0U;
      std::memcpy(&value, destination, sizeof(value));
      if (value != 0U) {
        value = indexed_member_address(
            value, reinterpret_cast<const std::uint8_t*>(copy->adjustment));
        std::memcpy(destination, &value, sizeof(value));
      }
    }
    return;
  }

  if (copy->copy_function == nullptr) {
    require_readable_writeable(reinterpret_cast<void*>(source_address),
                               destination);
    move_bytes_copy_bytes(destination, reinterpret_cast<void*>(source_address),
                          copy->size);
    return;
  }

  require_readable_writeable(reinterpret_cast<void*>(source_address),
                             destination);
  if (!is_executable(copy->copy_function)) copy_validation_failed();
  auto adjusted_source = source_address;
  if ((copy->flags & 4U) != 0U) {
    adjusted_source = indexed_member_address(
        source_address,
        reinterpret_cast<const std::uint8_t*>(copy->adjustment));
  }
  (void)invoke_exception_copy_constructor(
      destination, copy->copy_function,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(adjusted_source)));
}

}  // namespace caocao::native
