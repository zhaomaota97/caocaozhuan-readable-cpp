#include "support/memory_bitmap_helpers_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace memory_bitmap_helpers_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/memory_bitmap_helpers.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto create_ok = find("create-dc-success");
    if (create_ok == vectors.end()) return 10;
    const auto create_ok_row = run(*create_ok);
    if (!has(create_ok_row, "result=50000002") ||
        !has(create_ok_row,
             "events=gdc:00000000/cdc:50000001/"
             "ssbm:50000002:00000003/rdc:00000000:50000001/"))
      return 11;

    const auto create_failed = find("create-dc-failure");
    if (create_failed == vectors.end()) return 12;
    const auto create_failed_row = run(*create_failed);
    if (!has(create_failed_row, "result=00000000") ||
        !has(create_failed_row,
             "events=gdc:00000000/cdc:50000001/"
             "rdc:00000000:50000001/"))
      return 13;

    const auto bitmap = find("initialize-bitmap-info");
    if (bitmap == vectors.end()) return 14;
    const auto bitmap_row = run(*bitmap);
    if (!has(bitmap_row, "result=00000001") ||
        !has(bitmap_row,
             "bitmap=28000000010000000100000001000800"
             "000000000000000000000000000000000000000000000000"
             "0000000033333333") ||
        !has(bitmap_row,
             "events=gdc:00000000/caps:50000001:0000000c/"
             "rdc:00000000:50000001/"))
      return 15;

    const auto allocate_ok = find("allocate-holder-success");
    if (allocate_ok == vectors.end()) return 16;
    const auto allocate_ok_row = run(*allocate_ok);
    if (!has(allocate_ok_row, "result=00000001") ||
        !has(allocate_ok_row,
             "events=ga:00000000:00000000/gl:80000004/") ||
        !has(allocate_ok_row, "holder=4444444400000000040000800300007001"
                              "444444333333334444444444444444"))
      return 17;

    const auto mode_zero = find("allocate-mode-zero");
    if (mode_zero == vectors.end()) return 18;
    const auto mode_zero_row = run(*mode_zero);
    if (!has(mode_zero_row, "result=00000000") ||
        !has(mode_zero_row, "holder=5555555599999999111111112222222200"
                             "555555333333335555555555555555") ||
        !has(mode_zero_row, "events="))
      return 19;

    const auto busy = find("allocate-state-nonzero");
    if (busy == vectors.end()) return 20;
    const auto busy_row = run(*busy);
    if (!has(busy_row, "result=00000000") ||
        !has(busy_row, "holder=6666666699999999111111112222222202"
                       "666666333333336666666666666666") ||
        !has(busy_row, "events="))
      return 21;

    const auto alloc_failed = find("allocate-failure");
    if (alloc_failed == vectors.end()) return 22;
    const auto alloc_failed_row = run(*alloc_failed);
    if (!has(alloc_failed_row, "result=00000000") ||
        !has(alloc_failed_row, "holder=7777777799999999000000002222222200"
                               "777777333333337777777777777777") ||
        !has(alloc_failed_row, "events=ga:00000000:99999999/"))
      return 23;

    const auto lock_null = find("allocate-lock-null");
    if (lock_null == vectors.end()) return 24;
    const auto lock_null_row = run(*lock_null);
    if (!has(lock_null_row, "result=00000001") ||
        !has(lock_null_row, "holder=8888888899999999040000800000000001"
                            "888888333333338888888888888888") ||
        !has(lock_null_row,
             "events=ga:00000000:99999999/gl:80000004/"))
      return 25;

    const auto release_global = find("release-global-memory");
    if (release_global == vectors.end()) return 26;
    const auto release_global_row = run(*release_global);
    if (!has(release_global_row, "result=00000000") ||
        !has(release_global_row, "holder=99999999341200006745238167452371"
                                 "0099999901efcdab9999999999999999") ||
        !has(release_global_row,
             "events=gu:81234567/gf:81234567/"))
      return 27;

    const auto noop_two = find("release-noop-state-two");
    if (noop_two == vectors.end()) return 28;
    const auto noop_two_row = run(*noop_two);
    if (!has(noop_two_row, "holder=aaaaaaaa341200006745238167452371"
                           "00aaaaaa01efcdabaaaaaaaaaaaaaaaa") ||
        !has(noop_two_row, "events="))
      return 29;

    const auto empty = find("release-empty");
    if (empty == vectors.end()) return 30;
    const auto empty_row = run(*empty);
    if (!has(empty_row, "holder=bbbbbbbb341200006745238167452371"
                        "00bbbbbb01efcdabbbbbbbbbbbbbbbbb") ||
        !has(empty_row, "events="))
      return 31;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
