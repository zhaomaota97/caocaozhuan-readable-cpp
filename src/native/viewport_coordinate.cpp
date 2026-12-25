#include <caocao/native/viewport_coordinate.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_heap.hpp>

#include <bit>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kExitRegistrationTarget = 0x00453ffeU;
constexpr std::uintptr_t kViewportCoordinate = 0x004B5DDCU;
constexpr std::uintptr_t kViewportRegistrationFlags = 0x004B5DE0U;

std::uint32_t __fastcall default_identity(void* pointer) noexcept {
  return static_cast<std::uint32_t>(pointer_self(pointer));
}

std::int32_t __cdecl default_register_exit(
    std::uint32_t target) noexcept {
  return append_heap_vector_boolean(target);
}

std::uint32_t __cdecl default_equal(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return equal_first_two_bytes(left, right);
}

std::uint8_t* __cdecl default_copy(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  return copy_two_bytes_to_object(destination, const_cast<std::uint8_t*>(source));
}

constexpr ViewportCoordinateDependencies kDefaultDependencies = {
    &default_identity,
    &default_register_exit,
    &default_equal,
    &default_copy,
};

ViewportCoordinateDependencies dependencies = kDefaultDependencies;
ViewportCoordinateState state;

template <typename Value>
Value& mapped_state(std::uintptr_t address, Value& fallback) noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<Value*>(address);
  }
  return fallback;
}

std::array<std::uint8_t, 2>& coordinate_storage() noexcept {
  return mapped_state(kViewportCoordinate, state.coordinate);
}

std::uint8_t& registration_flags_storage() noexcept {
  return mapped_state(kViewportRegistrationFlags, state.registration_flags);
}

std::int32_t load_signed(const void* object, std::uint32_t offset) noexcept {
  return *reinterpret_cast<const std::int32_t*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

std::int32_t wrap_add(std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) +
      static_cast<std::uint32_t>(right));
}

std::int32_t wrap_subtract(
    std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) -
      static_cast<std::uint32_t>(right));
}

std::uint8_t signed_viewport_cell(std::int32_t coordinate) noexcept {
  const std::uint32_t adjusted =
      static_cast<std::uint32_t>(coordinate) +
      (coordinate < 0 ? 0x0fU : 0U);
  const std::uint32_t shifted =
      (adjusted >> 4U) |
      (coordinate < 0 ? 0xf0000000U : 0U);
  return static_cast<std::uint8_t>(
      std::bit_cast<std::int32_t>(shifted) / 3);
}

}  // namespace

ViewportCoordinateDependencies& viewport_coordinate_dependencies() noexcept {
  return dependencies;
}

void reset_viewport_coordinate_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ViewportCoordinateState& viewport_coordinate_state() noexcept {
  return state;
}

void reset_viewport_coordinate_state() noexcept {
  state = {};
}

std::uint8_t* __fastcall camera_relative_viewport_coordinate(
    const void* object, void*) noexcept {
  auto& hooks = viewport_coordinate_dependencies();
  auto& current_coordinate = coordinate_storage();
  auto& registration_flags = registration_flags_storage();

  if ((registration_flags & 1U) == 0U) {
    registration_flags |= 1U;
    (void)hooks.identity(current_coordinate.data());
    (void)hooks.register_exit(kExitRegistrationTarget);
  }

  std::array<std::uint8_t, 2> local{};
  (void)hooks.identity(local.data());

  const auto x = load_signed(object, 0x1b70U);
  const auto y = load_signed(object, 0x1b74U);
  const auto left = load_signed(object, 0x3cU);
  const auto top = load_signed(object, 0x40U);
  const auto right = wrap_add(left, load_signed(object, 0x14U));
  const auto bottom = wrap_add(top, load_signed(object, 0x18U));

  if (x < left || y < top || right <= x || bottom <= y) {
    local[0] = 0xffU;
    local[1] = 0xffU;
  } else {
    local[0] = signed_viewport_cell(wrap_subtract(x, left));
    local[1] = signed_viewport_cell(wrap_subtract(y, top));
  }

  if (static_cast<const std::uint8_t*>(object)[0x54U] == 0xffU) {
    current_coordinate[0] = 0xffU;
  }
  if (hooks.equal(current_coordinate.data(), local.data()) == 0U) {
    (void)hooks.copy(current_coordinate.data(), local.data());
  }
  return current_coordinate.data();
}

}  // namespace caocao::native
