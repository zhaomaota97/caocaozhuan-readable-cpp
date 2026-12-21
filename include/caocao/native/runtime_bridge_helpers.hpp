#pragma once

#include <cstdint>

namespace caocao::native {

using RuntimeBridgeSceneRenderEntry = void (__fastcall*)(
    void* scene, void* unused_edx, std::int32_t center_x,
    std::int32_t center_y) noexcept;
using RuntimeBridgeDeadlineEntry = void (__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using RuntimeBridgePumpEntry = void (__cdecl*)() noexcept;
using RuntimeBridgeOverviewEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, const std::uint8_t* message) noexcept;

struct RuntimeBridgeHelperDependencies {
  RuntimeBridgeSceneRenderEntry render_scene_403014;
  RuntimeBridgeDeadlineEntry set_deadline_403340;
  RuntimeBridgePumpEntry pump_42c4e0;
  RuntimeBridgeOverviewEntry forward_overview_468ebe;
};

RuntimeBridgeHelperDependencies& runtime_bridge_helper_dependencies() noexcept;
void reset_runtime_bridge_helper_dependencies() noexcept;

// Native function 0x00421879. Render fixed scene object 0x00492788 with the two
// supplied signed centre coordinates, set a four-tick deadline on fixed timing
// object 0x004B1B18, then pump the native message/timing path once.
void __fastcall present_scene_event_421879(
    void* unused_receiver, void* unused_edx, std::int32_t center_x,
    std::int32_t center_y) noexcept;

// Native function 0x004698AF. Construct the exact eight-byte overview message
// {FF,00,00,01,00,00,00,00}, forward it to 0x00468EBE with the original
// receiver, and preserve the callee's full EAX result.
std::uint32_t __fastcall send_overview_message_4698af(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
