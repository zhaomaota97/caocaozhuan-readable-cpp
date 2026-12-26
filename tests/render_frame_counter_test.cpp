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

  auto* const native_counter = static_cast<std::uint8_t*>(VirtualAlloc(
      nullptr, 0x1000U, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
  if (native_counter == nullptr) {
    return 20;
  }
  caocao::native::set_render_frame_lock_storage_for_testing(
      reinterpret_cast<std::uintptr_t>(native_counter));
  caocao::native::set_native_image_mapped(true);
  caocao::native::set_render_frame_lock_count(0xFEU);
  caocao::native::retain_render_frame();
  caocao::native::release_render_frame();
  const auto mapped_counter = caocao::native::render_frame_lock_count();
  caocao::native::set_render_frame_lock_count(0U);
  caocao::native::set_native_image_mapped(false);
  caocao::native::set_render_frame_lock_storage_for_testing(0U);
  (void)VirtualFree(native_counter, 0U, MEM_RELEASE);
  if (mapped_counter != 0xFEU) return 21;
  return 0;
}
