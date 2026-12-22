#pragma once

#include <caocao/native/campaign_transition_messages.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace campaign_transition_messages_test_support {

struct Vector {
  std::string name;
  std::uint32_t procedure;
  std::uint8_t flag;
  std::uint32_t query;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::string name;
    std::string procedure;
    std::string flag;
    std::string query;
    if (!std::getline(fields, name, '\t') ||
        !std::getline(fields, procedure, '\t') ||
        !std::getline(fields, flag, '\t') ||
        !std::getline(fields, query, '\t')) {
      return {};
    }
    vectors.push_back({
        name, parse_hex(procedure),
        static_cast<std::uint8_t>(parse_hex(flag)), parse_hex(query)});
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string text_label(std::uintptr_t text) {
  switch (text) {
    case 0x0048C994U: return "c994";
    case 0x0048C9ACU: return "c9ac";
    case 0x0048C9C4U: return "c9c4";
    case 0x0048C9DCU: return "c9dc";
    case 0x0048CA10U: return "ca10";
    case 0x0048CA48U: return "ca48";
    case 0x0048CA98U: return "ca98";
    case 0x0048CAC4U: return "cac4";
    case 0x0048CAFCU: return "cafc";
    case 0x0048CB50U: return "cb50";
    case 0x0048CB70U: return "cb70";
    case 0x0048CB94U: return "cb94";
    case 0x0048CBE0U: return "cbe0";
    default: return hex32(static_cast<std::uint32_t>(text));
  }
}

inline std::uint32_t __fastcall restore(
    void* receiver, void*, std::uintptr_t text,
    std::uint32_t mode) noexcept {
  context().trace += "restore:receiver=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver))) +
      ":text=" + text_label(text) + ":mode=" + hex32(mode) + ";";
  return 0U;
}

inline std::uint32_t __cdecl query(
    const void* text, std::int32_t mode) noexcept {
  context().trace += "query:text=" +
      text_label(reinterpret_cast<std::uintptr_t>(text)) +
      ":mode=" + hex32(static_cast<std::uint32_t>(mode)) + ";";
  return context().vector->query;
}

inline void __fastcall selection(
    void* receiver, void*, std::uint32_t action, std::int32_t target,
    std::uint8_t state, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  context().trace += "select:receiver=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(receiver))) +
      ":action=" + hex32(action) +
      ":target=" + hex32(static_cast<std::uint32_t>(target)) +
      ":state=" + hex32(state) + ":first=" + hex32(first) +
      ":second=" + hex32(second) + ":third=" + hex32(third) + ";";
}

inline std::string run(const Vector& vector) {
  auto& hooks = caocao::native::campaign_transition_message_dependencies();
  std::uint8_t flag = vector.flag;
  hooks.restore = &restore;
  hooks.query_campaign_transition_followup_dependencies = &query;
  hooks.select_campaign_transition_first_page_dependencies = &selection;
  hooks.flag_run_campaign_transition_followup = &flag;
  context().vector = &vector;
  context().trace.clear();

  const auto result = vector.procedure == 0x004333D2U
      ? caocao::native::query_campaign_transition()
      : caocao::native::prepare_campaign_transition();

  caocao::native::reset_campaign_transition_message_dependencies();
  context().vector = nullptr;
  return "name=" + vector.name + " result=" + hex32(result) +
         " flag=" + hex32(flag) + " events=" + context().trace;
}

inline std::string expected(const Vector& vector) {
  std::string events;
  if (vector.procedure == 0x004333D2U) {
    events = "restore:receiver=004b5df0:text=c994:mode=0000009d;"
             "query:text=c9ac:mode=00000000;";
  } else {
    events =
        "restore:receiver=004b5df0:text=c9c4:mode=0000009d;"
        "select:receiver=004b5df0:action=00000000:target=0000009d:"
        "state=000000ff:first=00000000:second=00000001:third=00000001;"
        "restore:receiver=004b5df0:text=c9dc:mode=00000000;";
    events += vector.flag == 0U
        ? "restore:receiver=004b5df0:text=ca10:mode=0000009d;"
          "restore:receiver=004b5df0:text=ca48:mode=0000009d;"
        : "restore:receiver=004b5df0:text=ca98:mode=0000009d;"
          "restore:receiver=004b5df0:text=cac4:mode=0000009d;"
          "restore:receiver=004b5df0:text=cafc:mode=0000009d;";
    events += "query:text=cb50:mode=00000000;";
    events += (vector.query & 0xffU) == 0U
        ? "restore:receiver=004b5df0:text=cb70:mode=00000000;"
        : "restore:receiver=004b5df0:text=cb94:mode=00000000;"
          "restore:receiver=004b5df0:text=cbe0:mode=0000009d;";
  }
  const auto result = (vector.query & 0xffU) == 0U ? 1U : 0U;
  return "name=" + vector.name + " result=" + hex32(result) +
         " flag=" + hex32(vector.flag) + " events=" + events;
}

}  // namespace campaign_transition_messages_test_support
