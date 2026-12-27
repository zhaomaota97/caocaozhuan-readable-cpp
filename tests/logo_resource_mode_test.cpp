#include "support/logo_resource_mode_fixture.hpp"

#include <iostream>
#include <string>

namespace {

int failures = 0;

void check(bool condition, const std::string& message) {
  if (condition) return;
  std::cerr << "FAILED: " << message << '\n';
  failures += 1;
}

}  // namespace

int main() {
  using namespace logo_resource_mode_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/logo_resource_mode.tsv");
  check(vectors.size() == 17U, "expected seventeen logo mode vectors");
  if (vectors.size() != 17U) return 1;

  std::array<std::uint8_t, 0x20> container{};
  const std::uint32_t capacity = 0x20000U;
  const std::uint32_t data = 0x12340000U;
  std::memcpy(container.data() + 0x04, &capacity, sizeof(capacity));
  std::memcpy(container.data() + 0x0C, &data, sizeof(data));
  container[0x10] = 1U;
  const auto locate_block =
      caocao::native::logo_resource_mode_dependencies().locate_block;
  check(locate_block != nullptr &&
            locate_block(container.data(), 0x1ABC0U, 0U, 4U) ==
                data + 0x1ABC0U,
        "the default block lookup resolves container data pointers");

  const auto unchanged = run(vectors[0]);
  check(unchanged.find(" events= container=") != std::string::npos,
        "an unchanged zero mode performs no observable work");

  const auto high_dword = run(vectors[1]);
  check(high_dword.find("events=clear;read=1:LOGO.E5;block=1:0001abc0:"
                        "00000000:00000004;decode=1:00000008:1;close=1;"
                        "destroy=1;") != std::string::npos,
        "the complete dword, not only its low byte, controls comparison");

  const auto reload_three = run(vectors[5]);
  check(reload_three.find("decode=1:0000000b:1;") != std::string::npos,
        "mode three decodes resource index eleven");

  const auto mode_four = run(vectors[6]);
  check(mode_four.find("events= container=") != std::string::npos,
        "mode four stores but does not reload the logo resource");

  const auto masked_same = run(vectors[8]);
  check(masked_same.find("events= container=") != std::string::npos,
        "a wide request compares by its low byte");

  const auto config_diff = run(vectors[10]);
  check(config_diff.find("config-read=0000006b;"
                         "config-write=0000006b:02;") != std::string::npos,
        "a changed configuration is written after the resource path");

  const auto failed_read = run(vectors[12]);
  check(failed_read.find("read=1:LOGO.E5;block=1:") != std::string::npos &&
        failed_read.find("decode=1:00000009:1;") != std::string::npos,
        "a failed resource read does not suppress block lookup or decoding");

  const auto null_block = run(vectors[13]);
  check(null_block.find("block=1:0001abc0:00000000:00000004;"
                        "decode=1:0000000a:1;") != std::string::npos,
        "a null block result is still forwarded to decode");

  const auto old_byte = run(vectors[14]);
  check(old_byte.find("result=02 ") != std::string::npos &&
        old_byte.find("container=a5a5a5a503000000a5a5a5a5") !=
            std::string::npos,
        "only the receiver dword changes and the old low byte is returned");

  if (failures != 0) return 1;
  std::cout << "logo resource mode tests passed\n";
  return 0;
}
