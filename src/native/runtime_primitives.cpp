#include <caocao/native/runtime_primitives.hpp>

#include <cstddef>
#include <cstring>
#include <intrin.h>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::uint32_t __cdecl default_abort_482770() noexcept {
  using RawEntry = std::uint32_t(__cdecl*)();
  return reinterpret_cast<RawEntry>(static_cast<std::uintptr_t>(0x00482770U))();
}

constexpr RuntimeTerminationDependencies kDefaultTerminationDependencies = {
    &default_abort_482770,
};

RuntimeTerminationDependencies termination_dependencies =
    kDefaultTerminationDependencies;

}  // namespace

RuntimeTerminationDependencies& runtime_termination_dependencies() noexcept {
  return termination_dependencies;
}

void reset_runtime_termination_dependencies() noexcept {
  termination_dependencies = kDefaultTerminationDependencies;
}

std::uint32_t __cdecl abort_via_482770_48286e() noexcept {
  return runtime_termination_dependencies().abort_482770();
}

std::uint32_t native_strlen_4813c0(const char* text) noexcept {
  const auto* cursor = reinterpret_cast<const unsigned char*>(text);
  const auto* begin = cursor;
  while (*cursor != 0U) ++cursor;
  return static_cast<std::uint32_t>(cursor - begin);
}

std::int32_t native_memcmp_481280(
    const void* left, const void* right, std::uint32_t size) noexcept {
  const auto* left_bytes = static_cast<const std::uint8_t*>(left);
  const auto* right_bytes = static_cast<const std::uint8_t*>(right);
  for (std::uint32_t index = 0; index < size; ++index) {
    if (left_bytes[index] < right_bytes[index]) return -1;
    if (left_bytes[index] > right_bytes[index]) return 1;
  }
  return 0;
}

void* native_strncpy_484b60(
    char* destination, const char* source, std::uint32_t count) noexcept {
  char* const result = destination;
  while (count != 0U && *source != '\0') {
    *destination++ = *source++;
    --count;
  }
  while (count-- != 0U) *destination++ = '\0';
  return result;
}

void* native_memset_480b30(
    void* destination, std::int32_t value, std::uint32_t size) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(destination);
  const auto byte_value = static_cast<std::uint8_t>(value);
  for (std::uint32_t index = 0; index < size; ++index) {
    bytes[index] = byte_value;
  }
  return destination;
}

void __stdcall raise_cpp_exception_481030(
    std::uint32_t object, std::uint32_t type_info) noexcept {
  ULONG_PTR arguments[3] = {
      0x19930520U, static_cast<ULONG_PTR>(object),
      static_cast<ULONG_PTR>(type_info)};
  ::RaiseException(0xE06D7363U, EXCEPTION_NONCONTINUABLE, 3, arguments);
}

std::uint32_t is_cpp_exception_record_482430(
    void* const* exception_pointer) noexcept {
  const auto* record = static_cast<const std::uint32_t*>(*exception_pointer);
  if (record[0] != 0xe06d7363U) return 0;
  if (record[4] != 3U) return 0;
  if (record[5] != 0x19930520U) return 0;
  return record[7] == 0U ? 1U : 0U;
}

std::uint32_t abnormal_termination_480f9a() noexcept {
#if defined(_M_IX86)
  const auto* registration =
      reinterpret_cast<const std::uint32_t*>(__readfsdword(0));
  if (registration[1] != 0x00480f10U) return 0;
  const auto* nested = reinterpret_cast<const std::uint32_t*>(
      static_cast<std::uintptr_t>(registration[3]));
  return registration[2] == nested[3] ? 1U : 0U;
#else
  const auto teb = reinterpret_cast<const std::uint8_t*>(
      __readgsqword(0x30));
  std::uintptr_t registration_address = 0;
  std::memcpy(&registration_address, teb, sizeof(registration_address));
  if (registration_address == 0) return 0;
  const auto* registration = reinterpret_cast<const std::uint32_t*>(
      registration_address);
  if (registration[1] != 0x00480f10U) return 0;
  const auto* nested = reinterpret_cast<const std::uint32_t*>(
      static_cast<std::uintptr_t>(registration[3]));
  return registration[2] == nested[3] ? 1U : 0U;
#endif
}

#if defined(_M_IX86)
__declspec(naked) std::uint32_t __stdcall native_adjustor_480bd0(
    std::uint32_t, void*) noexcept {
  __asm {
    pop eax
    pop ecx
    xchg dword ptr [esp], eax
    jmp eax
  }
}
#else
std::uint32_t __stdcall native_adjustor_480bd0(
    std::uint32_t, void*) noexcept {
  return 0U;
}
#endif

}  // namespace caocao::native
