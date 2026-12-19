#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>
#include <array>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace mci_audio_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t device;
  std::uint32_t notify_result;
  std::uint32_t status_result;
  std::uint32_t window;
  std::uint32_t clear_after_play;
  std::uint32_t mci_result;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open MCI vectors");
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string operation;
    std::string device;
    std::string notify;
    std::string status;
    std::string window;
    std::string clear;
    std::string result;
    row >> vector.name >> operation >> device >> notify >> status >> window >>
        clear >> result;
    if (!row) throw std::runtime_error("malformed MCI vector");
    vector.operation = parse_hex(operation);
    vector.device = parse_hex(device);
    vector.notify_result = parse_hex(notify);
    vector.status_result = parse_hex(status);
    vector.window = parse_hex(window);
    vector.clear_after_play = parse_hex(clear);
    vector.mci_result = parse_hex(result);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

namespace detail {

inline std::string events;
inline const Vector* current = nullptr;

inline std::uint32_t __stdcall send_command(
    std::uint32_t device, std::uint32_t message, std::uintptr_t flags,
    void* parameters) noexcept {
  events += "mci:" + hex8(device) + ':' + hex8(message) + ':' +
            hex8(static_cast<std::uint32_t>(flags));
  if (parameters != nullptr) {
    auto* words = static_cast<std::uint32_t*>(parameters);
    if (message == 0x0806U) {
      events += ':' + hex8(words[0]);
    } else if (message == 0x0803U) {
      const auto* type = *reinterpret_cast<const char* const*>(
          static_cast<const char*>(parameters) + 8);
      events += ":open=";
      events += type != nullptr ? type : "(null)";
    } else if (message == 0x0814U) {
      events += ':' + hex8(words[2]);
      words[1] = current->status_result;
    } else {
      events += ":ignored";
    }
  } else {
    events += ":null";
  }
  events += '/';
  if (message == 0x0806U && current->clear_after_play != 0U) {
    set_differential_global_value(0x00497ae0U, 0xffffU);
  }
  return current->mci_result;
}

struct CallbackState {
  MciSendCommandEntry entry = get_mci_send_command_entry();

  CallbackState() noexcept { set_mci_send_command_entry(&send_command); }
  ~CallbackState() noexcept { set_mci_send_command_entry(entry); }
};

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::events.clear();
  detail::current = &vector;
  detail::CallbackState callbacks;
  set_differential_global_value(0x00497ae0U, vector.device);
  set_game_window_handle_4b6a68(vector.window);

  std::uint32_t result = 0;
  std::array<std::uint32_t, 6> player{};
  switch (vector.operation) {
    case 0: result = mci_playback_state_41f707(); break;
    case 1: pause_mci_playback_41f76b(); break;
    case 2:
      result = play_mci_with_notification_41f7a1(vector.window);
      break;
    case 3: pause_current_mci_audio_41f8ba(); break;
    case 4: result = resume_current_mci_audio_41f8c9(); break;
    case 5: result = initialize_avi_device_41f072(); break;
    case 6: result = initialize_avi_device_41f05f(); break;
    case 7: result = initialize_avi_device_41f7fe(); break;
    case 8: result = mci_playback_is_paused_41f6b3(); break;
    case 9:
      result = seek_and_play_avi_41f3e4(&player, vector.window);
      break;
    default: throw std::runtime_error("unsupported MCI operation");
  }

  std::ostringstream output;
  output << "name=" << vector.name << " result=" << hex8(result)
         << " device=" << hex8(vector.device) << " object14="
         << hex8(player[5]) << " events=" << detail::events;
  return output.str();
}

}  // namespace mci_audio_test_support
