#include "support/autodll_thread_initialization_fixture.hpp"

#include <windows.h>

#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_thread_initialization_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 7U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 3;
  }

  const auto lock_failure = run(vectors[0]);
  if (lock_failure.find("locks=00000000;result=00000000;") ==
          std::string::npos ||
      lock_failure.find("index=ffffffff;") == std::string::npos) {
    return 4;
  }

  const auto success = run(vectors[1]);
  if (success.find(
          "resolve=FlsAlloc:fls-alloc;resolve=FlsGetValue:fls-get;"
          "resolve=FlsSetValue:fls-set;resolve=FlsFree:fls-free;") ==
          std::string::npos ||
      success.find("fls-alloc:record-release;calloc=00000001:0000008c;"
                   "fls-set:00000005:record;thread-id;result=00000001;") ==
          std::string::npos) {
    return 5;
  }

  const auto fallback = run(vectors[2]);
  if (fallback.find("resolve=FlsGetValue:null;") == std::string::npos ||
      fallback.find("fls-free;tls-alloc;calloc=00000001:0000008c;"
                    "tls-set:00000006:record;") == std::string::npos ||
      fallback.find("slots=tls-alloc:tls-get:tls-set:tls-free;") ==
          std::string::npos) {
    return 6;
  }

  const auto module_missing = run(vectors[3]);
  if (module_missing.find("module=kernel32.dll:absent;fls-alloc:") ==
          std::string::npos ||
      module_missing.find("resolve=") != std::string::npos ||
      module_missing.find("result=00000001;index=00000007;") ==
          std::string::npos) {
    return 7;
  }

  if (run(vectors[4]).find(
          "fls-alloc:record-release;result=00000000;"
          "index=ffffffff;") == std::string::npos) {
    return 8;
  }
  if (run(vectors[5]).find(
          "calloc=00000001:0000008c;fls-free:00000009;"
          "result=00000000;") ==
      std::string::npos) {
    return 9;
  }
  if (run(vectors[6]).find(
          "fls-set:0000000a:record;fls-free:0000000a;"
          "result=00000000;") ==
      std::string::npos) {
    return 10;
  }

  run(vectors[1]);
  const auto& record = detail::record_storage;
  if (record[0x00] != 0x78 || record[0x01] != 0x56 ||
      record[0x02] != 0x34 || record[0x03] != 0x12 ||
      record[0x04] != 0xFF || record[0x07] != 0xFF ||
      record[0x14] != 0x01 || record[0x17] != 0x00 ||
      record[0x54] != 0xA0 || record[0x55] != 0x90 ||
      record[0x56] != 0x00 || record[0x57] != 0x10) {
    return 11;
  }
  for (std::size_t index = 0; index < record.size(); ++index) {
    if ((index >= 0x00 && index < 0x08) ||
        (index >= 0x14 && index < 0x18) ||
        (index >= 0x54 && index < 0x58)) {
      continue;
    }
    if (record[index] != 0) return 12;
  }
  caocao::native::reset_autodll_thread_initialization_dependencies();
  if (caocao::native::autodll_thread_initialization_dependencies()
          .record_release_callback == nullptr) {
    return 13;
  }
  const auto fallback_index =
      caocao::native::allocate_autodll_thread_local_storage(
          caocao::native::autodll_thread_initialization_dependencies()
              .record_release_callback);
  if (fallback_index == 0xFFFFFFFFU) return 14;
  if (::TlsFree(fallback_index) == 0) return 15;
  caocao::native::reset_autodll_thread_initialization_dependencies();
  return 0;
}
