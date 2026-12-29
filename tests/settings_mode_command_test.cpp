#include <settings_mode_command_fixture.hpp>

#include <caocao/native/simple_dialog_forwarders.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <string>

namespace {

struct IntegrationCapture {
  std::uint32_t base_result = 0xa1b2c3d4U;
  std::uint32_t end_calls = 0;
  std::uint32_t end_window = 0;
  std::int32_t end_result = -1;
};

IntegrationCapture integration_capture;

std::uint32_t __fastcall capture_base_dispatch(
    void*, void*, std::uint32_t, std::uintptr_t,
    std::uintptr_t) noexcept {
  return integration_capture.base_result;
}

std::intptr_t __stdcall capture_end_dialog(
    void* window, std::intptr_t result) noexcept {
  ++integration_capture.end_calls;
  integration_capture.end_window = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  integration_capture.end_result = static_cast<std::int32_t>(result);
  return 1;
}

int verify_mode_commands_reach_public_result() noexcept {
  alignas(8) std::array<std::uint8_t, 0x80> receiver{};
  receiver.fill(0xffU);
  std::array<void*, 2> vtable = {nullptr, &capture_base_dispatch};
  const auto vtable_address = vtable.data();
  std::memcpy(receiver.data(), &vtable_address, sizeof(vtable_address));

  constexpr std::uint32_t dialog_window = 0x12345678U;
  std::memcpy(receiver.data() + 0x24U, &dialog_window,
              sizeof(dialog_window));

  auto& simple = caocao::native::simple_dialog_forwarder_dependencies();
  const auto saved_simple = simple;
  simple.end_dialog = &capture_end_dialog;
  caocao::native::reset_settings_mode_command_dependencies();

  struct CommandCase {
    std::uint32_t wparam;
    std::uint8_t expected_mode;
  };
  constexpr std::array<CommandCase, 4> commands{{
      {0x00000507U, 1U},
      {0x00000508U, 2U},
      {0x00000509U, 3U},
      {0x0000050bU, 4U},
  }};

  for (const auto& command : commands) {
    receiver[0x28U] = 0xffU;
    integration_capture.end_calls = 0;
    integration_capture.end_window = 0;
    integration_capture.end_result = -1;
    const auto result = caocao::native::dispatch_settings_mode_command(
        receiver.data(), nullptr, 0x0111U, command.wparam, 0U);
    if (receiver[0x28U] != command.expected_mode ||
        integration_capture.end_calls != 1U ||
        integration_capture.end_window != dialog_window ||
        integration_capture.end_result != 0 ||
        result != integration_capture.base_result) {
      simple = saved_simple;
      caocao::native::reset_settings_mode_command_dependencies();
      return 20;
    }
  }

  receiver[0x28U] = 0x4aU;
  integration_capture.end_calls = 0;
  (void)caocao::native::dispatch_settings_mode_command(
      receiver.data(), nullptr, 0x0002U, 0U, 0U);
  if (receiver[0x28U] != 0x4aU || integration_capture.end_calls != 0U) {
    simple = saved_simple;
    caocao::native::reset_settings_mode_command_dependencies();
    return 21;
  }

  simple = saved_simple;
  caocao::native::reset_settings_mode_command_dependencies();
  return 0;
}

}  // namespace

int main() {
  using namespace settings_mode_command_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/settings_mode_command.tsv");
  if (vectors.size() != 8U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.events.find("dispatch=00000000:" + hex32(vector.message) + ':' +
                           hex32(vector.wparam) + ':' + hex32(vector.lparam) +
                           ';') == std::string::npos) return 2;
    if (output.events.find("return=" + hex32(vector.dispatch_result) + ';') ==
        std::string::npos) return 3;
    if (vector.message == 0x111U) {
      std::uint32_t expected_mode = 0;
      switch (vector.wparam & 0xFFFFU) {
        case 0x507U: expected_mode = 1; break;
        case 0x508U: expected_mode = 2; break;
        case 0x509U: expected_mode = 3; break;
        case 0x50BU: expected_mode = 4; break;
        default: break;
      }
      const auto mode = expected_mode == 0U ? std::string{} :
          "mode=00000024:" + hex32(expected_mode) + ';';
      if (output.events.find(mode) == std::string::npos) return 4;
    } else if (output.events.find("mode=") != std::string::npos) {
      return 5;
    }
  }
  const auto integration_result = verify_mode_commands_reach_public_result();
  if (integration_result != 0) return integration_result;
  return 0;
}
