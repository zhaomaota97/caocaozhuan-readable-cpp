#include <caocao/native/action_window_exit.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t operation{};
};

std::string events;
void event(const char* value) { events += value; }
void __cdecl initialize() noexcept { event("i"); }
void __cdecl register_exit() noexcept { event("r"); }
void __fastcall destroy(void* object) noexcept {
  event(object == nullptr ? "d=null" : "d=global");
}

std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

std::vector<Vector> load(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open action-window vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector;
    std::string operation;
    if (!std::getline(row, vector.name, '\t') ||
        !std::getline(row, operation, '\t')) {
      throw std::runtime_error("bad action-window row");
    }
    vector.operation = number(operation);
    result.push_back(vector);
  }
  return result;
}

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  try {
    auto& hooks = action_window_lifecycle_dependencies();
    hooks.initialize_action_window_lifecycle_dependencies = &initialize;
    hooks.register_exit_action_window_lifecycle_dependencies = &register_exit;
    hooks.destroy_windows = &destroy;
    for (const auto& vector : load(argv[1])) {
      if (argc == 3 && vector.name != argv[2]) continue;
      events.clear();
      std::uint32_t result = 0;
      if (vector.operation == 0x004785D6U) {
        initialize_action_window();
      } else if (vector.operation == 0x00478606U) {
        destroy_action_window_main();
      } else {
        result = 0xffffffffU;
      }
      std::cout << "name=" << vector.name << " result=" << hex32(result)
                << " events=" << events << '\n';
    }
    reset_action_window_lifecycle_dependencies();
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
