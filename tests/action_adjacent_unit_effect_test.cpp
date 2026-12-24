#include "support/action_adjacent_unit_effect_fixture.hpp"

#include <iostream>
#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::size_t count(const std::string& text, const std::string& part) {
  std::size_t result = 0U;
  for (std::size_t offset = 0U;
       (offset = text.find(part, offset)) != std::string::npos;
       offset += part.size()) {
    ++result;
  }
  return result;
}

}  // namespace

int main() {
  using namespace action_adjacent_unit_effect_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_adjacent_unit_effect.tsv");
  if (vectors.size() != 18U) return 1;

  const auto none = run(vectors[0]);
  if (!contains(none, "result=00000000") ||
      count(none, "neighbor:") != 8U ||
      count(none, "copy-coordinates:") != 8U ||
      contains(none, "occupant:") || contains(none, "open:") ||
      !contains(none, "destroy:resource;")) return 2;

  const auto empty = run(vectors[1]);
  if (count(empty, "occupant:") != 8U ||
      contains(empty, "class:") || contains(empty, "open:")) return 3;

  const auto low = run(vectors[2]);
  if (!contains(low, "class:07:0b;") ||
      contains(low, "group:") || contains(low, "open:")) return 4;

  const auto high = run(vectors[3]);
  if (!contains(high, "class:07:0d;") || contains(high, "open:")) return 5;

  const auto mismatch = run(vectors[4]);
  if (!contains(mismatch, "group:07:01;") ||
      !contains(mismatch, "group:source:00;") ||
      contains(mismatch, "configuration:") || contains(mismatch, "open:")) {
    return 6;
  }

  const auto source_one = run(vectors[5]);
  if (!contains(source_one, "result=00000001") ||
      !contains(source_one, "open:resource:UNIT_SPC.E5;") ||
      !contains(source_one, "close:resource;") ||
      !contains(source_one, "destroy:resource;")) return 7;

  const auto wrong_config = run(vectors[6]);
  if (!contains(wrong_config, "configuration:07:03;") ||
      contains(wrong_config, "open:")) return 8;

  const auto single = run(vectors[7]);
  if (!contains(single, "neighbor:01:0700;") ||
      !contains(single, "container:image-container:6900:00:04;") ||
      !contains(single, "decode:resource:15:image6900;") ||
      !contains(single, "copy-image:image6900:image0000:00000900;") ||
      !contains(single, "copy-image:image7b00:image1000:00000900;") ||
      !contains(single, "copy-image:image7200:image2000:00000900;") ||
      !contains(single, "reverse:30:30:image7b00:image3000;") ||
      !contains(single, "origin:map:00:07;") ||
      count(single, "retain;") != 5U ||
      count(single, "render:") != 5U ||
      count(single, "deadline:timing:00000002;") != 5U ||
      count(single, "wait;") != 5U) return 9;

  if (!contains(single, "render:000000a0:00000090:30:30:07:image0000;") ||
      !contains(single, "render:000000a0:00000090:30:30:07:image3000;") ||
      !contains(single, "render:000000a0:00000090:30:30:07:image0000;")) {
    return 10;
  }

  const auto west = run(vectors[8]);
  if (!contains(west, "origin:map:00:07;") ||
      !contains(west, "render:00000010:000000f0:30:30:07:image0000;")) {
    return 11;
  }

  const auto multiple = run(vectors[9]);
  if (count(multiple, "open:resource:UNIT_SPC.E5;") != 3U ||
      count(multiple, "render:") != 15U ||
      count(multiple, "set:ff:ff;") != 1U) return 12;

  const auto invalid_x = run(vectors[10]);
  if (!contains(invalid_x, "neighbor:00:ffff;") ||
      !contains(invalid_x, "neighbor:01:0100;") ||
      contains(invalid_x, "occupant:ff:") ||
      count(invalid_x, "open:resource:UNIT_SPC.E5;") != 1U) return 13;

  const auto class_first = run(vectors[11]);
  if (!contains(class_first, "occupant:00:03:07;") ||
      !contains(class_first, "class:07:0b;") ||
      contains(class_first, "group:07:") || contains(class_first, "open:")) {
    return 14;
  }

  const auto all = run(vectors[12]);
  if (count(all, "open:resource:UNIT_SPC.E5;") != 8U ||
      count(all, "render:") != 40U ||
      count(all, "destroy:") != 1U) return 15;

  const auto high_index = run(vectors[13]);
  if (!contains(high_index, "class:fe:0c;") ||
      !contains(high_index, ":fe:image0000;")) return 16;

  const auto edge = run(vectors[14]);
  if (!contains(edge, "neighbor:00:01fe;") ||
      !contains(edge, "origin:map:fe:01;") ||
      !contains(edge, "tile-origin:01fe:fffffffffffffffe;")) return 17;

  const auto mixed = run(vectors[16]);
  if (!contains(mixed, "class:07:0b;") ||
      !contains(mixed, "group:05:01;") ||
      !contains(mixed, "configuration:05:03;") ||
      count(mixed, "open:resource:UNIT_SPC.E5;") != 1U) return 18;

  const auto invalid_all = run(vectors[17]);
  if (count(invalid_all, "neighbor:") != 8U ||
      contains(invalid_all, "occupant:") || contains(invalid_all, "open:")) {
    return 19;
  }

  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (!contains(output, "name=" + vector.name + " result=")) {
      std::cerr << "missing vector name " << vector.name << '\n';
      return 20;
    }
  }
  return 0;
}
