#include <caocao/native/object_storage_initialization.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

void* __fastcall default_identity(void* object, void*) noexcept {
  return reinterpret_cast<void*>(identity_and_return_44f940(object));
}

void __stdcall default_repeat_range(
    void* cursor, std::uint32_t stride, std::int32_t count,
    ObjectRangeCallback callback) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(cursor);
  while (--count >= 0) {
    (void)callback(bytes, nullptr);
    bytes += stride;
  }
}

constexpr ObjectStorageInitializationDependencies kDefaultDependencies = {
    &default_repeat_range,
    &default_identity,
};

ObjectStorageInitializationDependencies dependencies = kDefaultDependencies;

}  // namespace

ObjectStorageInitializationDependencies&
object_storage_initialization_dependencies() noexcept {
  return dependencies;
}

void reset_object_storage_initialization_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* __fastcall initialize_object_storage_44f8a0(
    void* object, void* unused_edx) noexcept {
  auto& hooks = object_storage_initialization_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(object);
  hooks.repeat_range(bytes + 0x19, 5U, 0xFA, hooks.identity);
  (void)hooks.identity(bytes + 0x508, unused_edx);

  const std::uint32_t zero = 0;
  std::memcpy(bytes + 0x520, &zero, sizeof(zero));
  std::memcpy(bytes + 0x14, &zero, sizeof(zero));
  return object;
}

}  // namespace caocao::native
