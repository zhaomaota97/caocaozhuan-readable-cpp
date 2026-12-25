#include "support/action_dialog_runtime_fixture.hpp"

#include <array>
#include <cstdint>
#include <cstring>
#include <string>

int main() {
  const auto vectors = action_dialog_runtime_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_runtime.tsv");
  if (vectors.size() != 22U) return 10;
  for (const auto& vector : vectors) {
    const auto output = action_dialog_runtime_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" ret=") == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" object=") == std::string::npos ||
        output.find(" item=") == std::string::npos) {
      return 11;
    }
  }

  caocao::native::reset_action_dialog_runtime_dependencies();
  const auto& defaults = caocao::native::action_dialog_runtime_dependencies();
  if (defaults.paint_panel == nullptr || defaults.process_draw_item == nullptr ||
      defaults.availability == nullptr || defaults.virtual_width == nullptr) {
    return 12;
  }

  std::array<std::uint8_t, 0x1c> object{};
  std::array<std::uint32_t, 1> type_table{0U};
  const auto type_table_address = reinterpret_cast<std::uintptr_t>(
      type_table.data());
  std::memcpy(object.data() + 0x18U, &type_table_address,
              sizeof(type_table_address));
  if (defaults.virtual_width(object.data(), nullptr, 0U) != 0x17U) return 13;
  return 0;
}
