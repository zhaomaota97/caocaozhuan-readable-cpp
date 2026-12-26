#include "support/autodll_autosave_configuration_fixture.hpp"

#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstring>
#include <iostream>
#include <string>

namespace {

constexpr std::uintptr_t kMappedImageBase = 0x10000000U;
constexpr std::uintptr_t kMappedImageSize = 0x00020000U;
constexpr std::uintptr_t kNativeHotKeyAddress = 0x10009030U;
constexpr std::uintptr_t kNativeDelayTimeAddress = 0x10009034U;
constexpr std::uintptr_t kNativeEnableAutoSaveAddress = 0x10009038U;
constexpr std::uintptr_t kNativeEnableFastKeyAddress = 0x10009039U;
constexpr std::uintptr_t kNativeAutoSaveSlotAddress = 0x1000903CU;
constexpr std::uintptr_t kNativeModulePathAddress = 0x10009950U;

bool run_mapped_default_state_test() {
  using namespace autodll_autosave_configuration_test_support;
  using namespace caocao::native;

  auto* const image = static_cast<std::uint8_t*>(VirtualAlloc(
      reinterpret_cast<void*>(kMappedImageBase), kMappedImageSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
  if (image == nullptr) return false;

  Vector vector{};
  vector.name = "mapped-default-state";
  vector.module_result = 24U;
  vector.module_path_hex =
      "433a5c47616d655c62696e5c4175746f444c4c2e646c6c";
  vector.profile_values = {1U, 0x1234U, 25U, 1U, 5U};
  active = &vector;
  trace.clear();
  profile_index = 0U;

  reset_autodll_autosave_configuration_dependencies();
  auto& dependencies = autodll_autosave_configuration_dependencies();
  dependencies.get_module_file_name = &get_module_file_name;
  dependencies.get_private_profile_int = &get_private_profile_int;
  set_native_image_mapped(true);
  const bool reference_image_detected =
      autodll_reference_image_is_mapped();
  load_autodll_autosave_configuration();

  const auto* const module_path =
      reinterpret_cast<const char*>(kNativeModulePathAddress);
  const auto* const expected_path = "C:\\Game\\bin\\AutoDLL.ini";
  const bool passed = reference_image_detected &&
      std::strcmp(module_path, expected_path) == 0 &&
      *reinterpret_cast<const std::uint32_t*>(kNativeHotKeyAddress) == 0x1234U &&
      *reinterpret_cast<const std::uint32_t*>(kNativeDelayTimeAddress) == 25U &&
      *reinterpret_cast<const std::uint8_t*>(kNativeEnableAutoSaveAddress) ==
          1U &&
      *reinterpret_cast<const std::uint8_t*>(kNativeEnableFastKeyAddress) ==
          1U &&
      *reinterpret_cast<const std::int32_t*>(kNativeAutoSaveSlotAddress) == 4;

  set_native_image_mapped(false);
  reset_autodll_autosave_configuration_dependencies();
  active = nullptr;
  const bool released = VirtualFree(image, 0U, MEM_RELEASE) != 0;
  return passed && released;
}

bool run_fallback_with_game_image_mapped_test() {
  using namespace autodll_autosave_configuration_test_support;
  using namespace caocao::native;

  if (autodll_reference_image_is_mapped()) return false;

  Vector vector{};
  vector.name = "unmapped-autodll";
  vector.module_result = 1U;
  vector.module_path_hex = "41";
  vector.profile_values = {1U, 0x55U, 12U, 0U, 4U};
  active = &vector;
  trace.clear();
  profile_index = 0U;

  reset_autodll_autosave_configuration_dependencies();
  auto& dependencies = autodll_autosave_configuration_dependencies();
  dependencies.get_private_profile_int = &get_private_profile_int;
  set_native_image_mapped(true);
  load_autodll_autosave_configuration_file("C:\\Game\\AutoDLL.ini");
  const auto configuration = current_autodll_autosave_configuration();

  set_native_image_mapped(false);
  reset_autodll_autosave_configuration_dependencies();
  active = nullptr;
  return configuration.enable_fast_key &&
         configuration.hot_key == 0x55U &&
         configuration.delay_time == 12U &&
         !configuration.enable_auto_save &&
         configuration.auto_save_slot == 3;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_autosave_configuration_test_support;
  if (!run_mapped_default_state_test()) return 3;
  if (!run_fallback_with_game_image_mapped_test()) return 10;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 8U) return 4;
  if (run(vectors[0]).find("trace=module:0; path= fast=0 hot=0 delay=0") ==
      std::string::npos) return 5;
  if (run(vectors[1]).find("trace=module:17; path=4175746f444c4c2e646c6c") ==
      std::string::npos) return 6;
  if (run(vectors[2]).find(
          "path=433a5c47616d655c62696e5c4175746f444c4c2e696e69 fast=1 "
          "hot=32 delay=10 autosave=1 slot=8") == std::string::npos) return 7;
  if (run(vectors[4]).find(" fast=1 hot=4660 delay=250 autosave=1 slot=9") ==
      std::string::npos) return 8;
  if (run(vectors[6]).find(" slot=9") == std::string::npos) return 9;
  std::cout << "AutoDLL autosave configuration tests passed\n";
  return 0;
}
