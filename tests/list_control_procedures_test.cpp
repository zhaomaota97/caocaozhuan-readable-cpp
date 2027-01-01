#include "support/list_control_procedures_fixture.hpp"

#include <caocao/native/native_object_lifecycle.hpp>

#include <cstddef>
#include <iostream>
#include <string>

namespace {

using list_control_procedures_test_support::Vector;
using list_control_procedures_test_support::hex32;

std::uint32_t dispatch_address(std::uint32_t operation) {
  switch (operation) {
    case 0x0046CE1CU: return 0x0046AA02U;
    case 0x0046CEA9U: return 0x0046B7CEU;
    case 0x0046CF36U: return 0x0046C065U;
    case 0x0046D00BU: return 0x004680E7U;
    default: return 0;
  }
}

std::string dispatch_event(const Vector& vector, std::uint32_t object) {
  return "dispatch=" + hex32(dispatch_address(vector.operation)) +
      ":object=" + hex32(object) +
      ":window=" + hex32(vector.hwnd) +
      ":message=" + hex32(vector.message) +
      ":wparam=" + hex32(vector.wparam) +
      ":lparam=" + hex32(vector.lparam) + ";";
}

std::string bind_event(
    const Vector& vector, std::uint32_t object, std::uint32_t stored) {
  const auto bind = vector.operation == 0x0046D00BU
      ? "472a30" : "45f650";
  return "bind=" + std::string(bind) + ":object=" + hex32(object) +
      ":value=" + hex32(stored) + ";";
}

std::string expected_output(const Vector& vector) {
  std::uint32_t result = 0;
  std::uint32_t final_global = 0;
  std::string events;
  switch (vector.operation) {
    case 0x0046CC12U: {
      const auto object = 0x004AE4E0U +
          (vector.hwnd & 0xFFU) * 0x3CU;
      const auto index = vector.message & 0xFFU;
      events = "table-byte:object=" + hex32(object) +
          ":index=" + hex32(index) + ";";
      if ((vector.value0 & 0xFFU) == 0xFFU) {
        result = 0;
      } else {
        result = vector.value1 & 0xFFU;
        events += "table-value:object=" + hex32(object) +
            ":index=" + hex32(index) + ";";
      }
      break;
    }
    case 0x0046CD90U: {
      const auto queried = static_cast<std::int32_t>(vector.result0);
      events = "query:object=" + hex32(vector.global) +
          ":first=" + hex32(
              (vector.global & 0xFFFFFF00U) | (vector.message & 0xFFU)) +
          ":second=" + hex32(
              (vector.value0 & 0xFFFFFF00U) | (vector.wparam & 0xFFU)) + ";";
      if (queried == 0xFF) {
        events += "format-literal:output=" + hex32(vector.hwnd) +
            ":format=0048e77c;";
        result = 0x100001EU;
      } else {
        events += "format-number:output=" + hex32(vector.hwnd) +
            ":format=0048e778:value=" + hex32(vector.result0) + ";";
        if (queried == 1) {
          result = 0x100003DU;
        } else if (queried == 2) {
          result = 0x100005BU;
        } else if (queried == 3) {
          result = 0x1000026U;
        } else {
          result = 0x100001EU;
        }
      }
      break;
    }
    default: {
      if (vector.message == 0x110U) {
        events = bind_event(vector, vector.lparam, vector.hwnd);
        final_global = vector.lparam;
        if (vector.lparam != 0U) {
          events += dispatch_event(vector, vector.lparam);
          result = vector.result1;
        }
      } else if (vector.message == 2U) {
        events = dispatch_event(vector, vector.global);
        events += bind_event(vector, vector.global, 0U);
        final_global = 0;
        result = 0;
      } else {
        final_global = vector.global;
        if (vector.global != 0U) {
          events = dispatch_event(vector, vector.global);
          result = vector.result1;
        }
      }
      break;
    }
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " global=" + hex32(final_global) + " events=" + events;
}

}  // namespace

int main() {
  using namespace list_control_procedures_test_support;
  caocao::native::set_native_image_mapped(true);
  const bool mapped_state_matches =
      &caocao::native::list_control_procedure_state() ==
      reinterpret_cast<caocao::native::ListControlProcedureState*>(
          0x004B68D8U);
  caocao::native::set_native_image_mapped(false);
  if (!mapped_state_matches) return 9;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/list_control_procedures.tsv");
  if (vectors.size() != 24U) return 10;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto expected = expected_output(vectors[index]);
    if (expected.empty()) return 11;
    const auto actual = run(vectors[index]);
    if (actual != expected) {
      std::cerr << "mismatch at row " << index + 2U << '\n'
                << "expected: " << expected << '\n'
                << "actual:   " << actual << '\n';
      return 12;
    }
  }
  return 0;
}
