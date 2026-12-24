#include <caocao/native/runtime_registered_termination.hpp>

#include <caocao/native/runtime_primitives.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

RuntimeRegisteredCallback registered_callback = nullptr;

constexpr RuntimeRegisteredTerminationDependencies kDefaultDependencies = {
    &registered_callback,
    &abort_via_main,
};

RuntimeRegisteredTerminationDependencies dependencies = kDefaultDependencies;

}  // namespace

RuntimeRegisteredTerminationDependencies&
runtime_registered_termination_dependencies() noexcept {
  return dependencies;
}

void reset_runtime_registered_termination_dependencies() noexcept {
  registered_callback = nullptr;
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl run_registered_runtime_termination() noexcept {
  auto& hooks = runtime_registered_termination_dependencies();
  const auto callback = *hooks.callback_slot;
  if (callback != nullptr) (void)callback();
  return hooks.continuation();
}

}  // namespace caocao::native
