#pragma once

#include <caocao/native/session_input_message.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace session_input_message_test_support {

struct Vector {
  std::string name;
  std::uint32_t session_seed = 0U;
  std::uint32_t session_present = 0U;
  std::uint32_t message = 0U;
  std::uint32_t wparam = 0U;
  std::uint32_t lparam = 0U;
  std::uint32_t capture_current = 0U;
  std::uint32_t hit_result = 0U;
  std::uint32_t first_index = 0U;
  std::uint32_t second_index = 0U;
  std::uint32_t def_result = 0U;
  std::uint32_t default_result = 0U;
  std::string expected;
};

struct Context {
  const void* session = nullptr;
  const Vector* vector = nullptr;
  unsigned index_reads = 0U;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& value) {
  if (value.empty()) return 0U;
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0U; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 13> columns;
    std::size_t start = 0U;
    for (std::size_t index = 0U; index < columns.size(); ++index) {
      const auto end = line.find('\t', start);
      columns[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      if (end == std::string::npos) break;
      start = end + 1U;
    }
    Vector vector;
    vector.name = columns[0];
    vector.session_seed = parse_hex(columns[1]);
    vector.session_present = parse_hex(columns[2]);
    vector.message = parse_hex(columns[3]);
    vector.wparam = parse_hex(columns[4]);
    vector.lparam = parse_hex(columns[5]);
    vector.capture_current = parse_hex(columns[6]);
    vector.hit_result = parse_hex(columns[7]);
    vector.first_index = parse_hex(columns[8]);
    vector.second_index = parse_hex(columns[9]);
    vector.def_result = parse_hex(columns[10]);
    vector.default_result = parse_hex(columns[11]);
    vector.expected = columns[12];
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline void trace(const std::string& text) {
  context().events += text + ';';
}

inline std::string session_name(const void* receiver) {
  if (context().session != nullptr && receiver == context().session) {
    return "dialog";
  }
  return "other";
}

inline std::string point_text(const caocao::native::SessionInputPoint* point) {
  return hex32(static_cast<std::uint32_t>(point->x)) + ':' +
         hex32(static_cast<std::uint32_t>(point->y));
}

inline std::uint32_t __stdcall call_def_window_proc(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  (void)window;
  trace("defproc:" + hex32(message) + ':' + hex32(wparam) + ':' +
        hex32(lparam));
  return context().vector->def_result;
}

inline std::uint32_t __stdcall call_default_window_proc(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  (void)window;
  trace("default:" + hex32(message) + ':' + hex32(wparam) + ':' +
        hex32(lparam));
  return context().vector->default_result;
}

inline void* __stdcall get_capture() noexcept {
  return context().vector->capture_current != 0U
      ? reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x12345678U))
      : nullptr;
}

inline void __fastcall track_hover(
    void* session, void*, const caocao::native::SessionInputPoint* point) noexcept {
  trace("track:" + session_name(session) + ':' + point_text(point));
}

inline void __fastcall enter_hover(
    void* session, void*, const caocao::native::SessionInputPoint* point) noexcept {
  trace("enter:" + session_name(session) + ':' + point_text(point));
}

inline void __fastcall release_hover(
    void* session, void*, const caocao::native::SessionInputPoint* point) noexcept {
  trace("release:" + session_name(session) + ':' + point_text(point));
}

inline std::uint8_t __fastcall hit_test(
    void* session, void*, std::uint32_t x, std::uint32_t y) noexcept {
  trace("hit:" + session_name(session) + ':' + hex32(x) + ':' + hex32(y));
  return static_cast<std::uint8_t>(context().vector->hit_result);
}

inline void __fastcall apply_selection(
    void* session, void*, std::uint32_t selection) noexcept {
  trace("apply:" + session_name(session) + ':' + hex32(selection & 0xFFU));
}

inline void __fastcall prepare_selection(void* session, void*) noexcept {
  trace("prepare:" + session_name(session));
}

inline std::uint8_t __fastcall read_selected_index(
    void* session, void*) noexcept {
  trace("read:" + session_name(session));
  const auto index = context().index_reads++;
  return static_cast<std::uint8_t>(index == 0U
      ? context().vector->first_index
      : context().vector->second_index);
}

inline void __fastcall toggle_selection(
    void* session, void*, std::uint32_t selection) noexcept {
  trace("toggle:" + session_name(session) + ':' + hex32(selection & 0xFFU));
}

inline void __fastcall finalize_selection(void* session, void*) noexcept {
  trace("finalize:" + session_name(session));
}

inline void* session_slot = nullptr;

inline caocao::native::SessionInputMessageDependencies dependencies() {
  return {
      &session_slot,
      &call_def_window_proc,
      &call_default_window_proc,
      &get_capture,
      &track_hover,
      &enter_hover,
      &release_hover,
      &hit_test,
      &apply_selection,
      &prepare_selection,
      &read_selected_index,
      &toggle_selection,
      &finalize_selection,
  };
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x120> session;
  session.fill(static_cast<std::uint8_t>(vector.session_seed));
  auto& current = context();
  current.session = vector.session_present == 0U ? nullptr : session.data();
  current.vector = &vector;
  current.index_reads = 0U;
  current.events.clear();
  session_slot = vector.session_present == 0U ? nullptr : session.data();

  caocao::native::session_input_message_dependencies() = dependencies();
  const auto result = caocao::native::dispatch_session_input_message(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x12345678U)),
      vector.message, vector.wparam, vector.lparam);
  caocao::native::reset_session_input_message_dependencies();

  return "name=" + vector.name + " session=" +
      (vector.session_present == 0U ? std::string("none")
                                    : hex_bytes(session.data(), session.size())) +
      " result=" + hex32(result) + " events=" + current.events;
}

}  // namespace session_input_message_test_support
