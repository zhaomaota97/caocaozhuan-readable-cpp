#include <caocao/native/session_dialog_layout.hpp>

#include <caocao/native/scalar_fields.hpp>

namespace caocao::native {

std::uint32_t session_item_column(
    const void* object, std::uint32_t item) noexcept {
  const auto index = find_indexed_byte_session_item_column(object, item);
  return static_cast<std::uint32_t>(index % 7U) * 0x38U + 8U;
}

std::uint32_t session_item_row(
    const void* object, std::uint32_t item) noexcept {
  const auto index = find_indexed_byte_session_item_column(object, item);
  return static_cast<std::uint32_t>(index / 7U) * 0x48U + 8U;
}

std::uint32_t session_drawable_column(
    const void* object, std::uint32_t item) noexcept {
  const auto index = find_indexed_byte_session_item_column(object, item);
  return static_cast<std::uint32_t>(index % 7U) * 0x38U + 8U;
}

std::uint32_t session_drawable_row(
    const void* object, std::uint32_t item) noexcept {
  const auto index = find_indexed_byte_session_item_column(object, item);
  return static_cast<std::uint32_t>(index / 7U) * 0x48U + 8U;
}

}  // namespace caocao::native
