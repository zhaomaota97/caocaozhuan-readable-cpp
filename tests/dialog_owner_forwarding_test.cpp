#include "support/dialog_owner_forwarding_fixture.hpp"

#include <iostream>
#include <string>

namespace {

using dialog_owner_forwarding_test_support::hex32;

std::string expected_output(
    const dialog_owner_forwarding_test_support::Vector& vector) {
  std::string events;
  std::uint32_t result = vector.vtable_result;
  const auto send_child = [&](std::uint32_t message, std::uint32_t wparam,
                              std::uint32_t lparam) {
    events += "send:window=" + hex32(vector.child) + ":message=" +
        hex32(message) + ":wparam=" + hex32(wparam) + ":lparam=" +
        hex32(lparam) + ";";
  };
  const auto dispatch = [&] {
    events += "dispatch:object=" + hex32(vector.receiver) +
        ":method=00000004:message=" + hex32(vector.message) + ":wparam=" +
        hex32(vector.wparam) + ":lparam=" + hex32(vector.lparam) + ";";
  };

  if (vector.message < 0xa6U) {
    if (vector.message != 0xa5U) {
      if (vector.message == 0x20U) {
        const auto notification = vector.lparam >> 16U;
        if (notification == 0x204U) {
          send_child(0x20U, vector.wparam, vector.lparam);
          result = 0;
        } else if (notification == 0x205U) {
          send_child(0x111U, 2U, 0U);
          result = vector.child_result;
        } else {
          dispatch();
        }
      } else if (vector.message == 0x21U) {
        auto owner = vector.child;
        events += "find-owner:window=" + hex32(owner) + ";";
        if (vector.chain_count >= 1U) {
          events += "owner:index=00000001;";
          owner = vector.owner1;
          events += "find-owner:window=" + hex32(owner) + ";";
          if (vector.chain_count >= 2U) {
            events += "owner:index=00000002;";
            owner = vector.owner2;
            events += "find-owner:window=" + hex32(owner) + ";";
          }
        }
        events += "active:window=" + hex32(vector.active) + ";";
        if (owner != vector.active) {
          events += "set-active:window=" + hex32(owner) + ";";
        }
        result = 4;
      } else {
        dispatch();
      }
    } else {
      send_child(vector.message, vector.wparam, vector.lparam);
      dispatch();
    }
  } else if (vector.message == 0x111U) {
    if ((vector.wparam & 0xffffU) == 2U) {
      send_child(0x111U, 2U, 0U);
      result = vector.child_result;
    } else {
      dispatch();
    }
  } else if (vector.message == 0x205U) {
    send_child(vector.message, vector.wparam, vector.lparam);
    dispatch();
  } else {
    dispatch();
  }

  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

}  // namespace

int main() {
  using namespace dialog_owner_forwarding_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_owner_forwarding.tsv");
  if (vectors.size() != 11U) return 10;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto expected = expected_output(vectors[index]);
    const auto actual = run(vectors[index]);
    if (actual == expected) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n';
    std::cerr << "expected: " << expected << '\n';
    std::cerr << "actual:   " << actual << '\n';
    return 12;
  }
  return 0;
}
