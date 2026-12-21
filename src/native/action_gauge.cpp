#include <caocao/native/action_gauge.hpp>

#include <caocao/native/action_records.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __fastcall default_limit_500(
    const void* record, void*) noexcept {
  return action_score_limit_500_40721b(record, nullptr);
}

std::uint32_t __fastcall default_limit_250(
    const void* record, void*) noexcept {
  return action_score_limit_250_40724a(record, nullptr);
}

constexpr ActionGaugeDependencies kDefaultDependencies = {
    &default_limit_500,
    &default_limit_250,
};

ActionGaugeDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionGaugeDependencies& action_gauge_dependencies() noexcept {
  return dependencies;
}

void reset_action_gauge_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl action_gauge_45111c(
    const void* record, std::uint32_t mode,
    std::uint32_t value) noexcept {
  auto& hooks = action_gauge_dependencies();
  std::uint32_t limit = 100U;
  if (mode == 0U) {
    limit = hooks.limit_500_40721b(record, nullptr);
  } else if (mode == 1U) {
    limit = hooks.limit_250_40724a(record, nullptr);
  } else if (mode == 2U && (value & 0xffU) == 0xffU) {
    value = 100U;
  }

  return ((value * 100U) / limit << 7U) / 100U;
}

}  // namespace caocao::native
