#include <caocao/native/memory_copy.hpp>

#include <cstring>

namespace caocao::native {

void copy_bytes(const void* source, void* destination,
                       std::uint32_t size) noexcept {
  move_bytes_copy_bytes(destination, source, size);
}

void* move_bytes_copy_bytes(void* destination, const void* source,
                        std::uint32_t size) noexcept {
  return std::memmove(destination, source, size);
}

void* move_bytes_notice_record_text_dependencies(void* destination, const void* source,
                        std::uint32_t size) noexcept {
  return std::memmove(destination, source, size);
}

}  // namespace caocao::native
