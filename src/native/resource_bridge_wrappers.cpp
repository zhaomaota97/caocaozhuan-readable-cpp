#include <caocao/native/resource_bridge_wrappers.hpp>

#include <caocao/native/configuration_block_access.hpp>
#include <caocao/native/file_open.hpp>
#include <caocao/native/icon_image_list.hpp>
#include <caocao/native/logo_resource_mode.hpp>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t __cdecl query_configuration_resource(
    std::uint32_t identifier) noexcept {
  return read_configuration_block(identifier);
}

std::uint32_t __fastcall apply_logo_resource_mode(
    void* receiver, void*, std::uint8_t value,
    std::uint32_t mode) noexcept {
  return select_logo_resource_mode(
      receiver, nullptr, value, static_cast<std::int32_t>(mode));
}

std::uint32_t __fastcall construct_resource_image_list(
    void* receiver, void* unused_edx, std::uint32_t module,
    std::uint32_t count, std::uint32_t masked,
    std::uint32_t size_kind, std::uint32_t first_resource) noexcept {
  return construct_icon_image_list(
      receiver, unused_edx,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(module)),
      static_cast<std::int32_t>(count), masked,
      static_cast<std::int32_t>(size_kind),
      static_cast<std::int32_t>(first_resource));
}

std::uint32_t __stdcall system_load_library(const char* path) noexcept {
  const auto module = ::LoadLibraryA(path);
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(module));
}

std::int32_t __stdcall system_free_library(std::uint32_t module) noexcept {
  return ::FreeLibrary(reinterpret_cast<HMODULE>(
             static_cast<std::uintptr_t>(module)))
             ? 1
             : 0;
}

constexpr ResourceBridgeDependencies kDefaultDependencies = {
    &query_configuration_resource,
    &apply_logo_resource_mode,
    &construct_resource_image_list,
    &construct_icon_resource,
    &construct_icon_bridge,
    &build_current_directory_path,
    &system_load_library,
    &system_free_library,
};

ResourceBridgeDependencies dependencies = kDefaultDependencies;

std::int32_t load_i32(const void* address) noexcept {
  std::int32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

std::uint32_t pointer_value(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

std::uint32_t construct_fixed(
    std::uint32_t receiver, std::uint32_t resource_name,
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  return resource_bridge_dependencies().construct_resource_bridge_dependencies_slot_3(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(receiver)),
      nullptr, resource_name, first, second, third, 0x64U);
}

}  // namespace

ResourceBridgeDependencies& resource_bridge_dependencies() noexcept {
  return dependencies;
}

void reset_resource_bridge_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall initialize_resource_state(
    void* receiver, void*) noexcept {
  const auto queried = static_cast<std::uint8_t>(
      resource_bridge_dependencies().query_resource_bridge_dependencies(0x6BU));
  if (load_i32(receiver) < 5) {
    return resource_bridge_dependencies().apply(
        receiver, nullptr, queried, 0U);
  }
  return pointer_value(receiver);
}

std::uint32_t __fastcall construct_resource_bridge(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  (void)resource_bridge_dependencies().construct_resource_bridge_dependencies_slot_1(
      receiver, nullptr, first, second, third, fourth, fifth);
  return pointer_value(receiver);
}

std::uint32_t __fastcall construct_icon_bridge(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  (void)resource_bridge_dependencies().construct_resource_bridge_dependencies_slot_2(
      receiver, nullptr,
      reinterpret_cast<const char*>(static_cast<std::uintptr_t>(first)),
      second, third, fourth, fifth);
  return pointer_value(receiver);
}

std::uint32_t __fastcall construct_icon_resource(
    void* receiver, void*, const char* resource_name, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  (void)fifth;
  auto& hooks = resource_bridge_dependencies();
  const auto module = hooks.load_library(
      hooks.build_library_path(resource_name));
  const auto constructed = hooks.construct_resource_bridge_dependencies_slot_1(
      receiver, nullptr, module, second, third, fourth, 100U);
  store_u32(receiver, constructed);
  (void)hooks.free_library(module);
  return load_u32(receiver);
}

std::uint32_t __cdecl initialize_mgc_icon() noexcept {
  return construct_fixed(0x00492E0CU, 0x0048B1B0U, 0x1FU, 0U, 0U);
}

std::uint32_t __cdecl initialize_mgc_subicon() noexcept {
  return construct_fixed(0x00492E10U, 0x0048B1BCU, 0x1FU, 1U, 1U);
}

std::uint32_t __cdecl initialize_item_icon() noexcept {
  return construct_fixed(0x00492E18U, 0x0048B1C8U, 0x69U, 1U, 0U);
}

std::uint32_t __cdecl initialize_item_subicon() noexcept {
  return construct_fixed(0x00492E14U, 0x0048B1D8U, 0x69U, 1U, 1U);
}

std::uint32_t __cdecl initialize_command_icon() noexcept {
  return construct_fixed(0x00492E1CU, 0x0048B1E8U, 4U, 1U, 0x10U);
}

}  // namespace caocao::native
