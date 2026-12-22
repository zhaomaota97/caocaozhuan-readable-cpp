#include <caocao/native/cd_audio_state.hpp>
#include <caocao/native/fixed_receiver_wrappers.hpp>
#include <caocao/native/micro_wrappers.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace {

std::uint32_t stop_calls = 0;
std::uint32_t terminate_calls = 0;
std::uint32_t observed_device = 0;
std::uint32_t observed_parameter = 0;
std::uint32_t stop_result = 0x13579BDFU;
std::uint32_t terminate_result = 0x2468ACE0U;

std::uint32_t __cdecl stop_hook(void* device,
                                std::uint32_t parameter) noexcept {
  ++stop_calls;
  observed_device = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(device));
  observed_parameter = parameter;
  return stop_result;
}

std::uint32_t __stdcall terminate_hook() noexcept {
  ++terminate_calls;
  return terminate_result;
}

void reset_state() noexcept {
  using namespace caocao::native;
  reset_cd_audio_state_dependencies();
  reset_micro_wrapper_dependencies();
  reset_small_passthrough_wrapper_dependencies();
  reset_fixed_receiver_wrapper_dependencies();
  cd_audio_state_dependencies().stop = &stop_hook;
  micro_wrapper_dependencies().terminate_cd_audio = &terminate_hook;
  stop_calls = 0;
  terminate_calls = 0;
  observed_device = 0;
  observed_parameter = 0;
}

bool test_destroy_default() noexcept {
  using namespace caocao::native;
  reset_state();
  std::array<std::uint8_t, 0x20> holder{};
  holder.fill(0x5A);
  const std::uint32_t device = 0x11223344U;
  const std::uint32_t track = 0xAABBCCDDU;
  std::memcpy(holder.data() + 4, &device, sizeof(device));
  std::memcpy(holder.data() + 0x0C, &track, sizeof(track));

  const auto result = destroy_system_close_audio(holder.data(), nullptr);
  std::uint32_t cleared = 1;
  std::memcpy(&cleared, holder.data() + 0x0C, sizeof(cleared));
  return result == stop_result && stop_calls == 1U && terminate_calls == 0U &&
      observed_device == device && observed_parameter == 0U && cleared == 0U;
}

bool test_terminate_default_chain() noexcept {
  using namespace caocao::native;
  reset_state();
  std::array<std::uint8_t, 0x20> holder{};
  const std::uint32_t device = 0x55667788U;
  const std::uint32_t track = 0x01020304U;
  std::memcpy(holder.data() + 4, &device, sizeof(device));
  std::memcpy(holder.data() + 0x0C, &track, sizeof(track));

  const auto result = initialize_test_terminate_default_chain(holder.data(), nullptr);
  std::uint32_t cleared = 1;
  std::memcpy(&cleared, holder.data() + 0x0C, sizeof(cleared));
  return result == terminate_result && stop_calls == 1U &&
      terminate_calls == 1U && observed_device == device &&
      observed_parameter == 0U && cleared == 0U;
}

bool test_fixed_dependency_default_chain() noexcept {
  using namespace caocao::native;
  reset_state();
  std::array<std::uint8_t, 0x20> holder{};
  const std::uint32_t device = 0x99AABBCCU;
  const std::uint32_t track = 0xDEADBEEFU;
  std::memcpy(holder.data() + 4, &device, sizeof(device));
  std::memcpy(holder.data() + 0x0C, &track, sizeof(track));
  const auto initialize = fixed_receiver_wrapper_dependencies()
                              .initialize_fixed_receiver_wrapper_dependencies_slot_4;
  const auto result = initialize(holder.data(), nullptr);
  std::uint32_t cleared = 1;
  std::memcpy(&cleared, holder.data() + 0x0C, sizeof(cleared));
  return result == terminate_result && stop_calls == 1U &&
      terminate_calls == 1U && observed_device == device &&
      observed_parameter == 0U && cleared == 0U;
}

}  // namespace

int main() {
  if (!test_destroy_default()) return 10;
  if (!test_terminate_default_chain()) return 11;
  if (!test_fixed_dependency_default_chain()) return 12;
  return 0;
}
