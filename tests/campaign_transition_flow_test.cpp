#include "support/campaign_transition_flow_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

std::size_t count(const std::string& text, const char* fragment) {
  std::size_t total = 0U;
  std::size_t offset = 0U;
  while ((offset = text.find(fragment, offset)) != std::string::npos) {
    ++total;
    offset += std::char_traits<char>::length(fragment);
  }
  return total;
}

}  // namespace

int main() {
  using namespace campaign_transition_flow_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/campaign_transition_flow.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(), [name](const auto& v) {
        return v.name == name;
      });
    };

    const auto skipped = run(*find("prepare-false"));
    if (!has(skipped, "init;prepare;") || has(skipped, "first;") ||
        has(skipped, "finish;") || has(skipped, "conditional-") ||
        count(skipped, "restore=004b5df0:0048c970:0000009d;") != 1U) {
      return 10;
    }

    const auto first = run(*find("first-only"));
    if (!has(first, "init;prepare;first;query1=00000000;finish;") ||
        has(first, "second;") || has(first, "third;") ||
        has(first, "fourth;")) {
      return 11;
    }

    const auto second = run(*find("second-only"));
    if (!has(second, "first;query1=00000001;second;query2=00000000;finish;") ||
        has(second, "third;") || has(second, "fourth;")) {
      return 12;
    }

    const auto all = run(*find("all-pages"));
    if (!has(all,
             "first;query1=00000001;second;query2=00000001;third;query3=00000001;fourth;finish;") ||
        count(all, "query") != 3U || has(all, "conditional-")) {
      return 13;
    }

    const auto followups = run(*find("all-pages-followups"));
    if (count(followups, "query") != 3U ||
        !has(followups, "query1=00000100;") ||
        !has(followups, "query2=00000100;") ||
        !has(followups, "query3=00000100;") ||
        !has(followups, "finish;conditional-a;conditional-b;restore=")) {
      return 14;
    }

    const auto flags = run(*find("first-followups"));
    if (!has(flags, "first;query1=00000000;finish;conditional-a;conditional-b;") ||
        has(flags, "second;") || has(flags, "third;") ||
        has(flags, "fourth;")) {
      return 15;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
