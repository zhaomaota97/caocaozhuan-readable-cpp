#include <caocao/native/configuration_block_access.hpp>

#include <caocao/native/file_open.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/small_forwarder_variants.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kConfigurationResourceName = 0x0048BC10U;
constexpr std::uint32_t kConfigurationBlockBytes = 0x6CU;

void* resource_name_pointer() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      kConfigurationResourceName));
}

void* __fastcall default_init_holder(void* holder) noexcept {
  return clear_first_u32_403320(holder);
}

std::uint32_t __fastcall default_open_existing(
    void* holder, void*, const char* filename,
    std::uint16_t mode) noexcept {
  return static_cast<NativeFileHandle*>(holder)->open_file_with_retry_418f5c(
      filename, mode);
}

const char* __cdecl default_current_directory_path(
    const char* filename) noexcept {
  return build_current_directory_path_418ed4(filename);
}

std::uint32_t __fastcall default_open_or_create(
    void* holder, void*, const char* path) noexcept {
  return static_cast<NativeFileHandle*>(holder)->open_or_create_file_4190bb(
      path);
}

std::uint32_t __fastcall default_write_at(
    void* holder, void*, std::int32_t offset, void* buffer,
    std::uint32_t bytes) noexcept {
  return write_file_at_41929a(holder, nullptr, offset, buffer, bytes);
}

std::uint32_t __fastcall default_read_at(
    void* holder, void*, std::int32_t offset, void* buffer,
    std::uint32_t bytes) noexcept {
  return forward_419184(
      holder, nullptr, static_cast<std::uint32_t>(offset),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(buffer)),
      bytes);
}

std::uint32_t __fastcall default_close_handle(
    void* holder, void*) noexcept {
  return close_owned_handle_4192c5(static_cast<std::uint32_t*>(holder));
}

std::uint32_t __fastcall default_release_handle(
    void* holder, void*) noexcept {
  return release_owned_handle_418f49(static_cast<std::uint32_t*>(holder));
}

ConfigurationBlockAccessDependencies make_default_dependencies() noexcept {
  return {
      &default_init_holder,
      &default_open_existing,
      &default_current_directory_path,
      &default_open_or_create,
      &default_write_at,
      &default_read_at,
      &default_close_handle,
      &default_release_handle,
      static_cast<const char*>(resource_name_pointer()),
  };
}

ConfigurationBlockAccessDependencies dependencies =
    make_default_dependencies();

}  // namespace

ConfigurationBlockAccessDependencies&
configuration_block_access_dependencies() noexcept {
  return dependencies;
}

void reset_configuration_block_access_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

void __cdecl write_configuration_block_41a1b0(
    std::uint32_t selector, std::uint8_t value) noexcept {
  write_configuration_block_41a1b0_with_dependencies(
      selector, value, dependencies);
}

std::uint8_t __cdecl read_configuration_block_41a284(
    std::uint32_t selector) noexcept {
  return read_configuration_block_41a284_with_dependencies(
      selector, dependencies);
}

void __cdecl write_configuration_block_41a1b0_with_dependencies(
    std::uint32_t selector, std::uint8_t value,
    const ConfigurationBlockAccessDependencies& hooks) noexcept {
  std::array<std::uint32_t, 1> holder{};
  std::array<std::uint8_t, kConfigurationBlockBytes> block{};
  const auto selected = static_cast<std::uint32_t>(
      static_cast<std::uint8_t>(selector));

  (void)hooks.init_holder(holder.data());
  const auto opened = hooks.open_existing(
      holder.data(), nullptr, hooks.resource_name, 2U);
  if (opened == 0U) {
    const auto* const path = hooks.current_directory_path(
        hooks.resource_name);
    (void)hooks.open_or_create(holder.data(), nullptr, path);
    std::memset(block.data(), 0, block.size());
    block[selected] = value;
    (void)hooks.write_at(
        holder.data(), nullptr, 0, block.data(),
        static_cast<std::uint32_t>(block.size()));
  } else {
    block[0] = value;
    (void)hooks.write_at(
        holder.data(), nullptr, static_cast<std::int32_t>(selected),
        block.data(), 1U);
  }

  (void)hooks.close_handle(holder.data(), nullptr);
  (void)hooks.release_handle(holder.data(), nullptr);
}

std::uint8_t __cdecl read_configuration_block_41a284_with_dependencies(
    std::uint32_t selector,
    const ConfigurationBlockAccessDependencies& hooks) noexcept {
  std::array<std::uint32_t, 1> holder{};
  std::array<std::uint8_t, kConfigurationBlockBytes> block{};
  const auto selected = static_cast<std::uint32_t>(
      static_cast<std::uint8_t>(selector));

  (void)hooks.init_holder(holder.data());
  const auto opened = hooks.open_existing(
      holder.data(), nullptr, hooks.resource_name, 2U);
  if (opened == 0U) {
    const auto* const path = hooks.current_directory_path(
        hooks.resource_name);
    (void)hooks.open_or_create(holder.data(), nullptr, path);
    std::memset(block.data(), 0, block.size());
    (void)hooks.write_at(
        holder.data(), nullptr, 0, block.data(),
        static_cast<std::uint32_t>(block.size()));
  }

  (void)hooks.read_at(
      holder.data(), nullptr, static_cast<std::int32_t>(selected),
      block.data(), 1U);
  const auto result = block[0];
  (void)hooks.close_handle(holder.data(), nullptr);
  (void)hooks.release_handle(holder.data(), nullptr);
  return result;
}

}  // namespace caocao::native
