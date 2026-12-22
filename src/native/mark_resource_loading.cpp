#include <caocao/native/mark_resource_loading.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/file_open.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/small_forwarder_variants.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kMarkContainer = 0x004AEB50U;
constexpr std::uint32_t kMarkPayloadBytes = 0x1C7E0U;
constexpr const char* kMarkResourceName = "MARK.E5";

void* __fastcall default_initialize_handle(
    std::uint32_t* record, void*) noexcept {
  *record = 0U;
  return record;
}

std::uint32_t __fastcall default_open_file(
    std::uint32_t* record, void*, const char* path,
    std::uint16_t mode) noexcept {
  return reinterpret_cast<NativeFileHandle*>(record)
      ->open_file_with_retry(path, mode);
}

std::uint32_t __fastcall default_probe_container(
    void* container, void*) noexcept {
  return container_initial_probe(container);
}

std::uint32_t __fastcall default_read_at(
    std::uint32_t* record, void*, std::uint32_t offset,
    void* output, std::uint32_t byte_count) noexcept {
  return forward_default_read_at(
      record, nullptr, offset,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(output)),
      byte_count);
}

std::uint32_t __fastcall default_close_handle(
    std::uint32_t* record) noexcept {
  return close_owned_handle(record);
}

const MarkResourceLoadDependencies kDefaultDependencies = {
    &default_initialize_handle,
    &default_open_file,
    &default_probe_container,
    &default_read_at,
    &default_close_handle,
    reinterpret_cast<void*>(static_cast<std::uintptr_t>(kMarkContainer)),
    kMarkResourceName,
};

MarkResourceLoadDependencies dependencies = kDefaultDependencies;

}  // namespace

MarkResourceLoadDependencies&
mark_resource_load_dependencies() noexcept {
  return dependencies;
}

void reset_mark_resource_load_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl load_mark_resource() noexcept {
  auto& hooks = mark_resource_load_dependencies();
  std::uint32_t runtime_record = 0xFFFFFFFFU;
  std::uint32_t file_record = 0xFFFFFFFFU;

  hooks.initialize_handle(&runtime_record, nullptr);
  hooks.initialize_handle(&file_record, nullptr);
  (void)hooks.open_file(
      &file_record, nullptr, hooks.resource_name, 0U);
  const auto destination = hooks.probe_container(hooks.container, nullptr);
  (void)hooks.read_at(
      &file_record, nullptr, 0U,
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(destination)),
      kMarkPayloadBytes);

  (void)hooks.close_handle(&file_record);
  (void)hooks.close_handle(&file_record);
  return hooks.close_handle(&runtime_record);
}

}  // namespace caocao::native
