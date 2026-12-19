#include <caocao/native/native_forwarders.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/win32_image_wrappers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kGameObjectVtable473010 = 0x00487288U;
constexpr std::uint32_t kGameObjectVtable4730b0 = 0x004873A0U;

std::uint32_t __fastcall default_audio_is_playing(void* holder, void*) noexcept {
  return cd_audio_is_playing_474531(holder);
}

std::uint8_t __cdecl default_action_code(
    const std::uint8_t* coordinate) noexcept {
  return action_code_at_tile_435991(coordinate);
}

std::uint32_t __cdecl default_action_range(std::uint32_t action) noexcept {
  return byte_in_12_16_435182(action);
}

std::uint8_t* __fastcall default_copy_nondigits(void* object, void*) noexcept {
  return copy_nondigits_407757(object);
}

void* __fastcall default_initialize_text_layout(
    void* object, void*) noexcept {
  return initialize_text_layout_object_473030(object);
}

constexpr NativeForwarderDependencies kDefaultDependencies = {
    &default_audio_is_playing,
    &default_action_code,
    &default_action_range,
    &default_copy_nondigits,
    &default_initialize_text_layout,
};

NativeForwarderDependencies dependencies = kDefaultDependencies;

void* action_record(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(kActionRecordBase + index * kActionRecordStride);
}

}  // namespace

NativeForwarderDependencies& native_forwarder_dependencies() noexcept {
  return dependencies;
}

void reset_native_forwarder_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall cd_audio_is_playing_holder_47462c(
    void* holder) noexcept {
  return native_forwarder_dependencies().audio_is_playing(holder, nullptr);
}

std::uint32_t __cdecl classify_tile_action_4351c0(
    const std::uint8_t* coordinate) noexcept {
  auto& hooks = native_forwarder_dependencies();
  return hooks.action_range(hooks.action_code(coordinate));
}

std::uint8_t* __fastcall copy_selected_record_nondigits_4430e0(
    const std::uint32_t* selector) noexcept {
  return native_forwarder_dependencies().copy_nondigits(
      action_record(*selector), nullptr);
}

std::uint8_t* __cdecl copy_record_nondigits_below_512_406760(
    std::uint32_t index) noexcept {
  if (index >= 0x200U) return nullptr;
  return native_forwarder_dependencies().copy_nondigits(
      action_record(index), nullptr);
}

void* __fastcall initialize_game_object_473010(void* object) noexcept {
  native_forwarder_dependencies().initialize_text_layout(object, nullptr);
  *reinterpret_cast<volatile std::uint32_t*>(object) = kGameObjectVtable473010;
  return object;
}

void* __fastcall initialize_game_object_4730b0(void* object) noexcept {
  native_forwarder_dependencies().initialize_text_layout(object, nullptr);
  *reinterpret_cast<volatile std::uint32_t*>(object) = kGameObjectVtable4730b0;
  return object;
}

}  // namespace caocao::native
