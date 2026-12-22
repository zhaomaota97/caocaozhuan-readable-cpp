#include <caocao/native/progress_resource_loading.hpp>

#include <caocao/native/lzss.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

void* __fastcall default_init_handle(void* handle) noexcept {
  return clear_first_u32_and_return_4032b0(handle);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource_41fb35(resource, path);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  return decode_lzss_resource_41c350(
      resource, nullptr, index, static_cast<std::uint8_t*>(output));
}

std::uint32_t __fastcall default_close_handle(void* handle, void*) noexcept {
  return close_owned_handle_4192c5(static_cast<std::uint32_t*>(handle));
}

std::uint32_t __fastcall default_destroy_handle(void* handle, void*) noexcept {
  return destroy_action_record_4032d0(static_cast<std::uint32_t*>(handle));
}

constexpr ProgressResourceLoadingDependencies kDefaultDependencies = {
    &default_init_handle,
    &default_open_resource,
    &default_decode_resource,
    &default_close_handle,
    &default_destroy_handle,
};

ProgressResourceLoadingDependencies dependencies = kDefaultDependencies;

}  // namespace

ProgressResourceLoadingDependencies&
progress_resource_loading_dependencies() noexcept {
  return dependencies;
}

void reset_progress_resource_loading_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl load_progress_resource_41b51e(
    const char* path, std::int32_t index, void* output) noexcept {
  auto& hooks = dependencies;
  std::array<std::uint32_t, 0x44> handle{};
  hooks.init_handle(handle.data());
  if (!hooks.open_resource(handle.data(), nullptr, path)) {
    (void)hooks.destroy_handle(handle.data(), nullptr);
    return 0U;
  }

  const auto decoded_size = hooks.decode_resource(
      handle.data(), nullptr, index, output);
  (void)hooks.close_handle(handle.data(), nullptr);
  (void)hooks.destroy_handle(handle.data(), nullptr);
  return decoded_size == 0U ? 0U : 1U;
}

}  // namespace caocao::native
