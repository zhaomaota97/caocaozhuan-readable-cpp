#include <caocao/native/map_resource_loading.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct Vector { std::string name; std::uint8_t selector; };
struct Trace {
  std::vector<std::string> calls;
  std::uint8_t selector = 0;
  std::uint32_t index = 0xFFFFFFFFU;
  std::uint16_t* container = nullptr;
};
Trace trace;

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("vector file is unavailable");
  std::string header, line;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto separator = line.find(char(9));
    if (separator == std::string::npos) throw std::runtime_error("bad row");
    const auto text = line.substr(separator + 1);
    std::size_t consumed = 0;
    const auto value = std::stoul(text, &consumed, 16);
    if (consumed != text.size() || value > 0xFFU) {
      throw std::runtime_error("bad selector");
    }
    vectors.push_back({line.substr(0, separator),
                       static_cast<std::uint8_t>(value)});
  }
  return vectors;
}

std::string hex(std::uint32_t value, int width) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(width) << value;
  return stream.str();
}

std::uint8_t __fastcall read_selector(const void*, void*) noexcept {
  trace.calls.emplace_back("select:4ac63c");
  return trace.selector;
}

void* __fastcall construct_holder(void* holder, void*) noexcept {
  *static_cast<std::uint32_t*>(holder) = 0x11111111U;
  trace.calls.emplace_back("construct:11111111");
  return holder;
}
bool __fastcall open_resource(void* holder, void*, const char* path) noexcept {
  trace.calls.emplace_back(std::string("open:") + path + ":" +
                           hex(*static_cast<std::uint32_t*>(holder), 8));
  return true;
}

std::uint32_t __fastcall probe_container(void*, void*) noexcept {
  trace.calls.emplace_back("probe:4aeb38");
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(trace.container));
}

std::uint32_t __fastcall decode_resource(
    void* holder, void*, std::uint32_t index, void* output) noexcept {
  trace.index = index;
  trace.calls.emplace_back(
      "decode:" + hex(index, 4) + ":" +
      hex(*static_cast<std::uint32_t*>(holder), 8) + ":" +
      (output == trace.container ? "match" : "mismatch"));
  return 0xCAFEU;
}

std::uint32_t __fastcall close_holder(std::uint32_t* holder) noexcept {
  trace.calls.emplace_back("close:" + hex(holder[0], 8));
  holder[0] = 0;
  return 1U;
}
std::uint32_t __fastcall query_container(
    void*, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  trace.calls.emplace_back(
      "query:4aeb38:" + hex(offset, 8) + ":" + hex(first_index, 8) +
      ":" + hex(count, 8));
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(trace.container));
}

void __cdecl refresh_display() noexcept {
  trace.calls.emplace_back("refresh");
}

void __cdecl initialize_grid() noexcept {
  trace.calls.emplace_back("grid");
}

std::uint32_t __fastcall destroy_holder(std::uint32_t* holder) noexcept {
  trace.calls.emplace_back("destroy:" + hex(holder[0], 8));
  holder[0] = 0;
  return 1U;
}
void prepare(std::uint8_t selector, std::uint16_t* container) {
  using namespace caocao::native;
  reset_map_resource_load_dependencies();
  trace = {};
  trace.selector = selector;
  trace.container = container;
  auto& hooks = map_resource_load_dependencies();
  hooks.read_selector_44f9a0 = &read_selector;
  hooks.construct_holder_4032b0 = &construct_holder;
  hooks.open_resource_41fb35 = &open_resource;
  hooks.probe_container_40e090 = &probe_container;
  hooks.decode_resource_41fc89 = &decode_resource;
  hooks.close_holder_4192c5 = &close_holder;
  hooks.query_container_47fa40 = &query_container;
  hooks.refresh_display_40bc37 = &refresh_display;
  hooks.initialize_grid_4276f3 = &initialize_grid;
  hooks.destroy_holder_4032d0 = &destroy_holder;
}

void print(const Vector& vector, std::uint16_t* container) {
  prepare(vector.selector, container);
  container[0] = 0xCCCCU;
  container[1] = 0xDDDDU;
  caocao::native::load_map_resource_428857();
  std::cout << "case=" << vector.name
            << " selector=" << hex(vector.selector, 2)
            << " index=" << hex(trace.index, 4)
            << " container=" << hex(container[0], 4)
            << " preserved=" << hex(container[1], 4) << " calls=";
  for (std::size_t index = 0; index < trace.calls.size(); ++index) {
    if (index != 0) std::cout << '>';
    std::cout << trace.calls[index];
  }
  std::cout << '\n';
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  try {
    std::uint16_t container[2]{};
    for (const auto& vector : load_vectors(argv[1])) {
      print(vector, container);
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
