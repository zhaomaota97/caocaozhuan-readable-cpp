#pragma once

#include <caocao/native/progress_resource_loading.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace progress_resource_loading_test_support {

struct Vector {
  std::string name;
  std::uint32_t open{0};
  std::uint32_t decoded_size{0};
  std::int32_t index{0};
  std::uint32_t output_present{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::array<std::uint32_t, 0x44> handle{};
  std::array<std::uint8_t, 0x20> output{};
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string fixed(std::uint32_t value) {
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
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto separator = line.find('\t', start);
      fields.push_back(line.substr(
          start, separator == std::string::npos ? std::string::npos
                                                : separator - start));
      if (separator == std::string::npos) break;
      start = separator + 1;
    }
    if (fields.size() != 5U) return {};
    result.push_back({fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
                      static_cast<std::int32_t>(parse_hex(fields[3])),
                      parse_hex(fields[4])});
  }
  return result;
}

inline void event(const std::string& value) {
  context().events += value + ';';
}

inline void* __fastcall init_handle(void* handle) noexcept {
  event("init");
  auto* words = static_cast<std::uint32_t*>(handle);
  words[0] = 0U;
  return handle;
}

inline bool __fastcall open_resource(
    void*, void*, const char*) noexcept {
  event("open");
  return context().vector->open != 0U;
}

inline std::uint32_t __fastcall decode_resource(
    void*, void*, std::int32_t index, void* output) noexcept {
  event("decode:index=" + fixed(static_cast<std::uint32_t>(index)) +
        ":output=" + (output != nullptr ? "yes" : "no"));
  if (output != nullptr)
    static_cast<std::uint8_t*>(output)[0] = 0xA5U;
  return context().vector->decoded_size;
}

inline std::uint32_t __fastcall close_handle(void*, void*) noexcept {
  event("close");
  return 1U;
}

inline std::uint32_t __fastcall destroy_handle(void*, void*) noexcept {
  event("destroy");
  return 1U;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.handle.fill(0U);
  ctx.output.fill(0U);
  ctx.events.clear();
  reset_progress_resource_loading_dependencies();
  auto& deps = progress_resource_loading_dependencies();
  deps.init_handle = &init_handle;
  deps.open_resource = &open_resource;
  deps.decode_resource = &decode_resource;
  deps.close_handle = &close_handle;
  deps.destroy_handle = &destroy_handle;
  void* output = vector.output_present != 0U ? ctx.output.data() : nullptr;
  const auto result = load_progress_resource_41b51e(
      "progress.e5s", vector.index, output);
  reset_progress_resource_loading_dependencies();
  std::ostringstream stream;
  stream << ctx.events << "result=" << fixed(result)
         << ":output=" << fixed(ctx.output[0]);
  return stream.str();
}

}  // namespace progress_resource_loading_test_support
