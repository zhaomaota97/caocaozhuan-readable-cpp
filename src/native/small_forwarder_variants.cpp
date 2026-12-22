#include <caocao/native/small_forwarder_variants.hpp>

#include <caocao/native/startup_attract_loop.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t __fastcall unavailable_method(void*, void*) noexcept {
  return 0;
}

std::uint32_t __fastcall unavailable_method2(void*, void*,
                                              std::uint32_t,
                                              std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __fastcall unavailable_method_buffer(
    void*, void*, std::uint32_t, const std::uint32_t*,
    std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __stdcall unavailable_end_dialog(void*, std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_cdecl3(
    void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_cdecl2(void*, std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_cdecl2_u32(
    std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __cdecl unavailable_cdecl0() noexcept {
  return 0;
}

std::uint32_t __stdcall unavailable_delete_file(const char*) noexcept {
  return 0;
}

std::uint32_t __stdcall unavailable_get_file_size(std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __stdcall unavailable_read_file(
    std::uint32_t, void*, std::uint32_t, std::uint32_t*) noexcept {
  return 0;
}

std::uint32_t __stdcall unavailable_set_file_pointer(
    std::uint32_t, std::int32_t, std::int32_t*, std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __stdcall unavailable_write_file(
    std::uint32_t, const void*, std::uint32_t, std::uint32_t*) noexcept {
  return 0;
}

constexpr SmallForwarderVariantDependencies kDefaultDependencies = {
    &unavailable_end_dialog,
    &unavailable_method2,
    &unavailable_method2,
    &unavailable_method2,
    &unavailable_method_buffer,
    &unavailable_method,
    &unavailable_method,
    &unavailable_delete_file,
    &unavailable_get_file_size,
    &unavailable_read_file,
    &unavailable_set_file_pointer,
    &unavailable_write_file,
    &unavailable_cdecl3,
    &unavailable_method2,
    &unavailable_cdecl2,
    &unavailable_method,
    &unavailable_method,
    &unavailable_method,
    &unavailable_method,
    &unavailable_method2,
    &unavailable_cdecl2_u32,
    &unavailable_method,
    &unavailable_method,
    &unavailable_cdecl0,
    &unavailable_cdecl0,
    &unavailable_method2,
};

SmallForwarderVariantDependencies dependencies = kDefaultDependencies;
std::uint32_t forwarder_global = 0;

void* field_address(void* receiver, std::uintptr_t offset) noexcept {
  return reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(receiver) + offset);
}

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

void* initialize_vtable(
    void* receiver, SmallForwarderMethodEntry initializer,
    std::uint32_t vtable) noexcept {
  (void)initializer(receiver, nullptr);
  store_u32(receiver, vtable);
  return receiver;
}

}  // namespace

SmallForwarderVariantDependencies&
small_forwarder_variant_dependencies() noexcept {
  return dependencies;
}

void reset_small_forwarder_variant_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t& fixed_forwarder_global() noexcept {
  return forwarder_global;
}

std::uint32_t __fastcall end_dialog_ff(
    void* receiver, void*) noexcept {
  return small_forwarder_variant_dependencies().end_dialog(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_u32(field_address(receiver, 4U)))), 0xFFU);
}

std::uint32_t __fastcall end_dialog_zero(
    void* receiver, void*) noexcept {
  return small_forwarder_variant_dependencies().end_dialog(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_u32(field_address(receiver, 4U)))), 0U);
}

std::uint32_t __fastcall forward_default_read_file(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  return small_forwarder_variant_dependencies().call_forward_slot_1(
      receiver, nullptr, first, second);
}

std::uint32_t __fastcall forward_default_read_at(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  (void)hooks.call_forward_slot_2(receiver, nullptr, first, 0U);
  return hooks.call_forward_slot_1(receiver, nullptr, second, third);
}

std::uint32_t __fastcall forward_run_slot_5(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  return small_forwarder_variant_dependencies().call_forward_slot_2(
      receiver, nullptr, first, second);
}

std::uint32_t __fastcall forward_default_write_file(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  return small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_1(
      receiver, nullptr, first, second);
}

std::uint32_t __fastcall forward_run_slot_6(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  const std::array<std::uint32_t, 3> arguments{first, second, third};
  return small_forwarder_variant_dependencies().call_forward_slot_3(
      receiver, nullptr, 3U, arguments.data(), 0x0CU);
}

std::uint32_t __fastcall forward_run_slot_7(
    void* receiver, void*) noexcept {
  return small_forwarder_variant_dependencies().call_forward_slot_4(
             receiver, nullptr) == 0U
      ? 0U
      : 1U;
}

void __fastcall forward_run_slot_8(
    void* receiver, void*, std::uint32_t first) noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  const std::array<std::uint32_t, 1> arguments{first};
  (void)hooks.call_forward_slot_3(
      receiver, nullptr, 0U, arguments.data(), sizeof(first));
  (void)hooks.call_forward_slot_4(receiver, nullptr);
}

std::uint32_t __fastcall remove_file(
    void* receiver, void*, const char* path) noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  (void)hooks.call_small_forwarder_variant_dependencies_slot_2(receiver, nullptr);
  return hooks.delete_file(path);
}

std::uint32_t __fastcall file_size(
    void* receiver, void*) noexcept {
  const auto handle = load_u32(receiver);
  if (handle == 0U) return 0U;
  const auto size = small_forwarder_variant_dependencies().get_file_size(handle);
  return size == 0xffffffffU ? 0U : size;
}

std::uint32_t __fastcall read_file_default_read_file(
    void* receiver, void*, void* buffer, std::uint32_t bytes) noexcept {
  const auto handle = load_u32(receiver);
  if (handle == 0U) return 0U;
  std::uint32_t retries = 0U;
  std::uint32_t bytes_read = 0U;
  for (;;) {
    if (small_forwarder_variant_dependencies().read_file(
            handle, buffer, bytes, &bytes_read) != 0U) {
      return bytes_read;
    }
    if (retries > 5U) return 0U;
    ++retries;
  }
}

void __fastcall seek_file(
    void* receiver, void*, std::int32_t distance,
    std::uint32_t method) noexcept {
  const auto normalized = method <= 2U ? method : 0U;
  const auto handle = load_u32(receiver);
  if (handle == 0U) return;
  (void)small_forwarder_variant_dependencies().set_file_pointer(
      handle, distance, nullptr, normalized);
}

std::uint32_t __fastcall write_file_write_file_at(
    void* receiver, void*, const void* buffer, std::uint32_t bytes) noexcept {
  std::uint32_t bytes_written = 0U;
  const auto handle = load_u32(receiver);
  if (handle != 0U &&
      small_forwarder_variant_dependencies().write_file(
          handle, buffer, bytes, &bytes_written) == 0U) {
    bytes_written = 0U;
  }
  return bytes_written;
}

std::uint32_t __fastcall write_file_at(
    void* receiver, void*, std::int32_t distance,
    const void* buffer, std::uint32_t bytes) noexcept {
  seek_file(receiver, nullptr, distance, 0U);
  return write_file_write_file_at(receiver, nullptr, buffer, bytes);
}

std::uint32_t __cdecl forward_run_slot_9(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  return small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_3(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          fixed_forwarder_global())),
      first, second, third);
}

std::uint32_t __fastcall forward_run_slot_10(
    void* receiver, void*) noexcept {
  return small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_4(
      receiver, nullptr, 0U, 0xFFU);
}

std::uint32_t __fastcall forward_default_refresh_map(
    void* receiver, void*) noexcept {
  return small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_5(
      field_address(receiver, 6U), 0xFFU);
}

void* __fastcall initialize_vtable_default_initialize_object(
    void* receiver, void*) noexcept {
  return initialize_vtable(
      receiver,
      small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_6,
      0x004871F0U);
}

void* __fastcall initialize_vtable_initialize(
    void* receiver, void*) noexcept {
  return initialize_vtable(
      receiver,
      small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_7,
      0x00487400U);
}

std::uint32_t __cdecl open_fixed_dialog() noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  (void)hooks.call_small_forwarder_variant_dependencies_slot_8(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B5E98U)),
      nullptr);
  return hooks.call_small_forwarder_variant_dependencies_slot_9(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B5EBCU)),
      nullptr);
}

std::uint32_t __fastcall forward_packed_pair(
    void* receiver, void*, const std::uint8_t* input) noexcept {
  const auto receiver_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  const auto input_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(input));
  return small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_10(
      receiver, nullptr,
      (input_value & 0xFFFFFF00U) | input[0],
      (receiver_value & 0xFFFFFF00U) | input[1]);
}

std::uint32_t __fastcall forward_receiver_pair(
    void* receiver, void*) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(receiver);
  const auto receiver_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  return small_forwarder_variant_dependencies().call_small_forwarder_variant_dependencies_slot_11(
      static_cast<std::uint32_t>(bytes[2]) + 1U,
      (receiver_value & 0xFFFFFF00U) | bytes[3]);
}

std::uint32_t __fastcall refresh_forwarded_record(
    void* receiver, void*) noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  const auto value = static_cast<const std::uint8_t*>(receiver)[4];
  const auto receiver_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  (void)hooks.call_small_forwarder_variant_dependencies_slot_5(
      field_address(receiver, 6U),
      (receiver_value & 0xFFFFFF00U) | value);
  return hooks.call_small_forwarder_variant_dependencies_slot_12(receiver, nullptr);
}

std::uint32_t __fastcall refresh_startup_state(
    void* receiver, void*) noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  (void)hooks.call_small_forwarder_variant_dependencies_slot_13(receiver, nullptr);
  (void)hooks.refresh_small_forwarder_variant_dependencies();
  (void)hooks.wait_small_forwarder_variant_dependencies();
  return attract_transition_state();
}

std::uint32_t __cdecl load_fixed_text_pairs() noexcept {
  auto& hooks = small_forwarder_variant_dependencies();
  auto* const receiver = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x004B5DF0U));
  (void)hooks.call_load_fixed_text_pairs(
      receiver, nullptr,
      static_cast<std::uint32_t>(0x0048CC24U), 0U);
  return hooks.call_load_fixed_text_pairs(
      receiver, nullptr,
      static_cast<std::uint32_t>(0x0048CC50U), 0x9DU);
}

}  // namespace caocao::native
