#include <caocao/native/list_control_grade.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

const char* const kEmptyLabel = reinterpret_cast<const char*>(
    static_cast<std::uintptr_t>(0x0048E760U));
const char* const kCrossLabel = reinterpret_cast<const char*>(
    static_cast<std::uintptr_t>(0x0048E764U));
const char* const kStarLabel = reinterpret_cast<const char*>(
    static_cast<std::uintptr_t>(0x0048E768U));
const char* const kDoubleCircleLabel = reinterpret_cast<const char*>(
    static_cast<std::uintptr_t>(0x0048E76CU));
const char* const kCircleLabel = reinterpret_cast<const char*>(
    static_cast<std::uintptr_t>(0x0048E770U));
const char* const kTriangleLabel = reinterpret_cast<const char*>(
    static_cast<std::uintptr_t>(0x0048E774U));

std::int32_t __fastcall default_query(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  std::uintptr_t table = 0;
  std::memcpy(&table, receiver, sizeof(table));
  std::uintptr_t method = 0;
  std::memcpy(&method,
      reinterpret_cast<const void*>(table + 0x54U), sizeof(method));
#if defined(_M_IX86)
  using Entry = std::int32_t(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t);
  return reinterpret_cast<Entry>(method)(receiver, nullptr, first, second);
#else
  using Entry = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
  return reinterpret_cast<Entry>(method)(receiver, first, second);
#endif
}

int __cdecl default_format(char* output, const char* format) noexcept {
  return ::wsprintfA(output, format);
}

constexpr ListControlGradeDependencies kDefaultDependencies = {
    &default_query,
    &default_format,
};

ListControlGradeDependencies dependencies = kDefaultDependencies;

}  // namespace

ListControlGradeDependencies& list_control_grade_dependencies() noexcept {
  return dependencies;
}

void reset_list_control_grade_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall format_list_control_grade_46cc75(
    void* receiver, void* unused_edx, char* output, std::uint32_t first,
    std::uint32_t second) noexcept {
  auto& hooks = dependencies;
  const auto grade = hooks.query_54(
      receiver, unused_edx, first & 0xffU, second & 0xffU);
  const char* format = kEmptyLabel;
  std::uint32_t result = 0x0100001EU;
  if (grade >= 12) {
    format = kCrossLabel;
    result = 0x01000024U;
  } else if (grade >= 11) {
    format = kStarLabel;
    result = 0x01000026U;
  } else if (grade >= 10) {
    format = kDoubleCircleLabel;
    result = 0x0100005BU;
  } else if (grade >= 9) {
    format = kCircleLabel;
    result = 0x0100003DU;
  } else if (grade >= 1) {
    format = kTriangleLabel;
    result = 0x01000075U;
  }
  (void)hooks.format_literal(output, format);
  return result;
}

}  // namespace caocao::native
