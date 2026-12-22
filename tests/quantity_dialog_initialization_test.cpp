#include <quantity_dialog_initialization_fixture.hpp>

#include <sstream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::string format_hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

}  // namespace

int main() {
  using namespace quantity_dialog_initialization_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/quantity_dialog_initialization.tsv");
  if (vectors.size() != 10U) return 1;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.result != vector.init_result) return 2;
    if (load_u32(output, 0x44U) != vector.action) return 3;
    if (load_u8(output, 0x40U) != 1U) return 4;
    if (load_u32(output, 0x3CU) != vector.flag) return 5;
    if (load_u8(output, 0x41U) != (vector.factor & 0xFFU)) return 6;
    const auto factor = vector.factor & 0xFFU;
    const auto multiplier = factor < 10U ? 10U :
        (factor < 100U ? 100U : 1000U);
    const auto digits = factor < 10U ? 1U : (factor < 100U ? 2U : 3U);
    if (load_u32(output, 0x48U) != multiplier) return 7;
    if (load_u8(output, 0x4CU) != digits) return 8;
    if (!contains(output.events,
                  "init:object=" + format_hex32(vector.window) +
                      ":command=00000140:window=" +
                      format_hex32(vector.window) +
                      ":text=00000000:flag=" + format_hex32(vector.flag))) {
      return 9;
    }
  }
  return 0;
}
