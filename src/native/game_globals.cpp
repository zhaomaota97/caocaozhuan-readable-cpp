#include <caocao/native/game_globals.hpp>

#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {

namespace {

std::uint32_t global_4bc014 = 0;
std::uint32_t global_4bcb88 = 0;
std::uint32_t global_48ecd4 = 0;
std::uint32_t global_4bcc48 = 0;
std::uint32_t global_4abf98 = 0x4abf98U;
std::uint32_t global_4af4bc = 0x4af4bcU;
std::uint16_t global_498074 = 0x8074U;
std::uint32_t global_4ae4c0 = 1U;
std::uint16_t global_497ae0 = 0U;
std::uint32_t global_492e20 = 0x00492e20U;
std::uint32_t global_492e08 = 0x00492e08U;
std::uint32_t global_4ae4bc = 0x004ae4bcU;
std::uint32_t global_4b69b0 = 0x004b69b0U;
std::uint32_t global_4b69b4 = 0x000069b4U;
std::uint16_t global_4b0770 = 0;
std::uint16_t global_4b0772 = 0x0772U;
std::uint8_t global_4ae4b8 = 0x5aU;
std::uint8_t global_4aab90 = 0x5aU;
std::uint8_t global_4aeb48 = 0x5aU;
std::uint8_t global_4aab78 = 0x5aU;
std::uint8_t global_4af4b8 = 0x5aU;
std::uint8_t global_4ae4d8 = 0x5aU;
std::uint8_t global_4af4a0 = 0x5aU;
std::uint8_t global_4aeb60 = 0x5aU;
std::uint8_t global_4af488 = 0x5aU;
std::uint8_t global_4a1120 = 0x5aU;
std::uint32_t global_498070 = 0;
std::uint8_t global_4b422c = 0;
std::uint8_t global_4b422d = 0;
std::uint8_t global_4ac63c = 0;
std::uint8_t global_4bcc3c = 0;
std::uint32_t global_4bccd0 = 0;
std::uint32_t global_4bd004 = 0;
std::uint32_t global_4bd044 = 0;

// The renderer keeps parallel arrays in one zero-initialized native BSS range.
// Preserve that shared address space so indexing one array cannot accidentally
// diverge from the adjacent arrays used by later reconstructed functions.
constexpr std::uint32_t kRendererBssBase = 0x004b75c0U;
constexpr std::size_t kRendererBssSize = 0x3000U;
std::array<std::uint8_t, kRendererBssSize> renderer_bss{};

constexpr std::uint32_t kClipBssBase = 0x004bd120U;
constexpr std::size_t kClipBssSize = 0x640U;
std::array<std::uint8_t, kClipBssSize> clip_bss{};

constexpr std::uint32_t kDrawPaletteBase = 0x004bd060U;
constexpr std::size_t kDrawPaletteSize = 0xC0U;
std::array<std::uint8_t, kDrawPaletteSize> draw_palette_block{};

constexpr std::uint32_t kTextConversionBlockBase = 0x004bcde8U;
constexpr std::size_t kTextConversionBlockSize = 0x101U;
std::array<std::uint8_t, kTextConversionBlockSize> text_conversion_block{};

std::uint32_t global_4bcff0 = 0;
std::uint32_t global_4bd884 = 0;
std::uint32_t global_4bcff4 = 0;
std::uint32_t global_4bcff8 = 0;
std::uint32_t global_4bcffc = 0;
std::uint32_t global_4bd000 = 0;
std::uint32_t global_4bd760 = 0;

bool renderer_bss_contains(std::uint32_t address,
                           std::size_t width) noexcept {
  const std::uint32_t delta = address - kRendererBssBase;
  return delta <= kRendererBssSize - width;
}

std::uint32_t read_renderer_u32(std::uint32_t address) noexcept {
  if (!renderer_bss_contains(address, sizeof(std::uint32_t))) return 0;
  const auto offset = static_cast<std::size_t>(address - kRendererBssBase);
  std::uint32_t value = 0;
  std::memcpy(&value, renderer_bss.data() + offset, sizeof(value));
  return value;
}

std::uint8_t read_renderer_u8(std::uint32_t address) noexcept {
  if (!renderer_bss_contains(address, sizeof(std::uint8_t))) return 0;
  return renderer_bss[static_cast<std::size_t>(address - kRendererBssBase)];
}

std::array<std::uint8_t, 0x10>
palette_bitmask_snapshot_4b78e8() noexcept {
  std::array<std::uint8_t, 0x10> snapshot{};
  const auto offset = static_cast<std::size_t>(
      0x004b78e8U - kRendererBssBase);
  std::memcpy(snapshot.data(), renderer_bss.data() + offset,
              snapshot.size());
  return snapshot;
}

void write_renderer_u32(std::uint32_t address,
                        std::uint32_t value) noexcept {
  if (!renderer_bss_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(address - kRendererBssBase);
  std::memcpy(renderer_bss.data() + offset, &value, sizeof(value));
}

bool clip_bss_contains(std::uint32_t address,
                       std::size_t width) noexcept {
  const std::uint32_t delta = address - kClipBssBase;
  return delta <= kClipBssSize - width;
}

std::uint32_t read_clip_u32(std::uint32_t address) noexcept {
  if (!clip_bss_contains(address, sizeof(std::uint32_t))) return 0;
  const auto offset = static_cast<std::size_t>(address - kClipBssBase);
  std::uint32_t value = 0;
  std::memcpy(&value, clip_bss.data() + offset, sizeof(value));
  return value;
}

void write_clip_u32(std::uint32_t address, std::uint32_t value) noexcept {
  if (!clip_bss_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(address - kClipBssBase);
  std::memcpy(clip_bss.data() + offset, &value, sizeof(value));
}

bool draw_palette_contains(std::uint32_t address,
                           std::size_t width) noexcept {
  const std::uint32_t delta = address - kDrawPaletteBase;
  return delta <= kDrawPaletteSize - width;
}

void write_draw_palette_u32(std::uint32_t address,
                            std::uint32_t value) noexcept {
  if (!draw_palette_contains(address, sizeof(value))) return;
  const auto offset = static_cast<std::size_t>(address - kDrawPaletteBase);
  std::memcpy(draw_palette_block.data() + offset, &value, sizeof(value));
}

std::uint32_t advance_address(std::uint32_t base,
                              std::uint32_t index) noexcept {
  return base + index * sizeof(std::uint32_t);
}

}  // namespace

std::uint32_t write_global_4bc014(std::uint32_t value) noexcept {
  global_4bc014 = value;
  return value;
}

std::uint32_t clear_global_4bcb88() noexcept {
  global_4bcb88 = 0;
  return 0;
}

std::uint32_t write_global_48ecd4(std::uint32_t value) noexcept {
  global_48ecd4 = value;
  return value;
}

std::uint32_t exchange_global_4bcc48(std::uint32_t value) noexcept {
  const std::uint32_t previous = global_4bcc48;
  global_4bcc48 = value;
  return previous;
}

std::uint32_t next_random_47fae7() noexcept {
  global_48ecd4 = global_48ecd4 * 0x41c64e6dU + 0x3039U;
  return (global_48ecd4 & 0x7fff0000U) >> 16U;
}

std::uint32_t random_modulo_47fb13(std::uint32_t limit) noexcept {
  if (limit <= 1U) return 0;
  return next_random_47fae7() % limit;
}

std::uint8_t random_less_than_47fb32(std::uint32_t threshold) noexcept {
  return random_modulo_47fb13(100) < threshold ? 1U : 0U;
}

void clear_initialization_globals_4297a8() noexcept {
  global_4abf98 = 0;
  global_4af4bc = 0;
  global_498074 = 0;
}

void clear_global_492e20() noexcept {
  global_492e20 = 0;
}

void clear_global_492e08() noexcept {
  global_492e08 = 0;
}

void clear_global_4ae4bc() noexcept {
  global_4ae4bc = 0;
}

std::uint16_t read_global_4b0770() noexcept {
  return global_4b0770;
}

void write_global_4b0770(std::uint16_t value) noexcept {
  global_4b0770 = value;
}

std::uint16_t read_global_word_4b0772() noexcept {
  return global_4b0772;
}

void initialize_global_pair_4b69b0() noexcept {
  global_4b69b0 = 0xffffffffU;
  global_4b69b4 = 0;
}

void clear_global_byte_4ae4b8_42b302() noexcept { global_4ae4b8 = 0; }
void clear_global_byte_4aab90_42b31b() noexcept { global_4aab90 = 0; }
void clear_global_byte_4aeb48_42b334() noexcept { global_4aeb48 = 0; }
void clear_global_byte_4aab78_42b34d() noexcept { global_4aab78 = 0; }
void clear_global_byte_4af4b8_42b366() noexcept { global_4af4b8 = 0; }
void clear_global_byte_4ae4d8_42b37f() noexcept { global_4ae4d8 = 0; }
void clear_global_byte_4af4a0_42b398() noexcept { global_4af4a0 = 0; }
void clear_global_byte_4aeb60_42b3b1() noexcept { global_4aeb60 = 0; }
void clear_global_byte_4af488_42b3ca() noexcept { global_4af488 = 0; }
void clear_global_byte_4a1120_42b3e3() noexcept { global_4a1120 = 0; }

std::uint32_t consume_global_4ae4c0() noexcept {
  const bool was_set = global_4ae4c0 != 0;
  global_4ae4c0 = 0;
  return was_set ? 1U : 0U;
}

std::uint32_t match_one_and_global_word_41f480(
    void* object, std::uint32_t expected_one,
    std::uint32_t expected_word) noexcept {
  if (expected_word != global_497ae0 || expected_one != 1U) return 0U;
  auto* const field = static_cast<std::uint8_t*>(object) + 0x14;
  field[0] = 0;
  field[1] = 0;
  field[2] = 0;
  field[3] = 0;
  return 1U;
}

std::uint32_t global_497ae0_is_not_ffff() noexcept {
  return global_497ae0 != 0xffffU ? 1U : 0U;
}

void clear_global_bit_498070_42852f(std::uint32_t bit) noexcept {
  const auto word = static_cast<std::uint16_t>(bit);
  if (word < 0x20U) {
    global_498070 &= ~(1U << (word & 0x1fU));
  }
}

void write_global_byte_4ac63c_40b900(std::uint8_t value) noexcept {
  global_4ac63c = value;
}

std::uint8_t read_global_byte_4ac63c() noexcept {
  return global_4ac63c;
}

std::uint8_t global_palette_stretch_enabled_4bcc3c() noexcept {
  return global_4bcc3c;
}

std::int32_t resolve_code_page_4836e0(std::int32_t requested) noexcept {
  global_4bd004 = 0;
  if (requested == -2) {
    global_4bd004 = 1;
    return static_cast<std::int32_t>(::GetOEMCP());
  }
  if (requested == -3) {
    global_4bd004 = 1;
    return static_cast<std::int32_t>(::GetACP());
  }
  if (requested == -4) {
    global_4bd004 = 1;
    return static_cast<std::int32_t>(global_4bccd0);
  }
  return requested;
}

bool global_byte_4ac63c_equals_3_40b922() noexcept {
  return global_4ac63c == 3;
}

std::uint32_t coordinate_within_global_limits_435cd1(
    const std::uint8_t* coordinate) noexcept {
  return coordinate[0] < global_4b422c && coordinate[1] < global_4b422d
             ? 1U
             : 0U;
}

void read_selected_surface_dimensions_47d1a5(
    std::uint32_t* width, std::uint32_t* height) noexcept {
  const std::uint32_t width_index = global_4bd044;
  *width = read_renderer_u32(
      advance_address(0x004b9220U, width_index));

  // The native function reloads the index before reading the second parallel
  // array. Keep both loads instead of assuming the global cannot change.
  const std::uint32_t height_index = global_4bd044;
  *height = read_renderer_u32(
      advance_address(0x004b9ae0U, height_index));
}

void set_selected_surface_mode_47d1ca(std::uint32_t value) noexcept {
  const std::uint32_t index = global_4bd044;
  write_renderer_u32(advance_address(0x004b88b8U, index), value);

  const std::int32_t signed_value = std::bit_cast<std::int32_t>(value);
  if (signed_value <= 3) {
    // x86 masks the CL shift count to five bits. The recovered instruction is
    // SAR on the positive constant 0x0f, after a 32-bit subtraction.
    const std::uint32_t shift_count = (3U - value) & 0x1fU;
    const std::uint32_t mask = 0x0fU >> shift_count;
    write_renderer_u32(advance_address(0x004b8278U, index), mask);
  }
}

void configure_selected_primary_surface_47d1f1(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  const std::uint32_t index = global_4bd044;
  write_renderer_u32(advance_address(0x004ba3e0U, index), state);
  if (std::bit_cast<std::int32_t>(
          read_renderer_u32(advance_address(0x004b88b8U, index))) <= 3) {
    color = (color & 0x0fU) + 0x10U;
    tail_color = (tail_color & 0x0fU) + 0x10U;
  }
  write_renderer_u32(advance_address(0x004b9c70U, index), color);
  write_renderer_u32(advance_address(0x004b93b8U, index), tail_color);
}

void configure_selected_secondary_surface_47d239(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  const std::uint32_t index = global_4bd044;
  write_renderer_u32(advance_address(0x004b75c0U, index), state);
  if (std::bit_cast<std::int32_t>(
          read_renderer_u32(advance_address(0x004b88b8U, index))) <= 3) {
    color = (color & 0x0fU) + 0x10U;
    tail_color = (tail_color & 0x0fU) + 0x10U;
  }
  write_renderer_u32(advance_address(0x004b80e8U, index), color);
  write_renderer_u32(advance_address(0x004b8408U, index), tail_color);
}

void calculate_selected_surface_clip_47d281(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height) noexcept {
  const std::uint32_t index = global_4bd044;
  const std::uint32_t x_offset = read_renderer_u32(
      0x004b8598U + index * 2U * sizeof(std::uint32_t));
  const std::uint32_t y_offset = read_renderer_u32(
      0x004b859cU + index * 2U * sizeof(std::uint32_t));

  const std::uint32_t left = static_cast<std::uint32_t>(x) + x_offset;
  write_clip_u32(advance_address(0x004bd120U, index * 4U),
                 std::bit_cast<std::int32_t>(left) < 0 ? 0U : left);

  const std::uint32_t right = x_offset + static_cast<std::uint32_t>(width);
  const std::uint32_t right_bound =
      read_renderer_u32(advance_address(0x004b9220U, index)) - 1U;
  write_clip_u32(advance_address(0x004bd128U, index * 4U),
                 std::bit_cast<std::int32_t>(right) <
                         std::bit_cast<std::int32_t>(right_bound)
                     ? right
                     : right_bound);

  const std::uint32_t top = static_cast<std::uint32_t>(y) + y_offset;
  write_clip_u32(advance_address(0x004bd124U, index * 4U),
                 std::bit_cast<std::int32_t>(top) < 0 ? 0U : top);

  const std::uint32_t bottom = y_offset + static_cast<std::uint32_t>(height);
  const std::uint32_t bottom_bound =
      read_renderer_u32(advance_address(0x004b9ae0U, index)) - 1U;
  write_clip_u32(advance_address(0x004bd12cU, index * 4U),
                 std::bit_cast<std::int32_t>(bottom) <
                         std::bit_cast<std::int32_t>(bottom_bound)
                     ? bottom
                     : bottom_bound);
}

std::uint32_t selected_surface_pixel_address_47d308(
    std::uint32_t offset, std::uint32_t y) noexcept {
  const std::uint32_t index = global_4bd044;
  if (std::bit_cast<std::int32_t>(
          read_renderer_u32(advance_address(0x004b8a48U, index))) >= 0) {
    y = read_renderer_u32(advance_address(0x004b9ae0U, index)) - y + 15U;
  }
  const std::uint32_t width =
      read_renderer_u32(advance_address(0x004b9220U, index));
  return width * y + offset + read_renderer_u32(0x004ba21cU);
}

void expand_draw_palette_47d38d(
    std::uint32_t ignored, std::int32_t count,
    const std::uint8_t* source) noexcept {
  (void)ignored;
  global_4bd760 = std::bit_cast<std::uint32_t>(count);
  if (read_renderer_u32(advance_address(0x004b88b8U, global_4bd044)) != 7U) {
    std::uint32_t remaining =
        static_cast<std::uint32_t>(count) << 2U;
    std::size_t source_offset = 0;
    std::size_t destination_offset = 0;
    while (remaining != 0) {
      const std::uint8_t packed = source[source_offset++];
      draw_palette_block[destination_offset++] =
          static_cast<std::uint8_t>((packed >> 4U) + 0x10U);
      draw_palette_block[destination_offset++] =
          static_cast<std::uint8_t>((packed & 0x0fU) + 0x10U);
      --remaining;
    }
    return;
  }
  const std::uint32_t byte_count =
      static_cast<std::uint32_t>(count) << 3U;
  if (byte_count != 0) {
    move_bytes_4807f0(draw_palette_block.data(), source, byte_count);
  }
}

void expand_palette_bitmask_47d723(std::uint32_t bits) noexcept {
  const std::uint32_t index = global_4bd044;
  const std::uint32_t mode =
      read_renderer_u32(advance_address(0x004ba3e0U, index));
  const std::uint32_t primary =
      read_renderer_u32(advance_address(0x004b9c70U, index));
  const std::uint32_t tail =
      read_renderer_u32(advance_address(0x004b93b8U, index));
  const std::uint32_t set_value = mode == 5U ? tail : primary;
  const std::uint32_t clear_value = mode == 5U
      ? primary
      : (mode == 4U ? 0U : tail);
  for (std::uint32_t bit = 0; bit < 16U; ++bit) {
    const auto address = 0x004b78e8U + bit;
    const auto offset =
        static_cast<std::size_t>(address - kRendererBssBase);
    renderer_bss[offset] = static_cast<std::uint8_t>(
        (bits & 0x8000U) != 0U ? set_value : clear_value);
    bits <<= 1U;
  }
}

void reset_differential_draw_palette_state() noexcept {
  draw_palette_block.fill(0);
  global_4bd760 = 0;
}

void clear_text_conversion_state_483790() noexcept {
  text_conversion_block.fill(0);
  global_4bcff0 = 0;
  global_4bd884 = 0;
  global_4bcff4 = 0;
  global_4bcff8 = 0;
  global_4bcffc = 0;
  global_4bd000 = 0;
}

std::uint8_t text_conversion_byte_4bcde8(std::size_t index) noexcept {
  return index < text_conversion_block.size() ? text_conversion_block[index] : 0;
}

void set_differential_global_value(std::uint32_t address,
                                   std::uint32_t value) noexcept {
  if (address == 0x004b68c8U) {
    set_differential_native_object_value(address, value);
    return;
  }
  if ((address >= 0x00498060U && address < 0x0049806fU) ||
      (address >= 0x0049cf68U && address < 0x0049ef68U) ||
      address == 0x0049cee4U) {
    set_differential_game_status_value(address, value);
    return;
  }
  if ((address >= 0x0049efb0U && address < 0x0049efbfU) ||
      (address >= 0x0049159aU && address < 0x0049179aU) ||
      (address >= 0x004b6cf0U && address < 0x004b74f0U)) {
    set_differential_game_lookup_value(address, value);
    return;
  }
  if (address >= 0x004b6930U && address < 0x004b69a9U) {
    set_differential_fixed_six_stride_value(address, value);
    return;
  }
  if (address >= 0x00492f38U && address < 0x00492f82U) {
    set_differential_fixed_text_layout_value(address, value);
    return;
  }
  if (address >= 0x004ba3c0U && address < 0x004ba3e0U) {
    set_differential_input_queue_value(address, value);
    return;
  }
  if (renderer_bss_contains(address, sizeof(value))) {
    write_renderer_u32(address, value);
    return;
  }
  if (clip_bss_contains(address, sizeof(value))) {
    write_clip_u32(address, value);
    return;
  }
  if (draw_palette_contains(address, sizeof(value))) {
    write_draw_palette_u32(address, value);
    return;
  }
  if (address >= kTextConversionBlockBase &&
      address - kTextConversionBlockBase <=
          kTextConversionBlockSize - sizeof(value)) {
    const auto offset = static_cast<std::size_t>(
        address - kTextConversionBlockBase);
    std::memcpy(text_conversion_block.data() + offset, &value, sizeof(value));
    return;
  }
  switch (address) {
    case 0x0048ecd4U: global_48ecd4 = value; break;
    case 0x004ae4c0U: global_4ae4c0 = value; break;
    case 0x00497ae0U: global_497ae0 = static_cast<std::uint16_t>(value); break;
    case 0x00498070U: global_498070 = value; break;
    case 0x004b0770U: global_4b0770 = static_cast<std::uint16_t>(value); break;
    case 0x004b422cU:
      global_4b422c = static_cast<std::uint8_t>(value);
      global_4b422d = static_cast<std::uint8_t>(value >> 8U);
      break;
    case 0x004b422dU: global_4b422d = static_cast<std::uint8_t>(value); break;
    case 0x004ac63cU: global_4ac63c = static_cast<std::uint8_t>(value); break;
    case 0x004bcc3cU: global_4bcc3c = static_cast<std::uint8_t>(value); break;
    case 0x004bccd0U: global_4bccd0 = value; break;
    case 0x004bd004U: global_4bd004 = value; break;
    case 0x004bd044U: global_4bd044 = value; break;
    case 0x004bcff0U: global_4bcff0 = value; break;
    case 0x004bd884U: global_4bd884 = value; break;
    case 0x004bcff4U: global_4bcff4 = value; break;
    case 0x004bcff8U: global_4bcff8 = value; break;
    case 0x004bcffcU: global_4bcffc = value; break;
    case 0x004bd000U: global_4bd000 = value; break;
    case 0x004bc01cU:
    case 0x004bc020U:
    case 0x004bc024U:
      set_differential_input_queue_value(address, value);
      break;
    default: break;
  }
}

GlobalStateSnapshot global_state_snapshot() noexcept {
  return {global_4bc014, global_4bcb88, global_48ecd4, global_4bcc48,
          global_4abf98, global_4af4bc, global_498074, global_4ae4c0,
          global_497ae0, global_492e20, global_492e08, global_4ae4bc,
          global_4b69b0, global_4b69b4, global_4b0770, global_4b0772,
          global_4ae4b8, global_4aab90, global_4aeb48, global_4aab78,
          global_4af4b8, global_4ae4d8, global_4af4a0, global_4aeb60,
          global_4af488, global_4a1120, global_498070, global_4b422c,
          global_4b422d, global_4ac63c, global_4bcc3c,
          global_4bccd0, global_4bd004,
          fixed_six_stride_state_snapshot(),
          fixed_text_layout_state_snapshot()};
}

RendererGlobalSnapshot renderer_global_state_snapshot() noexcept {
  const std::uint32_t index = global_4bd044;
  return {index,
          read_renderer_u32(advance_address(0x004b9220U, index)),
          read_renderer_u32(advance_address(0x004b9ae0U, index)),
          read_renderer_u32(advance_address(0x004b88b8U, index)),
          read_renderer_u32(advance_address(0x004b8278U, index)),
          read_renderer_u32(advance_address(0x004ba3e0U, index)),
          read_renderer_u32(advance_address(0x004b75c0U, index)),
          read_renderer_u32(advance_address(0x004b9c70U, index)),
          read_renderer_u32(advance_address(0x004b93b8U, index)),
          read_renderer_u32(advance_address(0x004b80e8U, index)),
          read_renderer_u32(advance_address(0x004b8408U, index)),
          read_clip_u32(advance_address(0x004bd120U, index * 4U)),
          read_clip_u32(advance_address(0x004bd124U, index * 4U)),
          read_clip_u32(advance_address(0x004bd128U, index * 4U)),
          read_clip_u32(advance_address(0x004bd12cU, index * 4U)),
          read_renderer_u32(advance_address(0x004b8a48U, index)),
          read_renderer_u32(0x004ba21cU),
          draw_palette_block,
          global_4bd760,
          text_conversion_block,
          global_4bcff0,
          global_4bd884,
          global_4bcff4,
          global_4bcff8,
          global_4bcffc,
          global_4bd000,
          palette_bitmask_snapshot_4b78e8()};
}

}  // namespace caocao::native
