#pragma once

#include <cstdint>

namespace caocao::native {

using ConfigurationConstructEntry = void (__fastcall*)(void* object, void*);
using ConfigurationOpenEntry = std::intptr_t (__fastcall*)(
    void* object, void*, void* instance, void* parent) noexcept;
using ConfigurationDestroyEntry = void (__fastcall*)(void* object, void*);

struct ConfigurationDialogSequenceDependencies {
  ConfigurationConstructEntry construct_configuration_dialog_sequence_dependencies;
  ConfigurationOpenEntry open_configuration_dialog_sequence_dependencies;
  ConfigurationDestroyEntry destroy_configuration_dialog_sequence_dependencies;
};

ConfigurationDialogSequenceDependencies&
configuration_dialog_sequence_dependencies() noexcept;
void reset_configuration_dialog_sequence_dependencies() noexcept;

// Native function 0x0046838C. Construct the 0xEA4-byte nested text-layout
// object on the stack, open the configuration dialog with the caller's
// instance/parent arguments and destroy the object after the modal returns.
void __cdecl run_configuration_dialog(
    void* instance, void* parent) noexcept;

}  // namespace caocao::native
