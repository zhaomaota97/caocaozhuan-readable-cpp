#pragma once

#include <cstdint>

namespace caocao::native {

using ConfigurationConstructEntry = void (__fastcall*)(void* object, void*);
using ConfigurationOpenEntry = std::intptr_t (__fastcall*)(
    void* object, void*, void* instance, void* parent) noexcept;
using ConfigurationDestroyEntry = void (__fastcall*)(void* object, void*);

struct ConfigurationDialogSequenceDependencies {
  ConfigurationConstructEntry construct_472cb0;
  ConfigurationOpenEntry open_4680b2;
  ConfigurationDestroyEntry destroy_472de0;
};

ConfigurationDialogSequenceDependencies&
configuration_dialog_sequence_dependencies() noexcept;
void reset_configuration_dialog_sequence_dependencies() noexcept;

// Native function 0x0046838C. Construct the 0xEA4-byte nested text-layout
// object on the stack, open the configuration dialog with the caller's
// instance/parent arguments and destroy the object after the modal returns.
void __cdecl run_configuration_dialog_46838c(
    void* instance, void* parent) noexcept;

}  // namespace caocao::native
