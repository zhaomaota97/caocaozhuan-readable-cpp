#include <caocao/native/exception_unwind_restore.hpp>

#include <caocao/native/import_thunks.hpp>

#include <intrin.h>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kContinuation = 0x00480C0CU;

}  // namespace

#pragma warning(push)
#pragma warning(disable : 4733)
void __stdcall unwind_exception_frame(
    void* target_frame, void* exception_record) noexcept {
#if defined(_M_IX86)
  auto* const previous = reinterpret_cast<std::uint32_t*>(
      static_cast<std::uintptr_t>(__readfsdword(0)));
  rtl_unwind_entry()(
      target_frame, reinterpret_cast<void*>(kContinuation),
      exception_record, nullptr);
  auto* const flags = reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(exception_record) + 0x04U);
  *flags &= 0xFFFFFFFDU;
  *previous = __readfsdword(0);
  __writefsdword(
      0, static_cast<unsigned long>(
             reinterpret_cast<std::uintptr_t>(previous)));
#else
  rtl_unwind_entry()(
      target_frame, reinterpret_cast<void*>(kContinuation),
      exception_record, nullptr);
  auto* const flags = reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(exception_record) + 0x04U);
  *flags &= 0xFFFFFFFDU;
#endif
}
#pragma warning(pop)

}  // namespace caocao::native
