#include <caocao/native/global_unwind.hpp>

#include <caocao/native/import_thunks.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kContinuation = 0x00480f08U;
GlobalUnwindEntry unwind_entry = &rtl_unwind;

}  // namespace

GlobalUnwindEntry& global_unwind_dependencies() noexcept {
  return unwind_entry;
}

void reset_global_unwind_dependencies() noexcept {
  unwind_entry = &rtl_unwind;
}

void __cdecl global_unwind(void* target_frame) noexcept {
  global_unwind_dependencies()(
      target_frame, reinterpret_cast<void*>(kContinuation), nullptr, nullptr);
}

}  // namespace caocao::native
