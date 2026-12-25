#include <caocao/native/memory_copy.hpp>

#include <caocao/native/readable_runtime_wiring.hpp>

#include <cstdio>
#include <cstring>
#include <intrin.h>

namespace caocao::native {
namespace {

bool watches_fixed_text(const void* destination, std::uint32_t size) noexcept {
  const auto start = reinterpret_cast<std::uintptr_t>(destination);
  const auto end = start + static_cast<std::uintptr_t>(size);
  return start < 0x00493000U && end > 0x00492f00U;
}

void trace_copy(const void* source, const void* destination,
                std::uint32_t size) noexcept {
  if (!readable_runtime_trace_enabled() ||
      !watches_fixed_text(destination, size)) return;
  std::fprintf(stderr, "fixed-text-copy source=%08lx destination=%08lx "
               "size=%08lx caller=%08lx\n",
               static_cast<unsigned long>(
                   reinterpret_cast<std::uintptr_t>(source)),
               static_cast<unsigned long>(
                   reinterpret_cast<std::uintptr_t>(destination)),
               static_cast<unsigned long>(size),
               static_cast<unsigned long>(
                   reinterpret_cast<std::uintptr_t>(_ReturnAddress())));
  std::fflush(stderr);
}

}  // namespace

void copy_bytes(const void* source, void* destination,
                       std::uint32_t size) noexcept {
  move_bytes_copy_bytes(destination, source, size);
}

void* move_bytes_copy_bytes(void* destination, const void* source,
                        std::uint32_t size) noexcept {
  trace_copy(source, destination, size);
  return std::memmove(destination, source, size);
}

void* move_bytes_notice_record_text_dependencies(void* destination, const void* source,
                        std::uint32_t size) noexcept {
  trace_copy(source, destination, size);
  return std::memmove(destination, source, size);
}

}  // namespace caocao::native
