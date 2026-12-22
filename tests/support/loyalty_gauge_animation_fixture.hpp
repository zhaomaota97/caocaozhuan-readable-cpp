#pragma once

#include <caocao/native/loyalty_gauge_animation.hpp>
#include <caocao/native/timing_wait.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace loyalty_gauge_animation_test_support {

struct Vector {
  std::string name;
  std::string operation;
  std::uint8_t current;
  std::uint8_t delta;
  std::uint8_t expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x20> object{};
  std::string events;
};

inline std::uint32_t parse32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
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
    for (auto& field : fields) {
      const auto end = line.find('\t', start);
      field = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1;
    }
    result.push_back({
        fields[0],
        fields[1],
        static_cast<std::uint8_t>(parse32(fields[2])),
        static_cast<std::uint8_t>(parse32(fields[3])),
        static_cast<std::uint8_t>(parse32(fields[4])),
    });
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline Context& context() { static Context value; return value; }
inline void event(const std::string& text) { context().events += text + ';'; }

inline std::uint8_t __cdecl subtract(
    std::uint32_t first, std::uint32_t second) noexcept {
  event("subtract:" + hex8(first) + ":" + hex8(second));
  const auto value = static_cast<std::uint8_t>(first);
  const auto other = static_cast<std::uint8_t>(second);
  return other < value ? static_cast<std::uint8_t>(value - other) : 0U;
}

inline void __cdecl render(std::uint8_t value) noexcept {
  event("render:" + hex8(value));
}

inline void __fastcall wait(
    void* timing, void*, std::uint32_t amount) noexcept {
  const auto matches =
      timing == caocao::native::timing_deadline_object();
  event("wait:" + std::string(matches ? "timing" : "other") + ":" +
        hex32(amount));
}

inline void __fastcall window(
    void* object, void*, std::int32_t selector,
    std::int32_t mode) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(object);
  event("window:" + hex32(static_cast<std::uint32_t>(address)) + ":" +
        hex32(static_cast<std::uint32_t>(selector)) + ":" +
        hex32(static_cast<std::uint32_t>(mode)));
}

inline void __cdecl pump() noexcept {
  event("pump");
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.object.fill(0xA5U);
  current.object[0x12] = vector.current;
  current.events.clear();

  auto& hooks = caocao::native::loyalty_gauge_animation_dependencies();
  hooks.saturating_subtract_loyalty_gauge_animation_dependencies = &subtract;
  hooks.render_bar = &render;
  hooks.wait_animate_loyalty_gauge = &wait;
  hooks.render_window = &window;
  hooks.pump_messages_animate_loyalty_gauge = &pump;

  if (vector.operation == "increase") {
    caocao::native::animate_loyalty_gauge(
        current.object.data(), nullptr, vector.delta);
  } else if (vector.operation == "decrease") {
    caocao::native::animate_loyalty_gauge_decrease(
        current.object.data(), nullptr, vector.delta);
  } else {
    current.events = "unknown-operation;";
  }
  caocao::native::reset_loyalty_gauge_animation_dependencies();

  return "name=" + vector.name + " current=" +
      hex8(current.object[0x12]) + " events=" + current.events;
}

}  // namespace loyalty_gauge_animation_test_support
