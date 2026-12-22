#include <quantity_dialog_control_setup_fixture.hpp>

#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::size_t position(const std::string& text, const std::string& part) {
  return text.find(part);
}

#if defined(_M_IX86)
__declspec(naked) std::uint32_t record_vtable_10_return() {
  __asm {
    mov dword ptr [ecx + 0x3c], 0x13579bdf
    mov eax, 0x2468ace0
    ret
  }
}
#else
std::uint32_t record_vtable_10_return(void* object) noexcept {
  constexpr std::uint32_t marker = 0x13579bdfU;
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x3cU, &marker,
              sizeof(marker));
  return 0x2468ace0U;
}
#endif

}  // namespace

int main() {
  using namespace quantity_dialog_control_setup_test_support;
  const auto vectors = load_setup_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/quantity_dialog_control_setup.tsv");
  if (vectors.size() != 12U) return 1;

  alignas(4) std::array<std::uint8_t, 0x40> direct_object{};
  alignas(4) std::array<std::uint8_t, 0x14> direct_vtable{};
  const auto method = reinterpret_cast<std::uintptr_t>(
      &record_vtable_10_return);
  std::memcpy(direct_vtable.data() + 0x10U, &method, sizeof(method));
  const auto table = reinterpret_cast<std::uintptr_t>(direct_vtable.data());
  std::memcpy(direct_object.data(), &table, sizeof(table));
  if (caocao::native::dispatch_vtable_10_46dbfc(direct_object.data()) !=
      0x2468ace0U) {
    return 2;
  }
  std::uint32_t direct_state = 0;
  std::memcpy(&direct_state, direct_object.data() + 0x38U,
              sizeof(direct_state));
  if (direct_state != 1U) return 3;

  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto& vector = vectors[index];
    const auto output = run_setup(vector);
    const bool buy = vector.mode == 0U;
    const bool disabled = !buy && (vector.condition & 0xFFU) >= 0x63U;
    const auto expected_result = disabled
        ? vector.dispatch_result
        : (buy ? static_cast<std::uint32_t>(vector.set_text_result)
               : vector.condition & 0xFFU);
    if (output.result != expected_result) return 10 + static_cast<int>(index);

    const auto factor = static_cast<std::uint8_t>(vector.factor);
    const auto selected = factor > 1U ? 1U : static_cast<std::uint32_t>(factor);
    const auto dialog = fixed(vector.dialog);
    const auto item = fixed(vector.item_window);
    if (!contains(output.events,
                  "senditem:window=" + dialog +
                      ":control=0000059e:message=00000465:wparam=00000000:"
                      "lparam=" + fixed(factor) + ";")) {
      return 20 + static_cast<int>(index);
    }
    if (!contains(output.events,
                  "senditem:window=" + dialog +
                      ":control=0000059e:message=00000467:wparam=00000000:"
                      "lparam=" + fixed(selected) + ";")) {
      return 30 + static_cast<int>(index);
    }
    if (!contains(output.events, "getitem:window=" + dialog +
                                     ":control=0000059d;") ||
        !contains(output.events, "focus:window=" + item + ";") ||
        !contains(output.events, "senditem:window=" + dialog +
                                     ":control=0000059d:message=000000b1:"
                                     "wparam=00000002:lparam=00000002;") ||
        !contains(output.events,
                  "update:object=51000000:value=00000001:translated=00000001;")) {
      return 40 + static_cast<int>(index);
    }

    const auto format = buy ? "00486ea0" : "00486e88";
    const auto button = buy ? "00486e80" : "00486e78";
    if (!contains(output.events, "getitem:window=" + dialog +
                                     ":control=0000059c;") ||
        !contains(output.events, "formatwindow:window=" + item +
                                     ":format=" + format + ":first=" +
                                     fixed(selected) + ":second=" +
                                     fixed(factor) + ";") ||
        !contains(output.events, "settext:window=" + dialog +
                                     ":control=00000001:text=" + button + ";")) {
      return 50 + static_cast<int>(index);
    }

    if (buy && contains(output.events, "condition:")) {
      return 60 + static_cast<int>(index);
    }
    if (!buy) {
      if (!contains(output.events,
                    "condition:entry=004b0770:value=" +
                        fixed(static_cast<std::uint8_t>(vector.action)) + ";")) {
        return 70 + static_cast<int>(index);
      }
      if (!disabled) {
        if (contains(output.events, "identity:") ||
            contains(output.events, "dispatch:object=")) {
          return 80 + static_cast<int>(index);
        }
      } else {
        const auto entry = static_cast<std::uint32_t>(
            0x004A1140U + vector.action * 0x19U);
        if (!contains(output.events, "identity:entry=" + fixed(entry) + ";") ||
            !contains(output.events, "formatfragment:object=51000000:format="
                                     "00486e18:value=" +
                                         fixed(vector.identity) + ";") ||
            !contains(output.events, "getitem:window=" + dialog +
                                         ":control=0000059d;") ||
            !contains(output.events, "enable:window=" + item +
                                         ":enabled=00000000;") ||
            !contains(output.events, "getitem:window=" + dialog +
                                         ":control=0000059c;") ||
            !contains(output.events, "dispatch:object=51000000;")) {
          return 90 + static_cast<int>(index);
        }
        const auto identity_position = position(output.events, "identity:entry=");
        const auto fragment_position =
            position(output.events, "formatfragment:object=");
        const auto disable_position = position(output.events, "enable:window=");
        const auto dispatch_position = position(output.events, "dispatch:object=");
        if (!(identity_position < fragment_position &&
              fragment_position < disable_position &&
              disable_position < dispatch_position)) {
          return 100 + static_cast<int>(index);
        }
      }
    }

    const auto expected_quantity = disabled ? 0U : vector.quantity & 0xFFU;
    if (output.buffer[0x40U] != expected_quantity) {
      return 110 + static_cast<int>(index);
    }
    const auto expected_state = disabled ? 1U : 0xA5A5A5A5U;
    std::uint32_t state = 0;
    std::memcpy(&state, output.buffer.data() + 0x38U, sizeof(state));
    if (state != expected_state) return 120 + static_cast<int>(index);
  }
  return 0;
}
