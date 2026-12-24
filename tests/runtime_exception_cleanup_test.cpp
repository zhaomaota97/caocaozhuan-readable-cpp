#include <caocao/native/runtime_exception_cleanup.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>

namespace {

struct CleanupCall {
  void* base{};
  std::uint32_t stride{};
  std::int32_t count{};
  std::uint32_t destroy{};
  bool called{};
};

CleanupCall recorded{};

void __stdcall record_cleanup(
    void* base, std::uint32_t stride, std::int32_t count,
    caocao::native::ObjectDestructor destroy) noexcept {
  recorded.base = base;
  recorded.stride = stride;
  recorded.count = count;
  recorded.destroy = reinterpret_cast<std::uint32_t>(destroy);
  recorded.called = true;
}

std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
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
    const auto guard = parse_hex(fields[2]);
    const auto base = parse_hex(fields[3]);
    const auto stride = parse_hex(fields[4]);
    const auto count = parse_hex(fields[5]);
    const auto destroy = parse_hex(fields[6]);
    const auto function = parse_hex(fields[1]);
    recorded = {};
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

    const bool called = recorded.called;
    const auto expected_base = function == 0x004814B8U ? base : base;
    const auto expected_stride =
        function == 0x004814B8U ? stride : stride;
    if (called != (guard == 0U) ||
        (called && (reinterpret_cast<std::uint32_t>(recorded.base) !=
                        expected_base ||
                    recorded.stride != expected_stride ||
                    static_cast<std::uint32_t>(recorded.count) != count ||
                    recorded.destroy != destroy))) {
      std::cerr << "cleanup mismatch for " << fields[0] << '\n';
      return 7;
    }
  }
  return 0;
}
