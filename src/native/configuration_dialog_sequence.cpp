#include <caocao/native/configuration_dialog_sequence.hpp>

#include <caocao/native/composite_constructors.hpp>
#include <caocao/native/dialog_entry.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

void __fastcall default_construct(void* object, void*) noexcept {
  (void)construct_nested_text_layout(object, nullptr);
}

std::intptr_t __fastcall default_open(
    void* object, void*, void* instance, void* parent) noexcept {
  return open_configuration_dialog(object, nullptr, instance, parent);
}

void __fastcall default_destroy(void* object, void*) noexcept {
  destroy_nested_text_layout(object, nullptr);
}

constexpr ConfigurationDialogSequenceDependencies kDefaultDependencies = {
    &default_construct,
    &default_open,
    &default_destroy,
};

ConfigurationDialogSequenceDependencies dependencies = kDefaultDependencies;

}  // namespace

ConfigurationDialogSequenceDependencies&
configuration_dialog_sequence_dependencies() noexcept {
  return dependencies;
}

void reset_configuration_dialog_sequence_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl run_configuration_dialog(
    void* instance, void* parent) noexcept {
  auto& access = configuration_dialog_sequence_dependencies();
  std::array<std::uint8_t, 0xEA4> object;
  access.construct_configuration_dialog_sequence_dependencies(object.data(), nullptr);
  (void)access.open_configuration_dialog_sequence_dependencies(object.data(), nullptr, instance, parent);
  access.destroy_configuration_dialog_sequence_dependencies(object.data(), nullptr);
}

}  // namespace caocao::native
