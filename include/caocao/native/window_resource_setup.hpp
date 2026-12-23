#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct WindowResourcePoint {
  std::int32_t x;
  std::int32_t y;
};

inline constexpr std::size_t kRegisteredWindowCount = 21;
inline constexpr std::size_t kRegisteredWindowClassCount = 17;

struct WindowResourceSetupState {
  std::array<void*, kRegisteredWindowCount> windows{};
};

using WindowClassRegistrationEntry = std::uint32_t (__cdecl*)(
    void*) noexcept;
using WindowResourceCreateEntry = void* (__stdcall*)(
    std::uint32_t extended_style, const char* class_name,
    const char* window_name, std::uint32_t style, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height,
    void* parent, void* menu, void* instance, void* parameter) noexcept;
using WindowResourceClientToScreenEntry = std::int32_t (__stdcall*)(
    void* window, WindowResourcePoint* point) noexcept;
using WindowResourceRegisterSurfaceEntry = std::uint32_t (__cdecl*)(
    void* window, std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept;
using WindowResourceSelectSurfaceEntry = void (__cdecl*)(
    std::int32_t index) noexcept;

struct WindowResourceSetupDependencies {
  std::array<WindowClassRegistrationEntry, kRegisteredWindowClassCount>
      register_classes;
  WindowResourceCreateEntry create_window;
  WindowResourceClientToScreenEntry client_to_screen;
  WindowResourceRegisterSurfaceEntry register_surface;
  WindowResourceSelectSurfaceEntry select_surface;
};

WindowResourceSetupDependencies& window_resource_setup_dependencies() noexcept;
void reset_window_resource_setup_dependencies() noexcept;
WindowResourceSetupState& window_resource_setup_state() noexcept;
void reset_window_resource_setup_state() noexcept;

// Register the original child-window classes, then create and register all 21
// child surfaces in their fixed order and geometry. A class-registration
// failure returns without changing the selected draw surface. A child-window
// creation failure selects draw surface zero before returning failure; the
// complete success path selects it as well.
std::uint32_t __cdecl initialize_window_resources(void* instance) noexcept;

}  // namespace caocao::native
