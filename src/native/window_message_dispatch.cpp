#include <caocao/native/window_message_dispatch.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

using DispatchPointEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;
using DispatchEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;

template <typename Entry>
Entry load_entry(const void* vtable, std::size_t offset) noexcept {
  Entry entry = nullptr;
  std::memcpy(&entry,
              static_cast<const std::uint8_t*>(vtable) + offset,
              sizeof(entry));
  return entry;
}

void call_point_entry(DispatchPointEntry entry, void* object,
                      std::uint32_t first,
                      std::uint32_t second) noexcept {
  entry(object, nullptr, first, second);
}

}  // namespace

void __fastcall dispatch_window_message_470686(
    WindowMessageDispatchObject* object, void*,
    std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  const auto* vtable = object->vtable;
  const auto base = load_entry<DispatchEntry>(vtable, 0x04U);
  const auto notify = load_entry<DispatchPointEntry>(vtable, 0x28U);
  const auto mouse = load_entry<DispatchPointEntry>(vtable, 0x2cU);
  const auto command = load_entry<DispatchPointEntry>(vtable, 0x30U);

  if (message == 0x214U) {
    call_point_entry(notify, object, wparam, lparam);
    return;
  }
  if (message == 5U && (wparam == 2U || wparam == 0U)) {
    const auto receiver =
        static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(object));
    call_point_entry(mouse, object,
                     (receiver & 0xffff0000U) | (lparam & 0xffffU),
                     lparam >> 16U);
  } else if (message == 0x115U) {
    call_point_entry(command, object, wparam & 0xffffU, wparam >> 16U);
  }
  base(object, nullptr, message, wparam, lparam);
}

}  // namespace caocao::native
