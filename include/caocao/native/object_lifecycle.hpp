#pragma once

#include <cstdint>

namespace caocao::native {

using ObjectConstructor = void* (__fastcall*)(void*);
using ObjectDestructor = void (__fastcall*)(void*);

void destroy_object_range_reverse_construct_object_range_forward(
    void* end, std::uint32_t stride, std::int32_t count,
    ObjectDestructor destroy) noexcept;

void construct_object_range_forward(
    void* base, std::uint32_t stride, std::int32_t count,
    ObjectConstructor construct, ObjectDestructor destroy);

void destroy_object_range_reverse_default_destroy_action_objects(
    void* base, std::uint32_t stride, std::int32_t count,
    ObjectDestructor destroy);

}  // namespace caocao::native
