#include <caocao/native/lzss.hpp>

#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kEndOfInput = 0xFFFFFFFFU;
constexpr char kFileOpenError[] = "File%sOpenErr";
constexpr std::uintptr_t kNativeBitCache = 0x00497AE4U;
constexpr std::uintptr_t kNativeBitCount = 0x00497AE8U;
constexpr std::uintptr_t kNativeCursor = 0x00497AECU;
constexpr std::uintptr_t kNativeBuffer = 0x00497AF0U;
constexpr std::uintptr_t kNativeRemaining = 0x00497AF4U;

LzssInputState input_state{};

std::uint8_t& bit_cache() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t*>(kNativeBitCache);
  }
  return input_state.bit_cache;
}

std::uint8_t& bit_count() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t*>(kNativeBitCount);
  }
  return input_state.bit_count;
}

std::uint32_t& remaining_bytes() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeRemaining);
  }
  return input_state.remaining;
}

std::uint8_t* load_pointer(std::uintptr_t address) noexcept {
  std::uint8_t* value = nullptr;
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return value;
}

void store_pointer(std::uintptr_t address, std::uint8_t* value) noexcept {
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

std::uint8_t* input_buffer() noexcept {
  if (native_image_is_mapped()) {
    return load_pointer(kNativeBuffer);
  }
  return input_state.buffer.data();
}

std::uint8_t* input_cursor() noexcept {
  if (native_image_is_mapped()) {
    return load_pointer(kNativeCursor);
  }
  return input_state.buffer.data() + input_state.cursor;
}

void store_input_cursor(std::uint8_t* cursor) noexcept {
  if (native_image_is_mapped()) {
    store_pointer(kNativeCursor, cursor);
    return;
  }
  input_state.cursor = static_cast<std::uint32_t>(
      cursor - input_state.buffer.data());
}

bool __fastcall open_resource_failed(
    void*, void*, const char*, std::int32_t) noexcept {
  return false;
}

std::uint32_t __fastcall read_resource_failed(
    void*, void*, void*, std::uint32_t) noexcept {
  return 0;
}

void __fastcall seek_resource_failed(
    void*, void*, std::int32_t, std::int32_t) noexcept {}

void __fastcall read_resource_at(
    void* resource, void*, std::int32_t offset, void* buffer,
    std::uint32_t size) noexcept {
  get_lzss_seek_entry()(resource, nullptr, offset, 0);
  (void)get_lzss_read_entry()(resource, nullptr, buffer, size);
}

std::uint32_t __cdecl ignore_diagnostic(
    std::int32_t, const char*, const char*) noexcept {
  return 0;
}

LzssOpenEntry open_entry = &open_resource_failed;
LzssReadEntry read_entry = &read_resource_failed;
LzssSeekEntry seek_entry = &seek_resource_failed;
LzssReadAtEntry read_at_entry = &read_resource_at;
LzssDiagnosticEntry diagnostic_entry = &ignore_diagnostic;

std::uint32_t read_big_endian_32(
    const std::uint8_t* bytes) noexcept {
  return (static_cast<std::uint32_t>(bytes[0]) << 24U) |
         (static_cast<std::uint32_t>(bytes[1]) << 16U) |
         (static_cast<std::uint32_t>(bytes[2]) << 8U) |
         static_cast<std::uint32_t>(bytes[3]);
}

}  // namespace

void set_lzss_open_entry(LzssOpenEntry entry) noexcept {
  open_entry = entry;
}

LzssOpenEntry get_lzss_open_entry() noexcept {
  return open_entry;
}

void set_lzss_read_entry(LzssReadEntry entry) noexcept {
  read_entry = entry;
}

LzssReadEntry get_lzss_read_entry() noexcept {
  return read_entry;
}

void set_lzss_seek_entry(LzssSeekEntry entry) noexcept {
  seek_entry = entry;
}

LzssSeekEntry get_lzss_seek_entry() noexcept {
  return seek_entry;
}

void set_lzss_read_at_entry(LzssReadAtEntry entry) noexcept {
  read_at_entry = entry;
}

LzssReadAtEntry get_lzss_read_at_entry() noexcept {
  return read_at_entry;
}

void set_lzss_diagnostic_entry(LzssDiagnosticEntry entry) noexcept {
  diagnostic_entry = entry;
}

LzssDiagnosticEntry get_lzss_diagnostic_entry() noexcept {
  return diagnostic_entry;
}

const LzssInputState& lzss_input_state() noexcept {
  return input_state;
}

void reset_lzss_input_state() noexcept {
  if (!native_image_is_mapped()) input_state = {};
}

std::uint32_t read_lzss_byte(void* resource) noexcept {
  if (remaining_bytes() == 0U) {
    auto* const buffer = input_buffer();
    remaining_bytes() = get_lzss_read_entry()(
        resource, nullptr, buffer,
        static_cast<std::uint32_t>(input_state.buffer.size()));
    if (static_cast<std::int32_t>(remaining_bytes()) < 1) {
      return kEndOfInput;
    }
    store_input_cursor(buffer);
  }

  --remaining_bytes();
  auto* const cursor = input_cursor();
  const auto value = *cursor;
  store_input_cursor(cursor + 1);
  return value;
}

std::int32_t read_lzss_bits(
    void* resource, std::int32_t count) noexcept {
  std::uint32_t result = 0;
  for (;;) {
    const auto original_count = count;
    --count;
    if (original_count == 0) return static_cast<std::int32_t>(result);
    if (bit_count() == 0U) {
      const auto value = read_lzss_byte(resource);
      if (value == kEndOfInput) return -1;
      bit_cache() = static_cast<std::uint8_t>(value);
      bit_count() = 8;
    }
    --bit_count();
    result = result * 2U +
             ((bit_cache() & 0x80U) != 0U ? 1U : 0U);
    bit_cache() = static_cast<std::uint8_t>(bit_cache() << 1U);
  }
}

std::int32_t read_lzss_code(void* resource) noexcept {
  std::uint32_t result = 0;
  std::int16_t bit_count = 0;
  do {
    const auto bit = read_lzss_bits(resource, 1);
    if (bit == -1) return -1;
    result = result * 2U + static_cast<std::uint32_t>(bit);
    ++bit_count;
  } while ((result & 1U) != 0U);

  const auto remainder = read_lzss_bits(
      resource, static_cast<std::int32_t>(bit_count));
  if (remainder == -1) return -1;
  result += static_cast<std::uint32_t>(remainder);
  return static_cast<std::int32_t>(result);
}

void decode_lzss(
    void* resource, std::uint8_t* output, std::int32_t size) noexcept {
  auto* dictionary = static_cast<std::uint8_t*>(resource) + 4;
  do {
    const auto code = read_lzss_code(resource);
    if (code < 0x100) {
      *output = dictionary[code];
      ++output;
      --size;
    } else {
      const auto offset = code - 0x100;
      const auto length = read_lzss_code(resource) + 3;
      auto* source = output - offset;
      for (std::int32_t index = 0; index < length; ++index) {
        *output = *source;
        ++output;
        ++source;
      }
      size -= length;
    }
  } while (size != 0);
}

bool read_lzss_resource(
    void* resource, const char* path) noexcept {
  if (!get_lzss_open_entry()(resource, nullptr, path, 4)) {
    (void)get_lzss_diagnostic_entry()(0, kFileOpenError, path);
    return false;
  }
  get_lzss_read_at_entry()(
      resource, nullptr, 0x10,
      static_cast<std::uint8_t*>(resource) + 4, 0x100);
  return true;
}

bool load_lzss_window(
    void* resource, const char* path) noexcept {
  if (!get_lzss_open_entry()(resource, nullptr, path, 0)) {
    (void)get_lzss_diagnostic_entry()(0, kFileOpenError, path);
    return false;
  }
  get_lzss_read_at_entry()(
      resource, nullptr, 0x10,
      static_cast<std::uint8_t*>(resource) + 4, 0x100);
  return true;
}

std::uint32_t decompress_lzss_resource(
    void* resource, std::int32_t index, std::uint8_t* output) noexcept {
  std::uint8_t header[12]{};
  std::array<std::uint8_t, 0x400> native_buffer{};
  if (native_image_is_mapped()) {
    store_pointer(kNativeBuffer, native_buffer.data());
  }
  remaining_bytes() = 0U;
  bit_count() = 0U;
  bit_cache() = 0U;

  get_lzss_seek_entry()(
      resource, nullptr, index * 0x0C + 0x110, 0);
  (void)get_lzss_read_entry()(
      resource, nullptr, header,
      static_cast<std::uint32_t>(sizeof(header)));

  const auto compressed_size = read_big_endian_32(header);
  const auto output_size = read_big_endian_32(header + 4);
  const auto payload_offset = read_big_endian_32(header + 8);

  if (output != nullptr) {
    get_lzss_seek_entry()(
        resource, nullptr, static_cast<std::int32_t>(payload_offset), 0);
    if (output_size == compressed_size) {
      (void)get_lzss_read_entry()(
          resource, nullptr, output, output_size);
    } else {
      decode_lzss(
          resource, output, static_cast<std::int32_t>(output_size));
    }
  }
  return output_size;
}

std::uint32_t __fastcall decode_lzss_resource(
    void* resource, void*, std::int32_t index,
    std::uint8_t* output) noexcept {
  return decompress_lzss_resource(resource, index, output);
}

}  // namespace caocao::native
