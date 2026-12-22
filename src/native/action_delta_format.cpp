#include <caocao/native/action_delta_format.hpp>

#include <caocao/native/scalar_fields.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr const char kEmpty[] = "";
constexpr const char kPositiveFormat[] = "+%d";
constexpr const char kNegativeFormat[] = "%d";

std::int32_t __cdecl default_format(
    char* output, const char* format,
    std::int32_t difference) noexcept {
  return ::wsprintfA(output, format, difference);
}

constexpr ActionDeltaFormatDependencies kDefaultDependencies = {
    &string_copy,
    &default_format,
};

ActionDeltaFormatDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionDeltaFormatDependencies& action_delta_format_dependencies() noexcept {
  return dependencies;
}

void reset_action_delta_format_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

char* __fastcall format_action_delta(
    const void*, void*, char* output,
    std::int32_t difference) noexcept {
  auto& hooks = action_delta_format_dependencies();
  if (difference == 0) {
    return hooks.copy_action_delta_format_dependencies(output, kEmpty);
  }
  if (difference > 0) {
    hooks.format(output, kPositiveFormat, difference);
  } else {
    hooks.format(output, kNegativeFormat, difference);
  }
  return output;
}

}  // namespace caocao::native
