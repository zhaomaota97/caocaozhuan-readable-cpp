#include <caocao/native/memory_copy.hpp>

#include <cstring>

namespace caocao::native {

void copy_bytes_47fcfd(const void* source, void* destination,
                       std::uint32_t size) noexcept {
  move_bytes_4819e0(destination, source, size);
}

void* move_bytes_4819e0(void* destination, const void* source,
                        std::uint32_t size) noexcept {
  return std::memmove(destination, source, size);
}

void* move_bytes_4807f0(void* destination, const void* source,
                        std::uint32_t size) noexcept {
  return std::memmove(destination, source, size);
}

}  // namespace caocao::native
