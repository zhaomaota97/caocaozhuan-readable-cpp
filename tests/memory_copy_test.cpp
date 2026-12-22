#include <caocao/native/memory_copy.hpp>

#include <array>
#include <cstdlib>

namespace {

void expect(bool condition) {
  if (!condition) std::exit(1);
}

}  // namespace

int main() {
  using namespace caocao::native;

  std::array<unsigned char, 8> copy_source{1, 2, 3, 4, 5, 6, 7, 8};
  std::array<unsigned char, 8> destination{};
  copy_bytes(copy_source.data(), destination.data(), 8);
  for (std::size_t index = 0; index < destination.size(); ++index) {
    expect(destination[index] == copy_source[index]);
  }

  std::array<unsigned char, 8> overlap{1, 2, 3, 4, 5, 6, 7, 8};
  expect(move_bytes_copy_bytes(overlap.data() + 2, overlap.data(), 5) ==
         overlap.data() + 2);
  const std::array<unsigned char, 8> forward{1, 2, 1, 2, 3, 4, 5, 8};
  for (std::size_t index = 0; index < overlap.size(); ++index) {
    expect(overlap[index] == forward[index]);
  }

  overlap = {1, 2, 3, 4, 5, 6, 7, 8};
  expect(move_bytes_copy_bytes(overlap.data(), overlap.data() + 2, 5) ==
         overlap.data());
  const std::array<unsigned char, 8> backward{3, 4, 5, 6, 7, 6, 7, 8};
  for (std::size_t index = 0; index < overlap.size(); ++index) {
    expect(overlap[index] == backward[index]);
  }

  overlap = {1, 2, 3, 4, 5, 6, 7, 8};
  expect(move_bytes_notice_record_text_dependencies(overlap.data(), overlap.data() + 2, 5) ==
         overlap.data());
  for (std::size_t index = 0; index < overlap.size(); ++index) {
    expect(overlap[index] == backward[index]);
  }
  return 0;
}
