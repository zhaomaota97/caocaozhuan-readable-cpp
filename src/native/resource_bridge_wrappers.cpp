#include <caocao/native/resource_bridge_wrappers.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t __cdecl unavailable_query(std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __fastcall unavailable_apply(
    void*, void*, std::uint8_t, std::uint32_t) noexcept {
  return 0;
}

std::uint32_t __fastcall unavailable_constructor(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

constexpr ResourceBridgeDependencies kDefaultDependencies = {
    &unavailable_query,
    &unavailable_apply,
    &unavailable_constructor,
    &unavailable_constructor,
    &construct_icon_bridge_40b153,
};

ResourceBridgeDependencies dependencies = kDefaultDependencies;

std::int32_t load_i32(const void* address) noexcept {
  std::int32_t value = 0;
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
  return resource_bridge_dependencies().construct_40b153(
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

std::uint32_t __fastcall initialize_resource_state_40b088(
    void* receiver, void*) noexcept {
  const auto queried = static_cast<std::uint8_t>(
      resource_bridge_dependencies().query_41a284(0x6BU));
  if (load_i32(receiver) < 5) {
    return resource_bridge_dependencies().apply_40af77(
        receiver, nullptr, queried, 0U);
  }
  return pointer_value(receiver);
}

std::uint32_t __fastcall construct_resource_bridge_40b127(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  (void)resource_bridge_dependencies().construct_40b19e(
      receiver, nullptr, first, second, third, fourth, fifth);
  return pointer_value(receiver);
}

std::uint32_t __fastcall construct_icon_bridge_40b153(
    void* receiver, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept {
  (void)resource_bridge_dependencies().construct_40b338(
      receiver, nullptr, first, second, third, fourth, fifth);
  return pointer_value(receiver);
}

std::uint32_t __cdecl initialize_mgc_icon_40b5d1() noexcept {
  return construct_fixed(0x00492E0CU, 0x0048B1B0U, 0x1FU, 0U, 0U);
}

std::uint32_t __cdecl initialize_mgc_subicon_40b61d() noexcept {
  return construct_fixed(0x00492E10U, 0x0048B1BCU, 0x1FU, 1U, 1U);
}

std::uint32_t __cdecl initialize_item_icon_40b669() noexcept {
  return construct_fixed(0x00492E18U, 0x0048B1C8U, 0x69U, 1U, 0U);
}

std::uint32_t __cdecl initialize_item_subicon_40b6b5() noexcept {
  return construct_fixed(0x00492E14U, 0x0048B1D8U, 0x69U, 1U, 1U);
}

std::uint32_t __cdecl initialize_command_icon_40b701() noexcept {
  return construct_fixed(0x00492E1CU, 0x0048B1E8U, 4U, 1U, 0x10U);
}

}  // namespace caocao::native
