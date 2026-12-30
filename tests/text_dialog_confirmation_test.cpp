#include <text_dialog_confirmation_fixture.hpp>

#include <caocao/native/text_dialog_save_load.hpp>

#include <array>
#include <cstdint>
#include <string>

namespace {

std::size_t count(const std::string& text, const std::string& part) {
  std::size_t total = 0;
  std::size_t offset = 0;
  while ((offset = text.find(part, offset)) != std::string::npos) {
    ++total;
    offset += part.size();
  }
  return total;
}

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::string wiring_events;

int __cdecl record_format(
    char*, const char*, int, const char*) noexcept {
  wiring_events += "format;";
  return 0;
}

std::uint32_t __cdecl record_confirmation(
    void*, const char*, const char* prompt, std::uint32_t) noexcept {
  if (prompt != nullptr &&
      static_cast<unsigned char>(prompt[0]) == 0xB1U) {
    wiring_events += "save-decline;";
  } else if (prompt != nullptr &&
             static_cast<unsigned char>(prompt[0]) == 0xB6U) {
    wiring_events += "load-decline;";
  } else {
    wiring_events += "unknown-decline;";
  }
  return 0;
}

std::uint32_t __fastcall accept_gate(
    void*, void*, std::uint32_t) noexcept {
  return 1U;
}

void __fastcall ignore_sound(void*, void*) noexcept {}

void __fastcall ignore_init(void*, void*) noexcept {}

std::uint32_t __fastcall ignore_release(void*, void*) noexcept {
  return 0U;
}

std::intptr_t __stdcall unexpected_end(
    void*, std::intptr_t) noexcept {
  wiring_events += "end;";
  return 1;
}

bool verify_default_dispatch(bool save) {
  using namespace caocao::native;
  auto& save_load = text_dialog_save_load_dependencies();
  const auto previous_save_load = save_load;
  save_load.format_dialog = &record_format;
  save_load.confirm_dialog = &record_confirmation;
  save_load.init_handle = &ignore_init;
  save_load.release_file = &ignore_release;

  auto& confirmation = text_dialog_confirmation_dependencies();
  const auto previous_confirmation = confirmation;
  confirmation.gate_vtable_20 = &accept_gate;
  confirmation.play_click_sound = &ignore_sound;
  confirmation.end_dialog = &unexpected_end;

  std::array<std::uint8_t, 0x280> object{};
  *reinterpret_cast<std::int32_t*>(object.data() + 0x26C) =
      save ? 1 : 0;
  wiring_events.clear();
  confirm_text_dialog(object.data(), nullptr, 0U);

  confirmation = previous_confirmation;
  save_load = previous_save_load;
  return wiring_events ==
      (save ? "format;save-decline;" : "format;load-decline;");
}

}  // namespace

int main() {
  using namespace text_dialog_confirmation_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/text_dialog_confirmation.tsv");
  if (vectors.size() != 8U) return 1;

  const auto rejected = run(vectors[0]);
  if (rejected != "gate:object=53000000:value=00000007;") return 10;

  const auto zero_declined = run(vectors[1]);
  if (!contains(zero_declined, "sound:object=53000000;") ||
      !contains(zero_declined, "confirm-zero:") ||
      contains(zero_declined, "confirm-nonzero:") ||
      contains(zero_declined, "end:")) return 11;

  const auto zero_accepted = run(vectors[2]);
  if (!contains(zero_accepted, "confirm-zero:") ||
      count(zero_accepted, "end:") != 1U ||
      !contains(zero_accepted, "end:window=61000009:result=00000009;")) {
    return 12;
  }

  const auto nonzero_declined = run(vectors[3]);
  if (!contains(nonzero_declined, "confirm-nonzero:") ||
      contains(nonzero_declined, "confirm-zero:") ||
      contains(nonzero_declined, "end:")) return 13;

  const auto nonzero_accepted = run(vectors[4]);
  if (!contains(nonzero_accepted, "confirm-nonzero:") ||
      count(nonzero_accepted, "end:") != 1U) return 14;

  const auto wrapped = run(vectors[6]);
  if (!contains(wrapped, "gate:object=53000000:value=ffffffff;") ||
      !contains(wrapped, "end:window=ffffffff:result=ffffffff;")) return 15;

  if (!verify_default_dispatch(false)) return 16;
  if (!verify_default_dispatch(true)) return 17;
  return 0;
}
