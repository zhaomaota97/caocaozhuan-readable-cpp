#include <caocao/native/autodll_initializer_tables.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_onexit.hpp>
#include <caocao/native/autodll_runtime_queries.hpp>
#include <caocao/native/autodll_runtime_support.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

namespace caocao::native {
namespace {

constexpr std::uint32_t kExceptionStatusToken = 0x1000224AU;
constexpr std::uintptr_t kNativeArgumentInitializerPreferredAddress = 0x1000A950U;
constexpr std::uintptr_t kNativeFirstInitializersPreferredAddress = 0x1000900CU;
constexpr std::uintptr_t kNativeSecondInitializersPreferredAddress = 0x10009000U;
AutoDllInitializerTableState make_default_state() noexcept {
  return {
      nullptr,
      {&initialize_autodll_onexit_table,
       &initialize_autodll_character_state, nullptr},
      {&initialize_autodll_security_cookie, nullptr},
  };
}

AutoDllInitializerTableState default_state = make_default_state();

std::uint32_t __cdecl default_convert_exception_status(
    std::uint32_t exception_code) noexcept {
  return convert_autodll_exception_status(exception_code);
}

AutoDllArgumentInitializer argument_initializer_value(
    const AutoDllInitializerTableState* state) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<AutoDllArgumentInitializer*>(
        autodll_native_address(kNativeArgumentInitializerPreferredAddress));
  }
  return state->argument_initializer;
}

AutoDllInitializer first_initializer_value(
    const AutoDllInitializerTableState* state,
    std::size_t index) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<AutoDllInitializer*>(
        autodll_native_address(kNativeFirstInitializersPreferredAddress) + index * sizeof(void*));
  }
  return state->first_initializers[index];
}

AutoDllInitializer second_initializer_value(
    const AutoDllInitializerTableState* state,
    std::size_t index) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<AutoDllInitializer*>(
        autodll_native_address(kNativeSecondInitializersPreferredAddress) + index * sizeof(void*));
  }
  return state->second_initializers[index];
}

AutoDllInitializerTableDependencies dependencies = {
    &default_state, &default_convert_exception_status};

}  // namespace

AutoDllInitializerTableDependencies&
autodll_initializer_table_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_initializer_table_dependencies() noexcept {
  default_state = make_default_state();
  dependencies = {&default_state, &default_convert_exception_status};
}

std::uint32_t __cdecl run_autodll_initializer_tables(
    std::uint32_t argument) noexcept {
  const auto& state = *dependencies.state;
  const auto argument_initializer = argument_initializer_value(&state);
  if (argument_initializer != nullptr) {
    argument_initializer(argument);
  }

  std::uint32_t result = 0;
  for (std::size_t index = 0; index < state.first_initializers.size();
       ++index) {
    if (result != 0) return result;
    const auto initializer = first_initializer_value(&state, index);
    result = initializer == nullptr ? 0U : initializer();
  }
  if (result != 0) return result;

  dependencies.convert_exception_status(kExceptionStatusToken);

  for (std::size_t index = 0; index < state.second_initializers.size();
       ++index) {
    const auto initializer = second_initializer_value(&state, index);
    if (initializer != nullptr) initializer();
  }
  return 0;
}

}  // namespace caocao::native
