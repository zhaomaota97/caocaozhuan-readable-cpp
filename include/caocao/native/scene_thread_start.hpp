#pragma once

#include <cstdint>

namespace caocao::native {

using SceneFileOpenEntry = std::uint32_t(__cdecl*)(
    void* handle_slot, const std::uint32_t* path, std::uint16_t mode) noexcept;
using SceneCreateThreadEntry = std::uint32_t(__stdcall*)(
    void* security, std::uint32_t stack_size, void* start_address,
    void* parameter, std::uint32_t creation_flags,
    std::uint32_t* thread_id) noexcept;
using SceneSetThreadPriorityEntry = int(__stdcall*)(
    void* thread, int priority) noexcept;

struct SceneThreadStartDependencies {
  SceneFileOpenEntry open_file;
  SceneCreateThreadEntry create_thread;
  SceneSetThreadPriorityEntry set_thread_priority;
};

SceneThreadStartDependencies& scene_thread_start_dependencies() noexcept;
void reset_scene_thread_start_dependencies() noexcept;

// Native function 0x00402F7F. Reset the scene object, store the two supplied
// state values, open the requested file through +8 and start the fixed
// 0x00402574 worker at elevated priority when creation succeeds.
std::uint32_t __fastcall start_scene_file_thread_402f7f(
    void* object, void* unused_edx, const std::uint32_t* path,
    std::uint32_t first, std::uint32_t second) noexcept;

}  // namespace caocao::native
