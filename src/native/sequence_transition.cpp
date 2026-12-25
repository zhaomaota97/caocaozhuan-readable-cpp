#include <caocao/native/sequence_transition.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/file_open.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_message_dialog.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/sequence_runtime.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/startup_notice_control.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kEvenNameAddress = 0x0048b390U;
constexpr std::uintptr_t kOddNameAddress = 0x0048b3a0U;

std::array<char, 16> even_name_fallback = {
    'R', '_', 'x', 'x', '.', 'E', 'E', 'X', 0};
std::array<char, 16> odd_name_fallback = {
    'S', '_', 'x', 'x', '.', 'E', 'E', 'X', 0};

std::array<char, 16>& even_name_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<char, 16>*>(kEvenNameAddress);
  }
  return even_name_fallback;
}

std::array<char, 16>& odd_name_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<char, 16>*>(kOddNameAddress);
  }
  return odd_name_fallback;
}

constexpr char kOpenError[] = {
    static_cast<char>(0xB6), static_cast<char>(0xC1), static_cast<char>(0xC8),
    static_cast<char>(0xA1), static_cast<char>(0xBE), static_cast<char>(0xE7),
    static_cast<char>(0xB1), static_cast<char>(0xBE), static_cast<char>(0xD7),
    static_cast<char>(0xCA), static_cast<char>(0xC1), static_cast<char>(0xCF),
    '"', '%', 's', '"', static_cast<char>(0xCA), static_cast<char>(0xA7),
    static_cast<char>(0xB0), static_cast<char>(0xDC), static_cast<char>(0xA1),
    static_cast<char>(0xA3), 0, 0};

constexpr char kReadError[] = {
    static_cast<char>(0xB6), static_cast<char>(0xC1), static_cast<char>(0xC8),
    static_cast<char>(0xA1), static_cast<char>(0xBE), static_cast<char>(0xE7),
    static_cast<char>(0xB1), static_cast<char>(0xBE), static_cast<char>(0xD7),
    static_cast<char>(0xCA), static_cast<char>(0xC1), static_cast<char>(0xCF),
    '"', '%', 's', '"', static_cast<char>(0xCA), static_cast<char>(0xA7),
    static_cast<char>(0xB0), static_cast<char>(0xDC), static_cast<char>(0xA1),
    static_cast<char>(0xA3), 0, 0};

constexpr char kAllocationError[] = {
    static_cast<char>(0xC4), static_cast<char>(0xDA), static_cast<char>(0xB4),
    static_cast<char>(0xE6), static_cast<char>(0xB2), static_cast<char>(0xBB),
    static_cast<char>(0xD7), static_cast<char>(0xE3), static_cast<char>(0xA1),
    static_cast<char>(0xA3), 0, 0, 0, 0, 0, 0};

std::uint32_t default_open_file(
    void* handle, const char* path, std::uint16_t mode) noexcept {
  return reinterpret_cast<NativeFileHandle*>(handle)
      ->open_file_with_retry(path, mode);
}

std::uint32_t default_file_size(void* handle) noexcept {
  return file_size(handle, nullptr);
}

std::uint32_t default_swap_allocator_retry(std::uint32_t value) noexcept {
  return exchange_global(value);
}

std::uint32_t default_allocate(std::uint32_t size) noexcept {
  return allocate_heap_block_default_allocate(size);
}

std::uint32_t default_read_file(
    void* handle, std::uint32_t offset, void* buffer,
    std::uint32_t size) noexcept {
  return forward_default_read_at(
      handle, nullptr, offset,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(buffer)),
      size);
}

std::uint32_t default_close_handle(void* handle) noexcept {
  return close_owned_handle(
      static_cast<std::uint32_t*>(handle));
}

std::uint32_t default_load_sequence(
    std::uint8_t* sequence, const std::uint8_t* record) noexcept {
  return load_sequence_record(sequence, nullptr, record);
}

std::uint32_t default_release_handle(void* handle) noexcept {
  return release_owned_handle(
      static_cast<std::uint32_t*>(handle));
}

void default_free_block(std::uint32_t block) noexcept {
  free_heap_block_default_free_heap_block(block);
}

void default_show_error(
    const char* text, const char* filename) noexcept {
  if (text == kAllocationError) {
    show_native_error_message(text);
  } else {
    show_native_error_message(text, filename);
  }
}

constexpr SequenceTransitionDependencies kDefaultDependencies = {
    &default_open_file,
    &default_file_size,
    &default_swap_allocator_retry,
    &default_allocate,
    &default_read_file,
    &default_close_handle,
    &default_load_sequence,
    &default_release_handle,
    &default_free_block,
    &default_show_error,
};

SequenceTransitionDependencies dependencies = kDefaultDependencies;

char decimal_digit(std::uint32_t value) noexcept {
  return static_cast<char>('0' + value);
}

void update_names(std::uint32_t first, std::uint32_t second) noexcept {
  auto& even_name = even_name_storage();
  auto& odd_name = odd_name_storage();
  even_name[2] = decimal_digit(first);
  even_name[3] = decimal_digit(second);
  odd_name[2] = decimal_digit(first);
  odd_name[3] = decimal_digit(second);
}

}  // namespace

SequenceTransitionDependencies& sequence_transition_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_transition_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::array<char, 16>& sequence_transition_even_name() noexcept {
  return even_name_storage();
}

std::array<char, 16>& sequence_transition_odd_name() noexcept {
  return odd_name_storage();
}

std::uint32_t __cdecl refresh_sequence_record() noexcept {
  auto& access = sequence_transition_dependencies();
  std::array<std::uint32_t, 1> handle{0U};

  const auto first_byte =
      field_u8_refresh_sequence_record(global_state());
  const auto second_byte =
      field_u8_refresh_sequence_record(global_state());
  update_names(first_byte / 0x14U,
               (second_byte % 0x14U) / 2U);
  const auto selector =
      field_u8_refresh_sequence_record(global_state());
  auto& even_name = even_name_storage();
  auto& odd_name = odd_name_storage();
  const char* const name = (selector & 1U) == 0U
                               ? even_name.data()
                               : odd_name.data();

  if (access.open_file(handle.data(), name, 0U) == 0U) {
    access.show_error(kOpenError, name);
    (void)access.release_handle(handle.data());
    return 0U;
  }

  const auto size = access.file_size(handle.data());
  const auto previous_retry = access.swap_allocator_retry(0U);
  const auto allocation = access.allocate(size);
  (void)access.swap_allocator_retry(previous_retry);
  if (allocation == 0U) {
    access.show_error(kAllocationError, nullptr);
    (void)access.release_handle(handle.data());
    return 0U;
  }

  auto* const record = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(allocation));
  const auto read_count =
      access.read_file(handle.data(), 0U, record, size);
  (void)access.close_handle(handle.data());
  if (read_count == size &&
      access.load_sequence(
          fixed_scene_state().data(), record) != 0U) {
    (void)access.release_handle(handle.data());
    return 1U;
  }

  access.free_block(allocation);
  access.show_error(kReadError, name);
  (void)access.release_handle(handle.data());
  return 0U;
}

}  // namespace caocao::native
