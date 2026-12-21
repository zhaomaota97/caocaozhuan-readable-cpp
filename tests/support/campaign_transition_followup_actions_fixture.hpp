#pragma once

#include <caocao/native/campaign_transition_followup_actions.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace campaign_transition_followup_actions_test_support {

struct Vector {
  std::string name;
  std::string function;
  std::uint8_t flag{0};
  std::uint32_t query{0};
  std::array<bool, 0x68> active{};
  std::array<std::uint8_t, 0x68> bands{};
  std::uint32_t score500{0};
  std::uint32_t score250{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
  std::uint8_t flag{0};
  std::uint32_t object{0};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_u32(const std::string& text) {
  std::size_t consumed = 0U;
  const auto value = std::stoul(text, &consumed, 16);
  if (consumed != text.size()) throw std::runtime_error("invalid number");
  return static_cast<std::uint32_t>(value);
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_byte(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline void trace(const std::string& value) {
  context().trace += value;
  context().trace += ';';
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open followup vectors");
  std::string header;
  if (!std::getline(stream, header)) throw std::runtime_error("missing header");
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    std::string values[7];
    for (auto& value : values) {
      if (!std::getline(fields, value, '\t')) {
        throw std::runtime_error("malformed followup row");
      }
    }
    Vector vector;
    vector.name = values[0];
    vector.function = values[1];
    vector.flag = static_cast<std::uint8_t>(parse_u32(values[2]));
    vector.query = parse_u32(values[3]);
    if (values[4] != "-") {
      std::istringstream scans(values[4]);
      std::string scan;
      while (std::getline(scans, scan, ',')) {
        const auto colon = scan.find(':');
        if (colon == std::string::npos) throw std::runtime_error("bad scan");
        const auto index = static_cast<std::uint8_t>(
            parse_u32(scan.substr(0U, colon)));
        if (index >= vector.active.size()) throw std::runtime_error("bad index");
        vector.active[index] = true;
        vector.bands[index] = static_cast<std::uint8_t>(
            parse_u32(scan.substr(colon + 1U)));
      }
    }
    vector.score500 = parse_u32(values[5]);
    vector.score250 = parse_u32(values[6]);
    vectors.push_back(vector);
  }
  if (vectors.empty()) throw std::runtime_error("followup file is empty");
  return vectors;
}

inline std::uint32_t __fastcall restore(void* receiver, void*,
    std::uintptr_t text, std::uint32_t mode) noexcept {
  trace("r=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver))) + ':' +
      hex32(static_cast<std::uint32_t>(text)) + ':' + hex32(mode));
  return 0U;
}

inline void __fastcall event(void* receiver, void*, std::uint32_t action,
    std::uint32_t value, std::uint32_t first,
    std::uint32_t second) noexcept {
  trace("e=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver))) + ':' + hex32(action) +
      ':' + hex32(value) + ':' + hex32(first) + ':' + hex32(second));
}

inline void __fastcall selection(void* receiver, void*, std::uint32_t action,
    std::int32_t target, std::uint8_t state, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept {
  trace("s=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver))) + ':' + hex32(action) +
      ':' + hex32(static_cast<std::uint32_t>(target)) + ':' +
      hex_byte(state) + ':' + hex32(first) + ':' + hex32(second) + ':' +
      hex32(third));
}

inline std::uint32_t __cdecl query(const void* text, std::int32_t) noexcept {
  trace("q=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(text))));
  return context().vector->query;
}

inline void __fastcall sound(void* state, void*, std::int32_t id,
    std::int32_t restart) noexcept {
  trace("a=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(state))) + ':' +
      hex32(static_cast<std::uint32_t>(id)) + ':' +
      hex32(static_cast<std::uint32_t>(restart)));
}

inline void __fastcall deadline(void* object, void*,
    std::int32_t ticks) noexcept {
  trace("d=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' +
      hex32(static_cast<std::uint32_t>(ticks)));
}

inline void __cdecl wait() noexcept { trace("w"); }

inline std::uint8_t __fastcall grow(void* record, void*,
    std::uint8_t amount, std::int32_t rebuild) noexcept {
  trace("g=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ':' + hex_byte(amount) +
      ':' + hex32(static_cast<std::uint32_t>(rebuild)));
  return amount;
}

inline std::uint32_t __fastcall score500(const void* record, void*) noexcept {
  trace("l5=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))));
  return context().vector->score500;
}

inline std::uint32_t __fastcall score250(const void* record, void*) noexcept {
  trace("l2=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))));
  return context().vector->score250;
}

inline void __fastcall cap500(std::uint32_t* object, void*,
    std::uint32_t limit) noexcept {
  trace("c5=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' + hex32(limit));
}

inline void __fastcall cap250(std::uint32_t* object, void*,
    std::uint32_t limit) noexcept {
  trace("c2=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' + hex32(limit));
}

inline void __cdecl clamped_add(void* object, std::uint32_t amount) noexcept {
  trace("v=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' + hex32(amount));
}

inline std::uint32_t __cdecl title(std::uint32_t mode,
    const std::uint32_t* arguments) noexcept {
  trace("t=" + hex32(mode) + ':' + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(arguments))));
  return 1U;
}

inline std::uint8_t __fastcall record_byte(const void* record,
    void*) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record));
  const auto index = static_cast<std::uint8_t>(
      (address - 0x004A1140U) / 0x19U);
  const auto active = context().vector->active[index];
  trace("b=" + hex_byte(index) + ':' + hex_byte(active ? 1U : 0U));
  return active ? 1U : 0U;
}

inline std::uint8_t __fastcall state_band(const void* record,
    void*) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record));
  const auto index = static_cast<std::uint8_t>(
      (address - 0x004A1140U) / 0x19U);
  const auto band = context().vector->bands[index];
  trace("n=" + hex_byte(index) + ':' + hex_byte(band));
  return band;
}

inline std::uint8_t __fastcall insert(void* table, void*,
    std::uint8_t index, std::uint8_t value, std::uint8_t extra) noexcept {
  trace("i=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(table))) + ':' + hex_byte(index) +
      ':' + hex_byte(value) + ':' + hex_byte(extra));
  return 0U;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.flag = vector.flag;
  current.object = 0x004B2CBCU;
  caocao::native::campaign_transition_followup_dependencies() = {
      &restore,
      &event,
      &selection,
      &query,
      &sound,
      &deadline,
      &wait,
      &grow,
      &score500,
      &score250,
      &cap500,
      &cap250,
      &clamped_add,
      &title,
      &record_byte,
      &state_band,
      &insert,
      &current.flag,
      &current.object,
  };
  if (vector.function == "followup") {
    caocao::native::run_campaign_transition_followup_4347ff();
  } else {
    caocao::native::run_campaign_transition_unit_table_434d33();
  }
  caocao::native::reset_campaign_transition_followup_dependencies();
  return "name=" + vector.name + " trace=" + current.trace +
      "flag=" + hex_byte(current.flag) + "object=" + hex32(current.object);
}

}  // namespace campaign_transition_followup_actions_test_support
