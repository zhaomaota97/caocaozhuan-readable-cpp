#include "support/file_open_fixture.hpp"

#include <algorithm>
#include <iostream>
#include <string>

namespace {

std::size_t count_trace(const std::string& text, const std::string& token) {
  std::size_t count = 0;
  std::size_t offset = 0;
  while ((offset = text.find(token, offset)) != std::string::npos) {
    ++count;
    offset += token.size();
  }
  return count;
}

bool contains(const std::string& text, const std::string& token) {
  return text.find(token) != std::string::npos;
}

struct FindProbe {
  void* handle = nullptr;
  std::uint32_t high = 0;
  std::uint32_t low = 0;
  std::string path;
  std::vector<void*> closes;
};

FindProbe find_probe;

void* __stdcall fake_find_first(
    const char* path, caocao::native::NativeFindData* data) noexcept {
  find_probe.path = path;
  data->file_size_high = find_probe.high;
  data->file_size_low = find_probe.low;
  return find_probe.handle;
}

std::int32_t __stdcall fake_find_close(void* handle) noexcept {
  find_probe.closes.push_back(handle);
  return 1;
}

std::uint32_t query_find_size(
    void* handle, std::uint32_t high, std::uint32_t low) {
  caocao::native::reset_file_find_dependencies();
  find_probe = {};
  find_probe.handle = handle;
  find_probe.high = high;
  find_probe.low = low;
  auto& dependencies = caocao::native::file_find_dependencies();
  dependencies.find_first_file = &fake_find_first;
  dependencies.find_close = &fake_find_close;
  return caocao::native::query_file_size_419330("FIND.DAT");
}

}  // namespace

int main() {
  using namespace file_open_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/file_open.tsv");
  if (vectors.size() != 25U) return 10;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (vector.name == "append-basic" && !contains(output, "result=ABCDEF")) {
      return 11;
    }
    if (vector.name == "join-prefix" &&
        !contains(output, "result=C:\\GAME\\IMSG.E5")) return 12;
    if (vector.name == "cwd-root" &&
        !contains(output, "result=C:\\GAME\\MARK.E5")) return 13;
    if (vector.name == "relative-root" &&
        !contains(output, "result=.\\IMSG.E5")) return 14;
    if (vector.name == "open-mode-three-read" &&
        (!contains(output, "create:CUR/IMSG.E5:80000000:00000001:00000003:00000080;") ||
         count_trace(output, "create:") != 1U)) return 15;
    if (vector.name == "open-write-seven-failures" &&
        (count_trace(output, "create:") != 7U ||
         !contains(output, "result=00000000"))) return 16;
    if (vector.name == "open-read-fallback-success" &&
        (count_trace(output, "create:") != 8U ||
         !contains(output, "relative:IMSG.E5;") ||
         !contains(output, "result=00000001"))) return 17;
    if (vector.name == "open-existing" &&
        count_trace(output, "create:") != 0U) return 18;
    if (vector.name == "open-or-create-existing" &&
        (count_trace(output, "create:") != 0U ||
         !contains(output, "result=00000001 final=00110000"))) return 20;
    if (vector.name == "open-or-create-success" &&
        (!contains(output, "create:IMSG.E5:c0000000:00000001:00000004:00000080;") ||
         !contains(output, "result=00000001 final=00000021"))) {
      std::cerr << vector.name << ": " << output << '\n';
      return 21;
    }
    if (vector.name == "open-or-create-failure" &&
        (!contains(output, "create:IMSG.E5:c0000000:00000001:00000004:00000080;") ||
         !contains(output, "result=00000000 final=ffffffff"))) {
      std::cerr << vector.name << ": " << output << '\n';
      return 22;
    }
  }

  using namespace caocao::native;
  reset_file_path_state();
  (void)build_game_path_418e90("A", "B");
  if (std::string(build_game_path_418e90(nullptr, "C")) != "A\\BC") return 19;

  const auto valid_handle = reinterpret_cast<void*>(0x1234U);
  if (query_find_size(valid_handle, 0, 0x5678U) != 0x5678U ||
      find_probe.path != "FIND.DAT" || find_probe.closes.size() != 1U ||
      find_probe.closes[0] != valid_handle) return 23;
  if (query_find_size(valid_handle, 1, 0x5678U) != 0U ||
      find_probe.closes.size() != 0U) return 24;
  const auto invalid_handle = reinterpret_cast<void*>(0xFFFFFFFFU);
  if (query_find_size(invalid_handle, 1, 0x5678U) != 0U ||
      find_probe.closes.size() != 1U ||
      find_probe.closes[0] != invalid_handle) return 25;
  if (query_find_size(nullptr, 1, 0x5678U) != 0U ||
      find_probe.closes.size() != 0U) return 26;
  reset_file_find_dependencies();
  return 0;
}
