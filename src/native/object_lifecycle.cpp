#include <caocao/native/object_lifecycle.hpp>

#include <cstddef>

namespace caocao::native {

void destroy_object_range_reverse_construct_object_range_forward(
    void* end, std::uint32_t stride, std::int32_t count,
    ObjectDestructor destroy) noexcept {
  auto* current = static_cast<std::uint8_t*>(end);
  while (count > 0) {
    current -= stride;
    destroy(current);
    --count;
  }
}

void construct_object_range_forward(
    void* base, std::uint32_t stride, std::int32_t count,
    ObjectConstructor construct, ObjectDestructor destroy) {
  auto* current = static_cast<std::uint8_t*>(base);
  std::int32_t constructed = 0;
  try {
    while (constructed < count) {
      construct(current);
      current += stride;
      ++constructed;
    }
  } catch (...) {
    destroy_object_range_reverse_construct_object_range_forward(
        current, stride, constructed, destroy);
    throw;
  }
}

void destroy_object_range_reverse_default_destroy_action_objects(
    void* base, std::uint32_t stride, std::int32_t count,
    ObjectDestructor destroy) {
  auto* current = static_cast<std::uint8_t*>(base);
  if (count > 0) {
    current += static_cast<std::size_t>(count) * stride;
  }
  std::int32_t remaining = count;
  try {
    while (remaining > 0) {
      --remaining;
      current -= stride;
      destroy(current);
    }
  } catch (...) {
    destroy_object_range_reverse_construct_object_range_forward(
        current, stride, remaining, destroy);
    throw;
  }
}

}  // namespace caocao::native
