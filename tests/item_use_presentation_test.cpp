#include "support/item_use_presentation_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace item_use_presentation_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/item_use_presentation.tsv");
  if (vectors.size() != 7U) return 10;

  (void)run(vectors[0]);
  const auto& physical = last_events();
  if (!contains(physical, "open:ITEM.E5") ||
      !contains(physical, "text:PHYSICAL:00000000") ||
      !contains(physical, "text:CLASS NAME:00000000") ||
      !contains(physical, "text:ITEM NAME:00000000") ||
      !contains(physical, "deadline:0000000a")) return 11;

  (void)run(vectors[1]);
  const auto& magic = last_events();
  if (!contains(magic, "action:0000007b:0000000c") ||
      !contains(magic, "sound:004b69b0:0000000d:00000001") ||
      !contains(magic, "title:00000002:0048b174") ||
      !contains(magic, "text:MAGIC:00000000")) return 12;

  (void)run(vectors[2]);
  const auto& map = last_events();
  if (!contains(map, "text:MAP:00000000") ||
      contains(map, "action:0000007c")) return 13;

  (void)run(vectors[3]);
  if (!contains(last_events(), "scaled:ffffffff")) return 14;

  (void)run(vectors[4]);
  const auto& map_active = last_events();
  if (!contains(map_active, "text:MAP:00000000") ||
      !contains(map_active, "action:0000007e:00000002:00000000:00000001") ||
      !contains(map_active, "deadline:00000002") ||
      !contains(map_active, "sound:004b69b0:0000000d:00000001") ||
      !contains(map_active, "title:00000002:0048b184")) return 15;
  (void)run(vectors[5]);
  if (!last_events().empty()) return 16;
  (void)run(vectors[6]);
  if (!last_events().empty()) return 17;
  return 0;
}
