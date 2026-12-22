#include "support/campaign_transition_request_fixture.hpp"

#include <caocao/native/draw_state_wrappers.hpp>

#include <array>
#include <algorithm>
#include <exception>
#include <string>

namespace {

using campaign_transition_request_test_support::Vector;

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

std::string slot(const std::string& output, std::uint16_t index) {
  const auto table = output.find(" table=");
  if (table == std::string::npos) return {};
  const auto payload = output.substr(table + std::string(" table=").size());
  const auto first = 0x13U + static_cast<std::size_t>(index) * 3U;
  return payload.substr(first * 2U, 6U);
}

}  // namespace

int main() {
  using namespace campaign_transition_request_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/campaign_transition_request.tsv");
    const auto find = [&](const char* name) -> const Vector& {
      const auto found = std::find_if(vectors.begin(), vectors.end(),
          [name](const auto& vector) { return vector.name == name; });
      if (found == vectors.end()) throw std::runtime_error("missing vector");
      return *found;
    };

    const auto first = run(find("empty-first"));
    if (!has(first, " result=00 ") || slot(first, 0) != "050055" ||
        !has(first, "events=init;destroy;")) return 10;

    const auto tail = run(find("scan-to-tail"));
    if (!has(tail, " result=c7 ") || slot(tail, 199) != "c701ff" ||
        !has(tail, "events=init;destroy;")) return 11;

    const auto sentinel_first = run(find("sentinel-first"));
    if (!has(sentinel_first, " result=00 ") ||
        slot(sentinel_first, 0) != "ffa5a5" ||
        !has(sentinel_first, "events=init;destroy;")) return 12;

    const auto sentinel_middle = run(find("sentinel-middle"));
    if (!has(sentinel_middle, " result=2a ") ||
        slot(sentinel_middle, 42) != "ffa5a5" ||
        !has(sentinel_middle, "events=init;destroy;")) return 13;

    const auto full = run(find("full-insert"));
    if (!has(full, " result=c8 ") ||
        !has(full, "events=init;title=00000000:0048b288;"
                    "detail=00000007:00000033:00000044;destroy;")) return 14;

    const auto full_sentinel = run(find("full-sentinel"));
    if (!has(full_sentinel, " result=c8 ") ||
        !has(full_sentinel, "events=init;destroy;")) return 15;

    const auto zero = run(find("zero-values"));
    if (!has(zero, " result=00 ") || slot(zero, 0) != "008090") return 16;

    const auto several = run(find("first-of-several"));
    if (!has(several, " result=05 ") || slot(several, 5) != "091020") return 17;

    const auto high = run(find("high-byte-fields"));
    if (!has(high, " result=49 ") || slot(high, 73) != "fe007f") return 18;

    std::array<std::uint8_t, kTableSize> wrapped_table;
    wrapped_table.fill(0xa5U);
    wrapped_table[kRequestOffset] = 0xffU;
    caocao::native::reset_draw_state_wrapper_dependencies();
    caocao::native::campaign_transition_request_dependencies() = dependencies();
    const auto wrapped = caocao::native::insert_triplet_40d910(
        wrapped_table.data(), nullptr, 0xa1b2c356U);
    caocao::native::reset_campaign_transition_request_dependencies();
    if (wrapped != 0U) return 19;
    if (wrapped_table[kRequestOffset] != 0x56U) return 20;
    if (wrapped_table[kRequestOffset + 1] != 0xc3U) return 21;
    if (wrapped_table[kRequestOffset + 2] != 0xb2U) return 22;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
