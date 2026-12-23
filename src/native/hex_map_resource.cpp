#include <caocao/native/hex_map_resource.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kImageContainer = 0x004ae4c8U;
constexpr std::uintptr_t kTileContainer = 0x004aeb38U;
constexpr std::uint32_t kMapWidthAddress = 0x004b422cU;
constexpr std::uint32_t kMapHeightAddress = 0x004b422dU;
constexpr const char kResourcePath[] = "HEXZMAP.E5";

void* __fastcall default_construct(void* resource, void*) noexcept {
  return clear_first_u32_and_return(resource);
}

bool __fastcall default_open(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource(resource, path);
}

std::uint32_t __fastcall default_get_image(void* object, void*) noexcept {
  return container_initial_probe(object);
}

std::uint32_t __fastcall default_decode(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  return decode_lzss_resource(
      resource, nullptr, index, static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_close(void* resource) noexcept {
  return close_owned_handle(static_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_container(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(
      object, offset, first_index, count);
}

void __cdecl default_copy(
    const void* source, void* destination, std::uint32_t size) noexcept {
  copy_bytes(source, destination, size);
}

void __fastcall default_destroy(void* resource) noexcept {
  (void)destroy_action_record(static_cast<std::uint32_t*>(resource));
}

constexpr HexMapResourceDependencies kDefaultDependencies = {
    &default_construct,
    &default_open,
    &default_get_image,
    &default_decode,
    &default_close,
    &default_container,
    &default_copy,
    &default_destroy,
};

HexMapResourceDependencies dependencies = kDefaultDependencies;

std::uint32_t container_value(
    HexMapResourceDependencies& hooks, std::uintptr_t receiver,
    std::uint32_t offset, std::uint32_t count) noexcept {
  return hooks.container(
      reinterpret_cast<void*>(receiver), nullptr, offset, 0U, count);
}

}  // namespace

HexMapResourceDependencies& hex_map_resource_dependencies() noexcept {
  return dependencies;
}

void reset_hex_map_resource_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_hex_map_resource(
    std::uint8_t* state) noexcept {
  auto& hooks = hex_map_resource_dependencies();
  std::array<std::uint8_t, 0x110> resource{};
  (void)hooks.construct(resource.data(), nullptr);
  (void)hooks.open(resource.data(), nullptr, kResourcePath);

  auto* const image = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(hooks.get_image(
          reinterpret_cast<void*>(kImageContainer), nullptr)));
  (void)hooks.decode(
      resource.data(), nullptr, static_cast<std::int32_t>(*state), image);
  (void)hooks.close(resource.data());

  const auto* const width_byte = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(container_value(
          hooks, kImageContainer, 0U, 4U)));
  const std::uint8_t width = static_cast<std::uint8_t>(*width_byte / 3U);
  set_differential_global_value(kMapWidthAddress, width);

  const auto* const height_byte = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(container_value(
          hooks, kImageContainer, 1U, 4U)));
  const std::uint8_t height = static_cast<std::uint8_t>(*height_byte / 3U);
  set_differential_global_value(kMapHeightAddress, height);

  const std::uint32_t size =
      static_cast<std::uint32_t>(width) *
      static_cast<std::uint32_t>(height);
  auto* const destination = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(container_value(
          hooks, kTileContainer, 0x640U, 4U)));
  const auto* const source = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(container_value(
          hooks, kImageContainer, 2U, 4U)));
  hooks.copy(source, destination, size);
  hooks.destroy(resource.data());
}

}  // namespace caocao::native
