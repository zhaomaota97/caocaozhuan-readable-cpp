#include "support/koeicda_multithreading_fixture.hpp"

#include <caocao/native/koeicda_crt.hpp>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace koeicda_multithreading_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 7U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 3;
  }

  const auto lock_failure = run(vectors[0]);
  if (lock_failure.find("locks=00000000;terminate=11111111;") ==
          std::string::npos ||
      lock_failure.find("result=00000000;index=ffffffff;") ==
          std::string::npos) {
    return 4;
  }

  const auto module_missing = run(vectors[1]);
  if (module_missing.find("module=kernel32.dll:absent;fls-alloc:") ==
          std::string::npos ||
      module_missing.find("result=00000001;index=00000003;") ==
          std::string::npos) {
    return 5;
  }

  const auto native_success = run(vectors[2]);
  const auto& crt = caocao::native::koeicda_crt_dependencies();
  if (crt.tls_get != &fls_get_value ||
      crt.tls_set != &fls_set_value ||
      crt.tls_free != &fls_free) {
    return 13;
  }
  if (native_success.find(
          "resolve=FlsAlloc:fls-alloc;resolve=FlsGetValue:fls-get;"
          "resolve=FlsSetValue:fls-set;resolve=FlsFree:fls-free;") ==
          std::string::npos ||
      native_success.find("fls-set:00000005:record;thread-id;") ==
          std::string::npos) {
    return 6;
  }

  const auto fallback = run(vectors[3]);
  if (fallback.find("resolve=FlsGetValue:null;") == std::string::npos ||
      fallback.find("fls-alloc-fallback;") == std::string::npos ||
      fallback.find("fls-set-fallback:00000006:record;") ==
          std::string::npos ||
      fallback.find("slots=fls-alloc-fallback:fls-get-fallback:"
                    "fls-set-fallback:fls-free-fallback;") ==
          std::string::npos) {
    return 7;
  }

  if (run(vectors[4]).find(
          "fls-alloc:release-thread-record;terminate=ffffffff;"
          "result=00000000;index=ffffffff;") == std::string::npos) {
    return 8;
  }
  if (run(vectors[5]).find(
          "calloc=00000001:0000008c;terminate=00000007;"
          "result=00000000;index=ffffffff;") == std::string::npos) {
    return 9;
  }
  if (run(vectors[6]).find(
          "fls-set:00000008:record;terminate=00000008;"
          "result=00000000;index=ffffffff;") == std::string::npos) {
    return 10;
  }

  run(vectors[2]);
  const auto& record = context().record;
  if (record[0x00] != 0x78 || record[0x01] != 0x56 ||
      record[0x02] != 0x34 || record[0x03] != 0x12 ||
      record[0x04] != 0xFF || record[0x05] != 0xFF ||
      record[0x06] != 0xFF || record[0x07] != 0xFF ||
      record[0x14] != 0x01 || record[0x15] != 0x00 ||
      record[0x16] != 0x00 || record[0x17] != 0x00 ||
      record[0x54] != 0x70 || record[0x55] != 0x80 ||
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
  return 0;
}
