#include <caocao/native/scene_lifecycle_reset.hpp>

#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/scene_object_table_lifecycle.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

void __cdecl unavailable_pump() noexcept {}
void __stdcall unavailable_sleep(std::uint32_t) noexcept {}
int __stdcall unavailable_exit_code(void*, std::uint32_t*) noexcept { return 0; }

constexpr SceneLifecycleResetDependencies kDefaultDependencies = {
    &unavailable_pump, &unavailable_sleep, &unavailable_exit_code};
SceneLifecycleResetDependencies dependencies = kDefaultDependencies;

void* load_pointer(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

SceneLifecycleResetDependencies&
scene_lifecycle_reset_dependencies() noexcept {
  return dependencies;
}

void reset_scene_lifecycle_reset_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall wait_for_scene_thread_40284f(void* object, void*) noexcept {
  std::uint32_t handle = 0;
  std::memcpy(&handle, static_cast<std::uint8_t*>(object) + 4U,
              sizeof(handle));
  if (handle == 0U) return 0U;
  std::uint32_t exit_code = 0x103U;
  auto& hooks = scene_lifecycle_reset_dependencies();
  while (exit_code == 0x103U) {
    hooks.pump_messages();
    hooks.sleep(0x32U);
    (void)hooks.get_thread_exit_code(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(handle)),
        &exit_code);
  }
  store_u32(object, 4U, 0U);
  return exit_code;
}

std::uint32_t __fastcall restore_scene_header_402805(
    void* object, void*) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  const auto count = forward_419184(
      bytes + 8U, nullptr, 0U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          bytes + 0x1cU)), 0x14U);
  if (count == 0x14U) {
    std::uint32_t duration = 0;
    std::memcpy(&duration, bytes + 0x20U, sizeof(duration));
    duration /= 0x32U;
    std::memcpy(bytes + 0x20U, &duration, sizeof(duration));
  }
  return count == 0x14U ? 1U : 0U;
}

std::uint32_t __fastcall scene_file_size_402f21(
    const void* object, void*) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  const auto first = static_cast<std::uint32_t>(bytes[0x1cU]);
  const auto second = static_cast<std::uint32_t>(bytes[0x1dU]);
  const auto product = product_fields_4036c0(object);
  const auto third = static_cast<std::uint32_t>(bytes[0x1eU]);
  const auto second_product = product_fields_4036c0(object);
  return first * 0x14U + 0x14U + second * product +
         third * second_product +
         static_cast<std::uint32_t>(bytes[0x1fU]) * 0x300U;
}

void __fastcall reset_scene_lifecycle_4025ae(
    void* object, void*, std::uint32_t wait_for_thread) noexcept {
  if (wait_for_thread != 0U) {
    (void)wait_for_scene_thread_40284f(object, nullptr);
  }
  auto* const bytes = static_cast<std::uint8_t*>(object);
  std::memset(bytes + 0x1cU, 0, 0x14U);
  std::memset(bytes + 0x30U, 0, 0x14U);
  exchange_u32_4036a0(object, 0U);
  for (std::size_t offset = 0x44U; offset <= 0x54U; offset += 4U) {
    store_u32(object, offset, 0U);
  }
  store_u32(object, 0x18U, 0U);
  bytes[0x58U] = 0U;

  auto* const nested = load_pointer(object, 0xcU);
  if (nested != nullptr) {
    (void)destroy_scene_object_table_4032f0(nested, nullptr, 1U);
  }
  store_u32(object, 0xcU, 0U);
  (void)close_owned_handle_4192c5(
      reinterpret_cast<std::uint32_t*>(bytes + 8U));
  store_u32(object, 0x5cU, 0xfffffc18U);
  store_u32(object, 0x60U, 0xfffffc18U);
}

void __fastcall terminate_scene_lifecycle_40269b(
    void* object, void*) noexcept {
  exchange_u32_4036a0(object, 3U);
  reset_scene_lifecycle_4025ae(object, nullptr, 1U);
}

}  // namespace caocao::native
