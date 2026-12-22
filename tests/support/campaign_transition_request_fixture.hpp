#pragma once

#include <caocao/native/campaign_transition_followup_actions.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace campaign_transition_request_test_support {

constexpr std::size_t kRequestOffset = 0x13U;
constexpr std::size_t kRequestStride = 3U;
constexpr std::size_t kRequestCapacity = 200U;
constexpr std::size_t kTableSize =
    kRequestOffset + kRequestStride * kRequestCapacity;

struct Vector {
  std::string name;
  std::uint8_t target{0};
  std::uint8_t index{0};
  std::uint8_t extra{0};
  std::array<bool, kRequestCapacity> blank{};
};

struct Context {
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint8_t parse_byte(const std::string& text) {
  std::size_t consumed = 0U;
  const auto value = std::stoul(text, &consumed, 16);
  if (consumed != text.size() || value > 0xffU) {
    throw std::runtime_error("invalid byte");
  }
  return static_cast<std::uint8_t>(value);
}

inline std::string hex8(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    stream << std::setw(2) << static_cast<std::uint32_t>(bytes[index]);
  }
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open request vectors");
  std::string header;
  if (!std::getline(stream, header)) throw std::runtime_error("missing header");
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    std::string name;
    std::string target;
    std::string index;
    std::string extra;
    std::string blanks;
    if (!(fields >> name >> target >> index >> extra >> blanks)) {
      throw std::runtime_error("malformed request row");
    }
    Vector vector;
    vector.name = name;
    vector.target = parse_byte(target);
    vector.index = parse_byte(index);
    vector.extra = parse_byte(extra);
    if (blanks == "all") {
      vector.blank.fill(true);
    } else if (blanks != "none") {
      std::istringstream items(blanks);
      std::string item;
      while (std::getline(items, item, ',')) {
        const auto slot = parse_byte(item);
        if (slot >= kRequestCapacity) throw std::runtime_error("bad slot");
        vector.blank[slot] = true;
      }
    }
    vectors.push_back(vector);
  }
  if (vectors.empty()) throw std::runtime_error("request file is empty");
  return vectors;
}

inline void* __fastcall initialize_object(void* object) noexcept {
  context().events += "init;";
  return object;
}

inline void __fastcall destroy_object(void* object) noexcept {
  context().events += "destroy;";
  (void)object;
}

inline std::uint32_t __cdecl title_action(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  context().events += "title=" + hex32(mode) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(arguments))) + ';';
  return 1U;
}

inline void __fastcall detail_dialog(
    void* dialog, void*, std::uint32_t class_index,
    std::uint32_t selection_x, std::uint32_t selection_y) noexcept {
  (void)dialog;
  context().events += "detail=" + hex32(class_index) + ':' +
      hex32(selection_x) + ':' + hex32(selection_y) + ';';
}

inline caocao::native::CampaignTransitionRequestDependencies dependencies() {
  return {&initialize_object, &destroy_object, &title_action, &detail_dialog};
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, kTableSize> table;
  table.fill(0xa5U);
  for (std::size_t index = 0; index < vector.blank.size(); ++index) {
    if (vector.blank[index]) {
      table[kRequestOffset + index * kRequestStride] = 0xffU;
    }
  }

  auto& current = context();
  current.events.clear();
  using namespace caocao::native;
  reset_campaign_transition_request_dependencies();
  campaign_transition_request_dependencies() = dependencies();
  const auto result = insert_campaign_transition_request_40d79c(
      table.data(), nullptr, vector.target, vector.index, vector.extra);
  reset_campaign_transition_request_dependencies();

  return "name=" + vector.name + " result=" + hex8(result) +
      " table=" + hex_bytes(table.data(), table.size()) + " events=" +
      current.events;
}

}  // namespace campaign_transition_request_test_support
