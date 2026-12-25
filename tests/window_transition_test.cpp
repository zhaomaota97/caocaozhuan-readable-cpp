#include "support/window_transition_fixture.hpp"

#include <caocao/native/native_object_wrappers.hpp>
#include <caocao/native/window_transition.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>

namespace {

template <typename Left, typename Right>
bool same_function(Left left, Right right) noexcept {
  return reinterpret_cast<const void*>(left) ==
         reinterpret_cast<const void*>(right);
}

}  // namespace

int main() {
  using namespace caocao::native;

  reset_window_transition_dependencies();
  if (transition_window_object() != fixed_surface_composite_storage()) {
    return 13;
  }
  const auto& defaults = window_transition_dependencies();
  const bool release_slots_wired =
      same_function(defaults.release_string_object,
                    &retain_window_activation) &&
      same_function(defaults.deactivate_string_object,
                    &release_window_activation) &&
      same_function(defaults.release_secondary_object,
                    &retain_window_surface) &&
      same_function(defaults.deactivate_secondary_object,
                    &release_window_surface);

  alignas(8) std::array<std::uint8_t, 0x0cU> holder{};
  void* const tracked_window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x12345678U));
  defaults.attach_toolbar(holder.data(), nullptr, tracked_window);
  void* stored_window = nullptr;
  std::memcpy(&stored_window, holder.data() + 8U, sizeof(stored_window));
  if (!release_slots_wired || stored_window != tracked_window) {
    std::cerr << __func__ << ':' << __LINE__ << '\n';
    return 12;
  }

  const auto vectors = window_transition_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_transition.tsv");
  if (vectors.size() != 80U) return 10;
  for (const auto& vector : vectors) {
    const auto output = window_transition_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" object=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
