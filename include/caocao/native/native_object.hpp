#pragma once

#include <cstdint>

namespace caocao::native {

std::uint32_t global_object_count_4b68c8() noexcept;
void set_native_object_count_4b68c8(std::uint32_t value) noexcept;
void decrement_native_object_count_4b68c8() noexcept;

void* initialize_native_object_462765(void* object) noexcept;
std::uint32_t lookup_linked_list_value_462650(
    const void* head, std::uint32_t key, std::uint32_t* output) noexcept;
void* initialize_text_object_40e290(void* object) noexcept;
void* initialize_native_subobject_472820(void* object) noexcept;
void* initialize_native_layout_object_463bad(void* object) noexcept;
void* initialize_window_image_object_463322(void* object) noexcept;
void* initialize_text_layout_object_40e250(void* object) noexcept;
void* initialize_text_base_object_40e210(void* object) noexcept;
void* initialize_text_subobject_40e410(void* object) noexcept;
void* initialize_text_composite_40e3e0(void* object) noexcept;
void* initialize_control_window_418ae0(void* object) noexcept;
void* initialize_text_window_base_40df70(void* object) noexcept;
void* initialize_text_window_object_40e0b0(void* object) noexcept;
void* initialize_text_layout_object_472940(void* object) noexcept;
void* initialize_layout_object_472b40(void* object) noexcept;
void* initialize_text_composite_472ed0(void* object) noexcept;
void* initialize_text_layout_object_473060(void* object) noexcept;
void* initialize_vtable_object_475600(void* object) noexcept;
void* initialize_layout_object_475750(void* object) noexcept;
void* initialize_layout_object_475770(void* object) noexcept;
void* initialize_layout_object_475810(void* object) noexcept;
void* initialize_text_layout_object_43e410(void* object) noexcept;
void* initialize_text_composite_43e340(void* object) noexcept;
void* initialize_text_composite_5f6b0(void* object) noexcept;
void __fastcall destroy_text_composite_5f720(void* object) noexcept;
void* initialize_text_layout_object_473030(void* object) noexcept;

void set_differential_native_object_value(std::uint32_t address,
                                          std::uint32_t value) noexcept;

}  // namespace caocao::native
