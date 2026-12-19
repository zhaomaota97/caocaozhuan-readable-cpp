#include <caocao/native/action_candidates.hpp>

namespace caocao::native {
namespace {

std::uint8_t* __fastcall default_expand_neighbors(
    const void* object, void*, std::uint8_t unit,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  return reinterpret_cast<ActionCandidateExpansionEntry>(
      static_cast<std::uintptr_t>(0x0043652EU))(
          object, nullptr, unit, flag, output, mode,
          first_limit, second_limit);
}

constexpr ActionCandidateDependencies kDefaultDependencies = {
    &default_expand_neighbors,
};

ActionCandidateDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionCandidateDependencies& action_candidate_dependencies() noexcept {
  return dependencies;
}

void reset_action_candidate_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t* __fastcall action_seed_candidates_435aad(
    const void* object, void*, std::uint8_t unit,
    std::uint8_t branch, std::uint8_t flag, std::uint8_t* output,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  auto& hooks = action_candidate_dependencies();
  if (branch == 0U) {
    output[0] = unit;
    output[1] = 0xFFU;
    return output;
  }
  if (branch == 1U) {
    return hooks.expand_neighbors(
        object, nullptr, unit, flag, output, 0,
        first_limit, second_limit);
  }
  return hooks.expand_neighbors(
      object, nullptr, unit, flag, output, 1, 0xFFU, 0xFFU);
}

}  // namespace caocao::native
