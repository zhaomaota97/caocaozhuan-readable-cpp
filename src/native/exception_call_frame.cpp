#include <caocao/native/exception_call_frame.hpp>

#include <caocao/native/exception_frame_bridge.hpp>

#include <intrin.h>

#include <cstdint>

extern "C" std::uint32_t __stdcall _CallSettingFrame(
    void* callback, void* frame_object, std::int32_t call_type) noexcept;

namespace caocao::native {
namespace {

struct ExceptionRegistration {
  std::uint32_t previous;
  std::uint32_t handler;
  std::uint32_t handler_data;
  std::uint32_t frame_object;
  std::uint32_t state;
};

static_assert(sizeof(ExceptionRegistration) == 0x14U,
              "native exception registration must contain five dwords");

CallSettingFrameEntry setting_frame_entry = &_CallSettingFrame;

}  // namespace

CallSettingFrameEntry& call_setting_frame_dependencies() noexcept {
  return setting_frame_entry;
}

void reset_call_setting_frame_dependencies() noexcept {
  setting_frame_entry = &_CallSettingFrame;
}

#pragma warning(push)
#pragma warning(disable : 4733)
std::uint32_t __cdecl call_frame_with_exception_handler(
    void* frame_object, void* handler_data, void* callback,
    std::uint32_t state_seed, std::int32_t call_type) noexcept {
  ExceptionRegistration registration{};
  registration.handler = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(&exception_frame_handler_bridge));
  registration.handler_data = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(handler_data));
  registration.frame_object = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(frame_object));
  registration.state = state_seed + 1U;

#if defined(_M_IX86)
  const auto previous = __readfsdword(0);
  registration.previous = previous;
  __writefsdword(
      0, static_cast<unsigned long>(
             reinterpret_cast<std::uintptr_t>(&registration)));
  const auto result = call_setting_frame_dependencies()(
      callback, frame_object, call_type);
  __writefsdword(0, previous);
  return result;
#else
  registration.previous = 0U;
  return call_setting_frame_dependencies()(
      callback, frame_object, call_type);
#endif
}
#pragma warning(pop)

}  // namespace caocao::native
