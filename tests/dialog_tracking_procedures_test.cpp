#include "support/dialog_tracking_procedures_fixture.hpp"

#include <cstddef>
#include <iostream>
#include <string>

namespace {

using dialog_tracking_procedures_test_support::Vector;
using dialog_tracking_procedures_test_support::hex32;

void append_field(std::string& output, const std::string& field) {
  output.push_back(' ');
  output += field;
}

std::uint32_t expected_dispatch(const Vector& vector, std::string& events) {
  const auto receiver = hex32(vector.receiver);
  const auto wparam = hex32(vector.wparam);
  const auto lparam = hex32(vector.lparam);
  const auto window = hex32(vector.window);
  auto slot = [&](std::size_t offset) {
    events += "vtable-noargs:object=" + receiver + ":offset=" +
        hex32(static_cast<std::uint32_t>(offset)) + ";";
  };
  auto two = [&](std::size_t offset) {
    events += "vtable-two:object=" + receiver + ":offset=" +
        hex32(static_cast<std::uint32_t>(offset)) + ":first=" +
        wparam + ":second=" + lparam + ";";
  };
  auto default_dispatch = [&]() {
    events += "vtable-three:object=" + receiver + ":message=" +
        hex32(vector.message) + ":wparam=" + wparam + ":lparam=" +
        lparam + ";";
    return vector.vtable_result;
  };
  auto reparent = [&]() {
    events += "reparent:parent=" + window + ";";
  };

  if (vector.message <= 0x110U) {
    if (vector.message == 0x110U) {
      slot(0x08U);
      slot(0x0CU);
      return 0U;
    }
    if (vector.message == 2U) {
      slot(0x14U);
      return 0U;
    }
    return default_dispatch();
  }
  if (vector.message <= 0x135U) {
    if (vector.message == 0x135U) {
      two(0x20U);
      return 0U;
    }
    if (vector.message == 0x111U) {
      if ((vector.wparam & 0xFFFFU) == 2U) {
        if (vector.lparam == 0U && vector.receiver_plus8 != 0U) {
          events += "char-bold:object=004b69b0:command=00000001;";
        }
        slot(0x10U);
        return 0U;
      }
      reparent();
      return default_dispatch();
    }
    return default_dispatch();
  }
  if (vector.message <= 0x30FU) {
    if (vector.message == 0x30FU) {
      reparent();
      return default_dispatch();
    }
    if (vector.message == 0x136U) {
      two(0x18U);
      return 0U;
    }
    if (vector.message == 0x138U) {
      two(0x1CU);
      return 0U;
    }
    return default_dispatch();
  }
  if (vector.message == 0x311U) {
    events += "repaint:window=" + window + ":wparam=" + wparam + ";";
    return 0U;
  }
  return default_dispatch();
}

std::string expected_output(const Vector& vector) {
  auto tracker = vector.tracker;
  std::uint32_t holder = 0;
  std::uint32_t result = 0;
  std::string events;
  if (vector.operation == 0x0046D22EU) {
    result = expected_dispatch(vector, events);
  } else {
    if (vector.message == 0x110U) {
      if (tracker == 0U) {
        events += "allocate:size=00000004;";
        tracker = vector.allocation;
        if (tracker != 0U) {
          events += "initialize:allocation=" + hex32(tracker) + ";";
        }
      }
      events += "register:map=" + hex32(tracker) + ":window=" +
          hex32(vector.window) + ":holder=" + hex32(vector.lparam) + ";";
      holder = vector.window;
    }
    if (tracker != 0U) {
      events += "lookup:map=" + hex32(tracker) + ":window=" +
          hex32(vector.window) + ":result=" +
          hex32(vector.lookup_result) + ";";
      if (vector.lookup_result != 0U) {
        result = expected_dispatch(vector, events);
      }
    }
  }

  std::string output = "name=" + vector.name;
  append_field(output, "result=" + hex32(result));
  append_field(output, "tracker=" + hex32(tracker));
  append_field(output, "holder=" + hex32(holder));
  append_field(output, "events=" + events);
  return output;
}

}  // namespace

int main() {
  using namespace dialog_tracking_procedures_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_tracking_procedures.tsv");
  if (vectors.size() != 17U) return 10;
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
