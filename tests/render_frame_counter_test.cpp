#include "support/render_frame_counter_fixture.hpp"

#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <string>

int main() {
  const auto vectors = render_frame_counter_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/render_frame_counter.tsv");
  if (vectors.size() != 5U) return 10;
  for (const auto& vector : vectors) {
    const auto output = render_frame_counter_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" lock=") == std::string::npos ||
        output.find(" trace=") == std::string::npos) {
      return 11;
    }
  }

  auto* const native_counter =
      reinterpret_cast<std::uint8_t*>(0x00497A70U);
  const auto original_counter = *native_counter;
  DWORD original_protection = 0;
  if (VirtualProtect(native_counter, sizeof(*native_counter), PAGE_READWRITE,
                     &original_protection) == FALSE) {
    return 20;
  }
  caocao::native::set_native_image_mapped(true);
  caocao::native::set_render_frame_lock_count(0xFEU);
  caocao::native::retain_render_frame();
  caocao::native::release_render_frame();
  const auto mapped_counter = caocao::native::render_frame_lock_count();
  caocao::native::set_render_frame_lock_count(0U);
  caocao::native::set_native_image_mapped(false);
  *native_counter = original_counter;
  VirtualProtect(native_counter, sizeof(*native_counter), original_protection,
                 &original_protection);
  if (mapped_counter != 0xFEU) return 21;
  return 0;
}
