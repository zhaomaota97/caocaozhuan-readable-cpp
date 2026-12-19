#include <caocao/native/game_status.hpp>

#include <cstddef>
#include <cstdint>
#include <iostream>

namespace {

std::uint32_t hash_words() noexcept {
  const auto& words = caocao::native::status_word_table_snapshot();
  std::uint32_t hash = 2166136261U;
  for (const auto value : words) {
    hash ^= static_cast<std::uint8_t>(value);
    hash *= 16777619U;
    hash ^= static_cast<std::uint8_t>(value >> 8U);
    hash *= 16777619U;
  }
  return hash;
}

void print_snapshot(const char* name) {
  const auto& words = caocao::native::status_word_table_snapshot();
  std::cout << name << "-count=" << words.size() << '\n';
  std::cout << name << "-hash=" << hash_words() << '\n';
  std::cout << name << "-first=";
  for (std::size_t index = 0; index < 8; ++index) {
    if (index != 0) std::cout << ',';
    std::cout << words[index];
  }
  std::cout << '\n' << name << "-last=";
  for (std::size_t index = words.size() - 8; index < words.size(); ++index) {
    if (index != words.size() - 8) std::cout << ',';
    std::cout << words[index];
  }
  std::cout << '\n';
}

}  // namespace

int main() {
  caocao::native::seed_differential_status_word_table();
  caocao::native::reduce_status_word_table_427f8e();
  print_snapshot("first");
  caocao::native::reduce_status_word_table_427f8e();
  print_snapshot("second");
  return 0;
}
