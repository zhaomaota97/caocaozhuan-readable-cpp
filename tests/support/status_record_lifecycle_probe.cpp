#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/object_lifecycle.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

using namespace caocao::native;

constexpr std::uint32_t kObjectBase = 0x0049CF68U;
constexpr std::size_t kObjectBytes = 0x81U * 0x40U;

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint32_t variant;
  std::int32_t count;
  std::uint32_t stride;
};

std::vector<std::uint32_t> events;
std::uintptr_t callback_base = 0;
std::uintptr_t registered_callback = 0;

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 0));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t size) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

void seed(std::uint8_t* bytes, std::size_t size, std::uint32_t variant) {
  for (std::size_t index = 0; index < size; ++index) {
    bytes[index] = static_cast<std::uint8_t>(
        index * 13U + 5U + variant * 37U);
  }
}

void* __fastcall probe_constructor(void* object) {
  const auto offset = reinterpret_cast<std::uintptr_t>(object) - callback_base;
  events.push_back(static_cast<std::uint32_t>(offset));
  const auto value = 0xA5A50000U + static_cast<std::uint32_t>(events.size());
  std::memcpy(object, &value, sizeof(value));
  return object;
}

void __fastcall probe_destructor(void* object) {
  const auto offset = reinterpret_cast<std::uintptr_t>(object) - callback_base;
  events.push_back(static_cast<std::uint32_t>(offset));
  const auto value = 0x5A5A0000U + static_cast<std::uint32_t>(events.size());
  std::memcpy(object, &value, sizeof(value));
}

std::int32_t __cdecl capture_registration(std::uint32_t callback) {
  registered_callback = callback;
  return 1;
}

std::string event_text() {
  std::ostringstream output;
  for (std::size_t index = 0; index < events.size(); ++index) {
    if (index != 0) output << ',';
    output << hex32(events[index]);
  }
  return output.str();
}

void seed_game_objects(std::uint32_t variant) {
  for (std::size_t index = 0; index < kObjectBytes; ++index) {
    set_differential_game_status_byte(
        kObjectBase + static_cast<std::uint32_t>(index),
        static_cast<std::uint8_t>(index * 29U + 11U + variant * 41U));
  }
}

Vector parse_vector(const std::string& line) {
  std::array<std::string, 5> fields;
  std::size_t start = 0;
  for (std::size_t index = 0; index < fields.size(); ++index) {
    const auto end = line.find('\t', start);
    fields[index] = line.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    start = end == std::string::npos ? line.size() : end + 1U;
  }
  return {fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
          static_cast<std::int32_t>(parse_hex(fields[3])),
          parse_hex(fields[4])};
}

std::string run_vector(const Vector& vector) {
  events.clear();
  registered_callback = 0;
  std::uint32_t result = 0;
  std::uint32_t hash = 0;
  std::uint32_t main_hash = 0;
  std::uint32_t sentinel_hash = 0;

  if (vector.function == 0x0042AAF0U) {
    std::array<std::uint8_t, 0x40> object{};
    seed(object.data(), object.size(), vector.variant);
    callback_base = reinterpret_cast<std::uintptr_t>(object.data());
    auto* returned = static_cast<std::uint8_t*>(
        status_record_constructor(object.data()));
    result = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(returned) - callback_base);
    hash = fnv1a(object.data(), object.size());
  } else if (vector.function == 0x00481440U ||
             vector.function == 0x004814E0U ||
             vector.function == 0x00481590U) {
    std::array<std::uint8_t, 0x200> storage{};
    seed(storage.data(), storage.size(), vector.variant);
    callback_base = reinterpret_cast<std::uintptr_t>(storage.data());
    if (vector.function == 0x00481440U) {
      construct_object_range_forward(
          storage.data(), vector.stride, vector.count,
          &probe_constructor, &probe_destructor);
    } else if (vector.function == 0x004814E0U) {
      destroy_object_range_reverse_default_destroy_action_objects(
          storage.data(), vector.stride, vector.count,
          &probe_destructor);
    } else {
      auto* end = storage.data() +
          static_cast<std::size_t>(vector.count) * vector.stride;
      destroy_object_range_reverse_construct_object_range_forward(
          end, vector.stride, vector.count, &probe_destructor);
    }
    hash = fnv1a(storage.data(), storage.size());
  } else {
    seed_game_objects(vector.variant);
    fixed_exit_registration_entry() = &capture_registration;
    if (vector.function == 0x00426824U) {
      initialize_status_record_objects();
    } else if (vector.function == 0x00426856U) {
      destroy_status_record_objects();
    } else if (vector.function == 0x00426815U) {
      initialize_status_record_objects_and_register_exit();
    }
    reset_fixed_exit_registration_entry();
    const auto snapshot = game_status_snapshot();
    main_hash = fnv1a(
        snapshot.objects_game_status_snapshot.data(), snapshot.objects_game_status_snapshot.size());
    sentinel_hash = fnv1a(snapshot.sentinel_object.data(),
                          snapshot.sentinel_object.size());
  }

  std::ostringstream output;
  output << "case=" << vector.name
         << " result=" << hex32(result)
         << " hash=" << hex32(hash)
         << " main=" << hex32(main_hash)
         << " sentinel=" << hex32(sentinel_hash)
         << " events=" << event_text()
         << " registration=" << hex32(
                static_cast<std::uint32_t>(registered_callback));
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
  return 0;
}

