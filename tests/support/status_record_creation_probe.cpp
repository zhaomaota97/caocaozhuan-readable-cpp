#include <caocao/native/game_status.hpp>
#include <caocao/native/status_records.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint16_t identifier;
  std::uint16_t x;
  std::uint16_t y;
  std::array<std::uint16_t, 6> arguments;
  std::uint16_t source_word;
  std::uint16_t source_type;
  std::uint16_t selected_word;
  std::uint16_t all_active;
  std::uint16_t record_index;
  std::uint16_t record_active;
  std::uint16_t record_state;
  std::uint16_t record_age;
  std::uint16_t existing_index;
  std::uint16_t existing_active;
  std::uint16_t existing_identifier;
  std::array<std::array<std::uint16_t, 3>, 4> bases;
  std::uint16_t child_result;
  std::uint16_t choice_x;
  std::uint16_t choice_y;
  std::uint16_t validation_result;
  std::uint16_t search_result;
  std::uint16_t state_slot;
  std::uint16_t state_value;
};

std::array<std::uint8_t, 4> source_object{};
std::vector<std::string> events;
std::uint16_t active_validation_result = 0U;
std::uint16_t active_search_result = 0U;
std::uint16_t active_choice_x = 0x3333U;
std::uint16_t active_choice_y = 0x4444U;
std::uint16_t active_child_result = 0x80U;

std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 0));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

void event(const std::string& value) {
  events.push_back(value);
}

void* __cdecl source_callback(std::uint16_t identifier) noexcept {
  event("source:" + hex32(identifier));
  return source_object.data();
}

std::uint16_t __cdecl validator_callback(
    std::uint16_t*, std::uint16_t*, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept {
  event("validate:" + std::to_string(width) + ":" +
        std::to_string(height) + ":" + std::to_string(direction));
  return active_validation_result;
}

std::uint32_t __cdecl search_callback(
    std::uint16_t* x, std::uint16_t* y) noexcept {
  event("search");
  if (active_search_result != 0U) {
    *x = 0x1111U;
    *y = 0x2222U;
  }
  return active_search_result;
}

void __cdecl choose_callback(
    std::uint16_t* x, std::uint16_t* y, std::uint16_t mode) noexcept {
  event("choose:" + std::to_string(mode));
  *x = active_choice_x;
  *y = active_choice_y;
}

void __cdecl slot_callback(
    std::uint16_t type, std::uint16_t slot) noexcept {
  event("slot:" + hex32(type) + ":" + hex32(slot));
}

void* __cdecl child_create_callback(
    std::uint16_t identifier, std::uint16_t type) noexcept {
  event("create:" + hex32(identifier) + ":" + hex32(type));
  if (active_child_result >= 0x80U) return status_record_end_426aa8();
  return status_record_object_426aa8(active_child_result);
}

std::uint32_t __cdecl container_callback(
    void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  event("container:" + hex32(offset) + ":" + hex32(first) + ":" +
        hex32(count));
  return 0x50000000U + offset;
}

void __cdecl restore_callback() noexcept {
  event("restore");
}

std::uint32_t __cdecl finish_callback() noexcept {
  event("finish");
  return 0xabcdef01U;
}

std::uint32_t __cdecl typed_callback(
    std::uint16_t a0, std::uint16_t a1, std::uint16_t a2,
    std::uint16_t a3, std::uint16_t a4, std::uint16_t a5,
    std::uint16_t a6, std::uint16_t a7, std::uint16_t a8) noexcept {
  event("typed:" + hex32(a0) + ":" + hex32(a1) + ":" + hex32(a2) +
        ":" + hex32(a3) + ":" + hex32(a4) + ":" + hex32(a5) + ":" +
        hex32(a6) + ":" + hex32(a7) + ":" + hex32(a8));
  return 0U;
}

void seed_record(std::uint16_t index, std::uint16_t identifier,
                 std::uint16_t active, std::uint16_t state) {
  if (index >= 0x80U) return;
  const auto base = 0x0049cf68U + static_cast<std::uint32_t>(index) * 0x40U;
  set_differential_game_status_word(base + 0x28U, active);
  set_differential_game_status_word(base + 0x3aU, identifier);
  set_differential_game_status_word(base + 0x2eU, state);
  set_differential_game_status_word(base + 0x30U, state);
}

std::uint32_t hash_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < count; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

std::string record_result(const void* pointer) {
  if (pointer == status_record_end_426aa8()) return "end";
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  const auto base = reinterpret_cast<std::uintptr_t>(
      status_record_object_426aa8(0U));
  if (address < base || address >= base + 0x2000U ||
      (address - base) % 0x40U != 0U) {
    return "other";
  }
  return "index:" + hex32(static_cast<std::uint32_t>(
      (address - base) / 0x40U));
}

Vector parse_vector(const std::string& line) {
  std::array<std::string, 41> fields;
  std::size_t start = 0U;
  for (std::size_t index = 0; index < fields.size(); ++index) {
    const auto end = line.find('\t', start);
    fields[index] = line.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    start = end == std::string::npos ? line.size() : end + 1U;
  }
  Vector vector{fields[0], parse_hex(fields[1]),
      static_cast<std::uint16_t>(parse_hex(fields[2])),
      static_cast<std::uint16_t>(parse_hex(fields[3])),
      static_cast<std::uint16_t>(parse_hex(fields[4]))};
  for (std::size_t index = 0; index < vector.arguments.size(); ++index) {
    vector.arguments[index] =
        static_cast<std::uint16_t>(parse_hex(fields[5U + index]));
  }
  vector.source_word = static_cast<std::uint16_t>(parse_hex(fields[11]));
  vector.source_type = static_cast<std::uint16_t>(parse_hex(fields[12]));
  vector.selected_word = static_cast<std::uint16_t>(parse_hex(fields[13]));
  vector.all_active = static_cast<std::uint16_t>(parse_hex(fields[14]));
  vector.record_index = static_cast<std::uint16_t>(parse_hex(fields[15]));
  vector.record_active = static_cast<std::uint16_t>(parse_hex(fields[16]));
  vector.record_state = static_cast<std::uint16_t>(parse_hex(fields[17]));
  vector.record_age = static_cast<std::uint16_t>(parse_hex(fields[18]));
  vector.existing_index = static_cast<std::uint16_t>(parse_hex(fields[19]));
  vector.existing_active = static_cast<std::uint16_t>(parse_hex(fields[20]));
  vector.existing_identifier =
      static_cast<std::uint16_t>(parse_hex(fields[21]));
  for (std::size_t index = 0; index < vector.bases.size(); ++index) {
    for (std::size_t field = 0; field < 3U; ++field) {
      vector.bases[index][field] = static_cast<std::uint16_t>(parse_hex(
          fields[22U + index * 3U + field]));
    }
  }
  vector.child_result = static_cast<std::uint16_t>(parse_hex(fields[34]));
  vector.choice_x = static_cast<std::uint16_t>(parse_hex(fields[35]));
  vector.choice_y = static_cast<std::uint16_t>(parse_hex(fields[36]));
  vector.validation_result =
      static_cast<std::uint16_t>(parse_hex(fields[37]));
  vector.search_result =
      static_cast<std::uint16_t>(parse_hex(fields[38]));
  vector.state_slot = static_cast<std::uint16_t>(parse_hex(fields[39]));
  vector.state_value = static_cast<std::uint16_t>(parse_hex(fields[40]));
  return vector;
}

std::string run_vector(const Vector& vector) {
  reset_status_record_dependencies();
  seed_differential_game_status_state(0U, 0U);
  for (std::uint32_t index = 0U; index < 0x2000U; ++index) {
    set_differential_game_status_byte(0x0049cf68U + index, 0U);
  }
  events.clear();
  source_object.fill(0U);
  source_object[0] = static_cast<std::uint8_t>(vector.source_word);
  source_object[1] = static_cast<std::uint8_t>(vector.source_word >> 8U);
  source_object[2] = static_cast<std::uint8_t>(vector.source_type);
  set_selected_status_record_word_49cee4(vector.selected_word);
  for (std::uint16_t index = 0U; index < 15U; ++index) {
    set_game_status_state_byte(index, 0xffU);
    set_differential_game_status_byte(
        0x00498060U + index,
        static_cast<std::uint8_t>(vector.record_age + index));
  }
  if (vector.state_slot < 15U) {
    set_game_status_state_byte(
        vector.state_slot, static_cast<std::uint8_t>(vector.state_value));
  }
  if (vector.all_active != 0U) {
    for (std::uint16_t index = 0U; index < 0x80U; ++index) {
      set_differential_game_status_word(
          0x0049cf68U + static_cast<std::uint32_t>(index) * 0x40U + 0x28U,
          0x8000U);
    }
  }
  seed_record(vector.record_index, vector.identifier, vector.record_active,
              vector.record_state);
  seed_record(vector.existing_index, vector.existing_identifier,
              vector.existing_active, vector.record_state);
  clear_differential_status_base_records();
  for (std::uint16_t index = 0U; index < 4U; ++index) {
    set_differential_status_base_record(
        index, vector.bases[index][0], vector.bases[index][1],
        vector.bases[index][2]);
  }

  status_record_dependencies().source_record_4268cc = &source_callback;
  status_record_dependencies().validate_map_footprint_42830a =
      &validator_callback;
  status_record_dependencies().search_record_position_429017 =
      &search_callback;
  status_record_dependencies().choose_record_position_428dab =
      &choose_callback;
  status_record_dependencies().initialize_record_slot_426c6a =
      &slot_callback;
  status_record_dependencies().container_extent_47fa40 =
      &container_callback;
  status_record_dependencies().restore_palette_41e405 = &restore_callback;
  status_record_dependencies().finish_record_selection_426abd =
      &finish_callback;
  status_record_dependencies().create_with_fallback_428eb0 = &typed_callback;
  active_validation_result = vector.validation_result;
  active_search_result = vector.search_result;
  active_choice_x = vector.choice_x;
  active_choice_y = vector.choice_y;

  const auto pre_snapshot = game_status_snapshot();
  const auto pre_hash = hash_bytes(
      pre_snapshot.objects_49cf68.data(), pre_snapshot.objects_49cf68.size());
  std::uint32_t result = 0U;
  std::string return_value;
  std::uint16_t x = vector.x;
  std::uint16_t y = vector.y;
  if (vector.function == 0x00426DB2U) {
    return_value = record_result(create_status_record_426db2(
        vector.identifier, vector.source_type));
  } else if (vector.function == 0x00428EB0U) {
    result = create_status_record_with_fallback_428eb0(
        vector.identifier, x, y, vector.arguments[0], vector.arguments[1],
        vector.arguments[2], vector.arguments[3], vector.arguments[4],
        vector.arguments[5]);
  } else if (vector.function == 0x00429017U) {
    result = search_status_record_position_429017(&x, &y);
  } else if (vector.function == 0x0042909DU) {
    result = create_typed_status_record_42909d(
        vector.identifier, x, y, vector.arguments[0], vector.arguments[1],
        vector.arguments[2]);
  } else if (vector.function == 0x004290FBU) {
    result = status_record_is_not_four_4290fb(
        static_cast<std::int16_t>(vector.identifier));
  }

  const auto snapshot = game_status_snapshot();
  std::ostringstream trace;
  for (std::size_t index = 0U; index < events.size(); ++index) {
    if (index != 0U) trace << ',';
    trace << events[index];
  }
  std::ostringstream output;
  const auto append_hex = [&output](const char* name, std::uint32_t value) {
    output << ' ' << name << '=' << hex32(value);
  };
  output << "case=" << vector.name;
  append_hex("result", result);
  output << ' ' << "return=" << return_value;
  append_hex("pre", pre_hash);
  append_hex("records", hash_bytes(
      snapshot.objects_49cf68.data(), snapshot.objects_49cf68.size()));
  append_hex("state", hash_bytes(
      snapshot.state_bytes_49efb0.data(), snapshot.state_bytes_49efb0.size()));
  append_hex("age", hash_bytes(
      snapshot.age_bytes_498060.data(), snapshot.age_bytes_498060.size()));
  append_hex("bases", hash_bytes(
      status_base_record_snapshot().data(), status_base_record_snapshot().size()));
  append_hex("x", x);
  append_hex("y", y);
  append_hex("selected", snapshot.selected_word_49cee4);
  output << ' ' << "trace=" << trace.str();
  return output.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty()) std::cout << run_vector(parse_vector(line)) << '\n';
  }
  reset_status_record_dependencies();
  return 0;
}
