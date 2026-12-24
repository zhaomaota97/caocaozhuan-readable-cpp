#include <caocao/native/autodll_initializer_tables.hpp>

namespace caocao::native {
namespace {

constexpr std::uint32_t kExceptionStatusToken = 0x1000224AU;

AutoDllInitializerTableState default_state{};

std::uint32_t __cdecl default_convert_exception_status(
    std::uint32_t) noexcept {
  return 0;
}

AutoDllInitializerTableDependencies dependencies = {
    &default_state, &default_convert_exception_status};

}  // namespace

AutoDllInitializerTableDependencies&
autodll_initializer_table_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_initializer_table_dependencies() noexcept {
  default_state = AutoDllInitializerTableState{};
  dependencies = {&default_state, &default_convert_exception_status};
}

std::uint32_t __cdecl run_autodll_initializer_tables(
    std::uint32_t argument) noexcept {
  const auto& state = *dependencies.state;
  if (state.argument_initializer != nullptr) {
    state.argument_initializer(argument);
  }

  std::uint32_t result = 0;
  for (const auto initializer : state.first_initializers) {
    if (result != 0) return result;
    result = initializer == nullptr ? 0U : initializer();
  }
  if (result != 0) return result;

  dependencies.convert_exception_status(kExceptionStatusToken);

  for (const auto initializer : state.second_initializers) {
    if (initializer != nullptr) initializer();
  }
  return 0;
}

}  // namespace caocao::native
