#include <caocao/native/autodll_locale_update.hpp>

#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_thread_locale.hpp>

namespace caocao::native {
namespace {

std::uintptr_t __cdecl default_update_locked() noexcept {
  return reinterpret_cast<std::uintptr_t>(restore_autodll_thread_locale());
}

const AutoDllLocaleUpdateDependencies kDefaultDependencies = {
    &acquire_autodll_lock,
    &default_update_locked,
    &release_autodll_lock,
};

AutoDllLocaleUpdateDependencies dependencies = kDefaultDependencies;

}  // namespace

AutoDllLocaleUpdateDependencies&
autodll_locale_update_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_locale_update_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uintptr_t __cdecl update_autodll_locale_information() noexcept {
  dependencies.acquire_lock(12);
  const auto result = dependencies.update_locked();
  dependencies.release_lock(12);
  return result;
}

}  // namespace caocao::native
