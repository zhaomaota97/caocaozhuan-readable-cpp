#pragma once

#include <cstdint>

namespace caocao::native {

using DialogBoxParamAEntry = std::intptr_t (__stdcall*)(
    void* instance, const char* template_name, void* parent,
    void* dialog_procedure, std::intptr_t parameter) noexcept;

void set_dialog_box_param_a_entry(DialogBoxParamAEntry entry) noexcept;
DialogBoxParamAEntry dialog_box_param_a_entry() noexcept;
std::intptr_t __fastcall open_configuration_dialog_4680b2(
    void* object, void*, void* instance, void* parent) noexcept;
std::intptr_t __fastcall open_alternative_dialog_46a9cd(
    void* object, void*, void* instance, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_479f5f(
    void* object, void*, void* instance, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_46b799(
    void* object, void*, void* instance, void* parent) noexcept;
std::intptr_t __fastcall open_dialog_46c030(
    void* object, void*, void* instance, void* parent) noexcept;

}  // namespace caocao::native
