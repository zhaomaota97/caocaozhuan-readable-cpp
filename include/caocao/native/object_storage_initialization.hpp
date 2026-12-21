#pragma once

#include <cstdint>

namespace caocao::native {

using ObjectRangeCallback = void*(__fastcall*)(void* object, void* unused_edx);
using ObjectRangeRepeatEntry = void(__stdcall*)(
    void* cursor, std::uint32_t stride, std::int32_t count,
    ObjectRangeCallback callback) noexcept;
using ObjectIdentityEntry = void*(__fastcall*)(
    void* object, void* unused_edx) noexcept;

struct ObjectStorageInitializationDependencies {
  ObjectRangeRepeatEntry repeat_range;
  ObjectIdentityEntry identity;
};

ObjectStorageInitializationDependencies&
object_storage_initialization_dependencies() noexcept;
void reset_object_storage_initialization_dependencies() noexcept;

// Native function 0x0044F8A0. Repeatedly invoke the fixed identity callback
// 250 times from receiver +0x19 with a five-byte stride, invoke identity at
// receiver +0x508, write zero to receiver +0x520 and +0x14, then return the
// original receiver.
void* __fastcall initialize_object_storage_44f8a0(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
