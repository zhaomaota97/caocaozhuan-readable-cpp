#include <caocao/native/native_forwarders.hpp>

#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

using namespace caocao::native;

enum class Operation {
  audio,
  classify,
  selected_copy,
  bounded_copy,
  initialize_action_dialog_container_dependencies_slot_1,
  initialize_action_dialog_constructor_dependencies_slot_1,
};

struct Vector {
  const char* name;
  Operation operation;
  std::uint32_t holder;
  std::uint32_t index;
  std::uint16_t coordinate;
  std::uint8_t action;
  std::uint32_t range_result;
  std::uint32_t audio_result;
};

struct State {
  alignas(4) std::uint8_t storage[16] = {};
  std::ostringstream events;
  const Vector* vector = nullptr;
};

State* active = nullptr;

std::string hex2(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(2) << (value & 0xffU);
  return output.str();
}

std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::uint32_t __fastcall audio_entry(void* holder, void*) noexcept {
  active->events << "audio:" << hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(holder))) << ':';
  return active->vector->audio_result;
}

std::uint8_t __cdecl action_entry(
    const std::uint8_t* coordinate) noexcept {
  active->events << "action:" << hex2(coordinate[0]) << hex2(coordinate[1])
                 << ':';
  return active->vector->action;
}

std::uint32_t __cdecl range_entry(std::uint32_t action) noexcept {
  active->events << "range:" << action << ':';
  return active->vector->range_result;
}

std::uint8_t* __fastcall copy_entry(void* object, void*) noexcept {
  active->events << "object:" << hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) << ':';
  return active->storage;
}

void* __fastcall initialize_entry(void* object, void*) noexcept {
  active->events << "initialize:"
                 << (object == active->storage ? "self" : "foreign") << ':';
  auto* const words = static_cast<std::uint32_t*>(object);
  words[0] = 0x11111111U;
  words[1] = 0x22222222U;
  return object;
}

std::uint32_t execute(const Vector& vector, std::string& events) {
  State state;
  state.vector = &vector;
  active = &state;
  reset_native_forwarder_dependencies();
  auto& hooks = native_forwarder_dependencies();
  hooks.audio_is_playing = &audio_entry;
  hooks.action_code = &action_entry;
  hooks.action_range = &range_entry;
  hooks.copy_nondigits = &copy_entry;
  hooks.initialize_text_layout = &initialize_entry;

  std::uint32_t result = 0;
  switch (vector.operation) {
    case Operation::audio:
      result = cd_audio_is_playing_holder(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.holder)));
      break;
    case Operation::classify: {
      const std::uint8_t coordinate[2] = {
          static_cast<std::uint8_t>(vector.coordinate),
          static_cast<std::uint8_t>(vector.coordinate >> 8),
      };
      result = classify_tile_action(coordinate);
      break;
    }
    case Operation::selected_copy: {
      result = copy_selected_record_nondigits(&vector.index) ==
                       state.storage
                   ? 1U
                   : 0U;
      break;
    }
    case Operation::bounded_copy: {
      auto* const returned = copy_record_nondigits_below_512(vector.index);
      if (vector.index >= 0x200U) state.events << "copy:none:";
      result = returned == state.storage ? 1U : 0U;
      break;
    }
    case Operation::initialize_action_dialog_container_dependencies_slot_1:
    case Operation::initialize_action_dialog_constructor_dependencies_slot_1: {
      state.storage[0] = 0xA5;
      state.storage[1] = 0xA5;
      state.storage[2] = 0xA5;
      state.storage[3] = 0xA5;
      auto* const returned =
          vector.operation == Operation::initialize_action_dialog_container_dependencies_slot_1
              ? initialize_game_object_initialize_slot_1(state.storage)
              : initialize_game_object_initialize_slot_2(state.storage);
      const auto words = reinterpret_cast<const std::uint32_t*>(state.storage);
      state.events << "vtable:" << hex8(words[0]) << ':'
                   << "tail:" << hex8(words[1]) << ':';
      result = returned == state.storage ? 1U : 0U;
      break;
    }
  }

  events = state.events.str();
  reset_native_forwarder_dependencies();
  active = nullptr;
  return result;
}

constexpr std::array<Vector, 17> kVectors = {{
    {"audio", Operation::audio, 0x1234, 0, 0, 0, 0, 0x90A0B0C0U},
    {"audio-zero", Operation::audio, 0, 0, 0, 0, 0, 0},
    {"audio-high", Operation::audio, 0xDEADBEEF, 0, 0, 0, 0, 0xFFFFFFFFU},
    {"classify-12", Operation::classify, 0, 0, 0x0203, 0x12, 1, 0},
    {"classify-15", Operation::classify, 0, 0, 0x0708, 0x15, 0, 0},
    {"classify-11", Operation::classify, 0, 0, 0x0101, 0x11, 1, 0},
    {"classify-ff", Operation::classify, 0, 0, 0xFFFE, 0xFF, 0, 0},
    {"selected-0", Operation::selected_copy, 0, 0, 0, 0, 0, 0},
    {"selected-1", Operation::selected_copy, 0, 1, 0, 0, 0, 0},
    {"selected-1ff", Operation::selected_copy, 0, 0x1FF, 0, 0, 0, 0},
    {"selected-max", Operation::selected_copy, 0, 0xFFFFFFFFU, 0, 0, 0, 0},
    {"bounded-1ff", Operation::bounded_copy, 0, 0x1FF, 0, 0, 0, 0},
    {"bounded-200", Operation::bounded_copy, 0, 0x200, 0, 0, 0, 0},
    {"bounded-max", Operation::bounded_copy, 0, 0xFFFFFFFFU, 0, 0, 0, 0},
    {"initialize-473010", Operation::initialize_action_dialog_container_dependencies_slot_1, 0, 0, 0, 0, 0, 0},
    {"initialize-4730b0", Operation::initialize_action_dialog_constructor_dependencies_slot_1, 0, 0, 0, 0, 0, 0},
    {"audio-zero-secondary", Operation::audio, 0xCAFEBABE, 0, 0, 0, 0, 7},
}};

void print_rows() {
  for (const auto& vector : kVectors) {
    std::string events;
    const auto result = execute(vector, events);
    std::cout << "name=" << vector.name << " result=" << hex8(result)
              << " events=" << events << '\n';
  }
}

bool run_checks() {
  for (const auto& vector : kVectors) {
    std::string events;
    const auto result = execute(vector, events);
    const bool result_is_valid = vector.operation == Operation::audio ||
            vector.operation == Operation::classify
        ? result == (vector.operation == Operation::audio
                         ? vector.audio_result
                         : vector.range_result)
        : result == (vector.operation == Operation::bounded_copy &&
                             vector.index >= 0x200U
                         ? 0U
                         : 1U);
    if (!result_is_valid || events.empty()) {
      std::cerr << vector.name << ": result " << result << " events "
                << events << '\n';
      return false;
    }
  }
  return true;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 2 && std::string(argv[1]) == "--probe") {
    print_rows();
    return 0;
  }
  return run_checks() ? 0 : 1;
}
