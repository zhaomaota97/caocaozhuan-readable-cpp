#pragma once

#include <caocao/native/action_panel_run.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_panel_run_test_support {

struct Vector {
  std::string name;
  std::uint8_t acting = 0;
  std::uint8_t target = 0;
  std::array<std::uint32_t, 2> ready{};
};

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 5> fields{};
    std::size_t start = 0;
    for (std::size_t field = 0; field < fields.size(); ++field) {
      const auto end = line.find('\t', start);
      fields[field] = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1;
    }
    result.push_back({
        fields[0],
        static_cast<std::uint8_t>(std::stoul(fields[1], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[2], nullptr, 16)),
        {static_cast<std::uint32_t>(std::stoul(fields[3], nullptr, 16)),
         static_cast<std::uint32_t>(std::stoul(fields[4], nullptr, 16))},
    });
  }
  return result;
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::size_t ready_index = 0;
  std::array<std::uint8_t, 0x620> receiver{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline void __fastcall initialize(
    void* receiver, void*, std::uint8_t acting,
    std::uint8_t target) noexcept {
  static_cast<std::uint8_t*>(receiver)[0x608] = 0xA5U;
  event("init:" + hex32(acting) + ':' + hex32(target));
}

inline void __fastcall update(void* receiver, void*) noexcept {
  event("update:" + hex32(static_cast<std::uint8_t*>(receiver)[0x608]));
}

inline void __fastcall render(void* receiver, void*) noexcept {
  event("render:" + hex32(static_cast<std::uint8_t*>(receiver)[0x608]));
}

inline void __fastcall secondary(void* receiver, void*) noexcept {
  event("secondary:" + hex32(static_cast<std::uint8_t*>(receiver)[0x608]));
}

inline std::uint32_t __fastcall ready(void* receiver, void*) noexcept {
  auto& current = context();
  const auto index = static_cast<std::uint8_t*>(receiver)[0x608];
  const auto result = current.vector->ready[current.ready_index];
  ++current.ready_index;
  event("ready:" + hex32(index) + ':' + hex32(result));
  return result;
}

inline void __fastcall finish(void* receiver, void*) noexcept {
  event("finish:" + hex32(static_cast<std::uint8_t*>(receiver)[0x608]));
}

inline void __fastcall tail(void* receiver, void*) noexcept {
  event("tail:" + hex32(static_cast<std::uint8_t*>(receiver)[0x608]));
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.ready_index = 0;
  current.receiver.fill(0);
  current.receiver[0x608] = 0x5AU;

  caocao::native::action_panel_run_dependencies() = {
      &initialize,
      &update,
      &render,
      &secondary,
      &ready,
      &finish,
      &tail,
  };
  caocao::native::run_action_panel_4064f1(
      current.receiver.data(), nullptr, vector.acting, vector.target);
  caocao::native::reset_action_panel_run_dependencies();

  return "name=" + vector.name + " byte608=" +
      hex32(current.receiver[0x608]) + " events=" + current.events;
}

}  // namespace action_panel_run_test_support
