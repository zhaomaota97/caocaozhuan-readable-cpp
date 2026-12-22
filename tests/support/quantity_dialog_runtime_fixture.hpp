#pragma once

#include <caocao/native/quantity_dialog_initialization.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace quantity_dialog_runtime_test_support {

constexpr std::uint32_t kReceiver = 0x51000000U;

struct Vector {
  std::string name;
  std::uint32_t class_value{0};
  std::uint32_t field_value{0};
  std::uint32_t parent{0};
  std::uint32_t created_window{0};
  std::uint32_t resource{0};
  std::uint32_t text{0};
  std::uint32_t flag{0};
  std::uint32_t cleanup{0};
  std::int32_t result{0};
  std::uint32_t receiver_38{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string events;
  const void* object_base{nullptr};
};

struct Output {
  std::string events;
  std::int32_t result{0};
  std::array<std::uint8_t, 0x50> buffer{};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string format_fixed(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string class_value;
    std::string field_value;
    std::string parent;
    std::string created_window;
    std::string resource;
    std::string text;
    std::string flag;
    std::string cleanup;
    std::string value;
    std::string receiver_38;
    fields >> vector.name >> class_value >> field_value >> parent >>
        created_window >> resource >> text >> flag >> cleanup >> value >>
        receiver_38;
    vector.class_value = parse_hex(class_value);
    vector.field_value = parse_hex(field_value);
    vector.parent = parse_hex(parent);
    vector.created_window = parse_hex(created_window);
    vector.resource = parse_hex(resource);
    vector.text = parse_hex(text);
    vector.flag = parse_hex(flag);
    vector.cleanup = parse_hex(cleanup);
    vector.result = static_cast<std::int32_t>(parse_hex(value));
    vector.receiver_38 = parse_hex(receiver_38);
    result.push_back(vector);
  }
  return result;
}

inline std::uint32_t normalized(const void* object) {
  const auto raw = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object));
  const auto base = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().object_base));
  return raw >= base ? kReceiver + raw - base : raw;
}

inline std::uint32_t __cdecl class_half(const void* state) noexcept {
  auto& ctx = context();
  ctx.events += "class:object=" + format_fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(state))) + ";";
  return ctx.vector->class_value;
}

inline std::uint32_t __cdecl field(const void* entry) noexcept {
  auto& ctx = context();
  ctx.events += "field:object=" + format_fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(entry))) + ";";
  return ctx.vector->field_value;
}

inline void* __fastcall create(
    void* receiver, void*, void* parent, void* field_24) noexcept {
  auto& ctx = context();
  ctx.events += "create:object=" + format_fixed(normalized(receiver)) +
      ":parent=" + format_fixed(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(parent))) + ":field=" +
      format_fixed(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(field_24))) + ";";
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(ctx.vector->created_window));
}

inline void __cdecl render(const std::uint8_t* text) noexcept {
  context().events += "render:text=" + format_fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(text))) + ";";
}

inline std::int32_t __fastcall open(
    void* object, void*, std::uint32_t resource, void* parent) noexcept {
  auto& ctx = context();
  ctx.events += "open:object=" + format_fixed(normalized(object)) +
      ":resource=" + format_fixed(resource) + ":parent=" +
      format_fixed(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(parent))) + ";";
  return ctx.vector->result;
}

inline void __fastcall pump(void* object) noexcept {
  context().events += "pump:object=" + format_fixed(normalized(object)) + ";";
}

inline void __fastcall destroy(void* object) noexcept {
  context().events += "destroy:object=" + format_fixed(normalized(object)) +
      ";";
}

inline Output run(const Vector& vector) {
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.events.clear();
  std::array<std::uint8_t, 0x50> buffer;
  buffer.fill(0xA5U);
  std::memcpy(buffer.data() + 0x38, &vector.receiver_38,
              sizeof(vector.receiver_38));
  ctx.object_base = buffer.data();
  using namespace caocao::native;
  quantity_dialog_initialization_dependencies() = {
      nullptr, &class_half, &field, &create, &render, &open, &pump, &destroy,
  };
  const auto result = initialize_quantity_dialog_default_initialize(
      buffer.data(), nullptr, vector.resource,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.parent)),
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(vector.text)),
      vector.flag);
  reset_quantity_dialog_initialization_dependencies();
  ctx.object_base = nullptr;
  return {ctx.events, result, buffer};
}

inline std::uint32_t load_u32(const Output& output, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, output.buffer.data() + offset, sizeof(value));
  return value;
}

}  // namespace quantity_dialog_runtime_test_support
