#include "support/renderer_setup_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace renderer_setup_test_support;
  try {
    auto* const bitmap_info = caocao::native::pre_renderer_state_address(
        0x004b7580U, 0x28U);
    if (bitmap_info == nullptr ||
        caocao::native::pre_renderer_state_address(
            0x004b75b7U, 2U) != nullptr) {
      return 9;
    }
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/renderer_setup.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto early = find("early-exit");
    if (early == vectors.end()) return 10;
    const auto early_row = run(*early);
    if (!has(early_row, "result=00000000") ||
        !has(early_row, "selected=a1a229a1") ||
        !has(early_row, "surfaces=a1a1e1a1,") ||
        !has(early_row, "events=") ||
        early_row.find("create:") != std::string::npos ||
        early_row.find("palette:") != std::string::npos) {
      return 11;
    }

    const auto zero = find("zero-surfaces");
    if (zero == vectors.end()) return 12;
    const auto zero_row = run(*zero);
    if (!has(zero_row, "result=00000000") ||
        !has(zero_row, "selected=00000000") ||
        !has(zero_row, "surfaces=00000000,") ||
        !has(zero_row, "legacy=00000000") ||
        !has(zero_row, "events=obj:b2b2d2b2:") ||
        zero_row.find("create:") != std::string::npos ||
        zero_row.find("setdib:") != std::string::npos ||
        !has(zero_row, "palette:b2b342b2/")) {
      return 13;
    }

    const auto negative = find("negative-count");
    if (negative == vectors.end()) return 14;
    const auto negative_row = run(*negative);
    if (!has(negative_row, "result=00000000") ||
        !has(negative_row, "legacy=00000001") ||
        negative_row.find("create:") != std::string::npos) {
      return 15;
    }

    const auto success = find("three-surfaces-winnt");
    if (success == vectors.end()) return 16;
    const auto success_row = run(*success);
    if (!has(success_row, "result=00000000") ||
        !has(success_row, "selected=00000000") ||
        !has(success_row, "draw=e5e655e5") ||
        !has(success_row, "map=e5e6b5e5") ||
        !has(success_row, "legacy=00000001") ||
        !has(success_row, "surfaces=e5e5f5e5,e5e5f6e5,e5e5f7e5,00000000") ||
        !has(success_row, "pre=28000000200000001000000001000100") ||
        !has(success_row, "font:fffffff0:00000008:00000000:00000000:"
                          "00000000:00000000:00000000:00000000:00000086:"
                          "00000000:00000000:00000000:00000000:cbcecce5/") ||
        !has(success_row, "setdib:e5e5f5e5:00000000:00000100:") ||
        !has(success_row, "version:00000094:00000001/")) {
      return 17;
    }

    const auto first_failure = find("first-surface-failure");
    if (first_failure == vectors.end()) return 18;
    const auto first_failure_row = run(*first_failure);
    if (!has(first_failure_row, "result=ffffffff") ||
        !has(first_failure_row, "selected=f6f77ef6") ||
        !has(first_failure_row, "surfaces=00000000,") ||
        !has(first_failure_row, "events=create:00000000:") ||
        first_failure_row.find("palette:") != std::string::npos ||
        first_failure_row.find("obj:") != std::string::npos) {
      return 19;
    }

    const auto middle_failure = find("middle-surface-failure");
    if (middle_failure == vectors.end()) return 20;
    const auto middle_failure_row = run(*middle_failure);
    if (!has(middle_failure_row, "result=ffffffff") ||
        !has(middle_failure_row,
             "surfaces=17172717,17172817,00000000,00000000") ||
        !has(middle_failure_row, "events=create:00000000:") ||
        !has(middle_failure_row, "/create:00000001:") ||
        !has(middle_failure_row, "/create:00000002:") ||
        middle_failure_row.find("setdib:") != std::string::npos) {
      return 21;
    }

    const auto all = find("all-surfaces");
    if (all == vectors.end()) return 22;
    const auto all_row = run(*all);
    if (!has(all_row, "result=00000000") ||
        !has(all_row, "surfaces=28283828,28283928,28283a28,28283b28,"
                      "28283c28,28283d28,28283e28,28283f28,"
                      "28284028,28284128,28284228,28284328,"
                      "28284428,28284528,28284628,28284728") ||
        !has(all_row, "setdib:28283828:00000000:00000100:") ||
        !has(all_row, "setdib:28284728:00000000:00000100:")) {
      return 23;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
