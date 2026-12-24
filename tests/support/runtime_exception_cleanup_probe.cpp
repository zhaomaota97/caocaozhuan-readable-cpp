#include <caocao/native/runtime_exception_cleanup.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

bool called = false;
std::uint32_t called_base = 0;
std::uint32_t called_stride = 0;
std::uint32_t called_count = 0;
std::uint32_t called_destroy = 0;

void __stdcall record_cleanup(
    void* base, std::uint32_t stride, std::int32_t count,
    caocao::native::ObjectDestructor destroy) noexcept {
  called = true;
  called_base = reinterpret_cast<std::uint32_t>(base);
  called_stride = stride;
  called_count = static_cast<std::uint32_t>(count);
  called_destroy = reinterpret_cast<std::uint32_t>(destroy);
}

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  std::ifstream stream(argv[1]);
  if (!stream) return 3;
  std::string header;
  if (!std::getline(stream, header)) return 4;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 7> fields{};
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto end = line.find('\t', start);
      if (index + 1 == fields.size()) {
        fields[index] = line.substr(start);
      } else {
        if (end == std::string::npos) return 5;
        fields[index] = line.substr(start, end - start);
        start = end + 1;
      }
    }

    alignas(4) std::array<std::uint32_t, 32> storage{};
    auto* const frame = storage.data() + 12;
    const auto function = parse_hex(fields[1]);
    const auto guard = parse_hex(fields[2]);
    const auto base = parse_hex(fields[3]);
    const auto stride = parse_hex(fields[4]);
    const auto count = parse_hex(fields[5]);
    const auto destroy = parse_hex(fields[6]);
    called = false;
    called_base = 0;
    called_stride = 0;
    called_count = 0;
    called_destroy = 0;
    caocao::native::exception_range_cleanup_dependencies() =
        {&record_cleanup};
    if (function == 0x004814B8U) {
      frame[-8] = guard;
      frame[6] = destroy;
      caocao::native::cleanup_objects_before_base(
          frame, base, stride, count, destroy);
    } else if (function == 0x00481559U) {
      frame[-7] = guard;
      frame[3] = stride;
      frame[4] = count;
      frame[5] = destroy;
      caocao::native::cleanup_objects_after_base(frame, base, destroy);
    } else {
      return 6;
    }
    caocao::native::reset_exception_range_cleanup_dependencies();

    std::cout << "name=" << fields[0] << " called=" << called
              << " base=" << hex32(called_base)
              << " stride=" << hex32(called_stride)
              << " count=" << hex32(called_count)
              << " destroy=" << hex32(called_destroy) << '\n';
  }
  return 0;
}
