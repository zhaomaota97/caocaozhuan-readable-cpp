#include <caocao/native/map_resource_loading.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/startup_transition.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kMapResourceContainer4aeb38 = 0x004AEB38U;
constexpr std::uint32_t kMapResourceSelector4ac63c = 0x004AC63CU;
constexpr const char* kMapResourceName = "PMAP.E5";

const std::array<std::uint8_t, 0x100> kSelectorTable48b8d0 = {
    0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
    0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
    0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47,
    0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F,
    0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57,
    0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F,
    0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67,
    0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F,
    0x70, 0x71, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x01, 0x00, 0x02, 0xFF, 0xFF, 0xFF,
    0xFF, 0x01, 0x03, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0x01, 0x04, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0x01, 0x05, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0x01, 0x06, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x01, 0x07, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x01, 0x08,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x01,
    0x09, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x01, 0x0A, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0x01, 0x0B, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0x01, 0x0C, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0x01, 0x0D, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0x01, 0x0E, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x01, 0x0F, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x01, 0x10,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x01,
    0x11, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x01, 0x12, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0x01, 0x13, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

std::uint8_t __fastcall default_read_selector(
    const void*, void*) noexcept {
  return read_global_byte_4ac63d();
}

void* __fastcall default_construct_holder(void* holder, void*) noexcept {
  return clear_first_u32_and_return_4032b0(holder);
}

bool __fastcall default_open_resource(
    void* holder, void*, const char* path) noexcept {
  return read_lzss_resource_41fb35(holder, path);
}

std::uint32_t __fastcall default_probe_container(
    void*, void*) noexcept {
  return container_initial_probe_40e090(
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(kMapResourceContainer4aeb38)));
}

std::uint32_t __fastcall default_decode_resource(
    void* holder, void*, std::uint32_t index, void* output) noexcept {
  return decompress_lzss_resource_41fc89(
      holder, static_cast<std::int32_t>(index),
      static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_close_holder(
    std::uint32_t* holder) noexcept {
  return close_owned_handle_4192c5(holder);
}

std::uint32_t __fastcall default_query_container(
    void*, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  (void)offset;
  (void)first_index;
  (void)count;
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      map_container_data_4aeb38()));
}

void __cdecl default_refresh_display() noexcept {
  refresh_startup_display_40bc37();
}

void __cdecl default_initialize_grid() noexcept {
  initialize_map_grid_4276f3();
}

std::uint32_t __fastcall default_destroy_holder(
    std::uint32_t* holder) noexcept {
  return destroy_action_record_4032d0(holder);
}

constexpr MapResourceLoadDependencies kDefaultDependencies = {
    &default_read_selector,
    &default_construct_holder,
    &default_open_resource,
    &default_probe_container,
    &default_decode_resource,
    &default_close_holder,
    &default_query_container,
    &default_refresh_display,
    &default_initialize_grid,
    &default_destroy_holder,
    nullptr,
    kSelectorTable48b8d0.data(),
    kMapResourceName,
};

MapResourceLoadDependencies dependencies = kDefaultDependencies;

}  // namespace

MapResourceLoadDependencies& map_resource_load_dependencies() noexcept {
  return dependencies;
}

void reset_map_resource_load_dependencies() noexcept {
  dependencies = kDefaultDependencies;
  dependencies.container_base_4aeb38 = map_container_data_4aeb38();
}

const std::array<std::uint8_t, 0x100>&
map_resource_selector_table_48b8d0() noexcept {
  return kSelectorTable48b8d0;
}

void __cdecl load_map_resource_428857() noexcept {
  auto& access = map_resource_load_dependencies();
  std::array<std::uint32_t, 65> holder{};
  access.construct_holder_4032b0(holder.data(), nullptr);

  const auto selector = access.read_selector_44f9a0(
      reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(kMapResourceSelector4ac63c)),
      nullptr);
  auto mapped = static_cast<std::uint16_t>(
      access.selector_table_48b8d0[selector]);
  if (mapped == 0x00FFU) mapped = 0x0028U;

  access.open_resource_41fb35(
      holder.data(), nullptr, access.resource_name);
  auto* const output = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(
          access.probe_container_40e090(
              reinterpret_cast<void*>(
                  static_cast<std::uintptr_t>(kMapResourceContainer4aeb38)),
              nullptr)));
  const auto index = static_cast<std::uint32_t>(
      static_cast<std::uint16_t>(mapped - 0x0028U));
  access.decode_resource_41fc89(
      holder.data(), nullptr, index, output);
  access.close_holder_4192c5(holder.data());

  const auto container = access.query_container_47fa40(
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(kMapResourceContainer4aeb38)),
      nullptr, 0U, 0U, 4U);
  *reinterpret_cast<std::uint16_t*>(
      static_cast<std::uintptr_t>(container)) = mapped;
  access.refresh_display_40bc37();
  access.initialize_grid_4276f3();
  access.destroy_holder_4032d0(holder.data());
}

}  // namespace caocao::native
