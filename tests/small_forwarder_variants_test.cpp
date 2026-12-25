#include "support/small_forwarder_variants_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

using small_forwarder_variants_test_support::hex32;

std::string expected_output(
    const small_forwarder_variants_test_support::Vector& vector) {
  const auto receiver = hex32(vector.receiver);
  const auto first = hex32(vector.argument0);
  const auto second = hex32(vector.argument1);
  const auto third = hex32(vector.argument2);
  std::uint32_t result = vector.callee_result;
  std::string extra;
  std::string event;
  switch (vector.operation) {
    case 0x0040E2F0U:
      event = "end-dialog:window=" + first +
          ":result=000000ff;";
      break;
    case 0x00472E70U:
      event = "end-dialog:window=" + first +
          ":result=00000000;";
      break;
    case 0x00419167U:
      event = "method=00419102:object=" + receiver +
          ":first=" + first + ":second=" + second + ";";
      break;
    case 0x0041921FU:
      event = "method=004191af:object=" + receiver +
          ":first=" + first + ":second=" + second + ";";
      break;
    case 0x0041927DU:
      event = "method=0041923c:object=" + receiver +
          ":first=" + first + ":second=" + second + ";";
      break;
    case 0x0045B910U:
      event = "method=00410077:object=" + receiver +
          ":mode=00000003:arguments=" + first + "/" + second + "/" +
          third + ":bytes=0000000c;";
      break;
    case 0x00418174U:
      result = vector.callee_result == 0U ? 0U : 1U;
      event = "method=004100a1:object=" + receiver + ";";
      break;
    case 0x00418545U:
      result = 0U;
      event = "method=00410077:object=" + receiver +
          ":mode=00000000:arguments=" + first +
          "/00000000/00000000:bytes=00000004;"
          "method=004100a1:object=" + receiver + ";";
      break;
    case 0x00419301U:
      event = "method=004192c5:object=" + receiver +
          ";delete-file:path=delete-" + first + ".tmp;";
      break;
    case 0x004193A5U:
      result = vector.memory_value == 0U || vector.callee_result == 0xFFFFFFFFU
          ? 0U
          : vector.callee_result;
      if (vector.memory_value != 0U) {
        event = "get-file-size:handle=" + hex32(vector.memory_value) + ";";
      }
      break;
    case 0x00419330U: {
      const auto handle = vector.receiver == 1U ? 0xFFFFFFFFU
          : vector.receiver == 2U ? 0U : vector.argument1;
      result = vector.argument2 == 0U ? vector.callee_result : 0U;
      event = "find-size:first:path=SIZE-" + first +
          ".BIN:high=" + third + ":low=" + hex32(vector.callee_result) +
          ":result=" + hex32(handle) + ";";
      if (handle != 0U &&
          (vector.argument2 == 0U || handle == 0xFFFFFFFFU)) {
        event += "find-size:close:handle=" + hex32(handle) + ";";
      }
      break;
    }
    case 0x00419529U:
      result = 0U;
      event = "native-error:format:pattern=%s:message=ERROR-" + first +
          ".MSG:result=00000012;native-error:message:parent=" +
          hex32(vector.memory_value) +
          ":caption=a1b8c8fdb9fad6bea1a4b2dcb2d9b4aba1b9d6b4d0d0b4edcef3"
          ":text=ERROR-" + first +
          ".MSG:flags=00002030;native-error:after;";
      break;
    case 0x0040BED8U:
      event = "call=0040bef7:object=" + hex32(vector.memory_value) +
          ":first=" + first + ":second=" +
          hex32(vector.argument1 & 0xFFU) + ":third=" +
          hex32(vector.argument2 & 0xFFU) + ";";
      break;
    case 0x0045418FU:
      event = "method=004541a9:object=" + receiver +
          ":first=00000000:second=000000ff;";
      break;
    case 0x00442AE4U:
      event = "call=00435900:object=" +
          hex32(vector.receiver + 6U) + ":second=000000ff;";
      break;
    case 0x00472E50U:
      result = 1U;
      extra = " store=004871f0 memory=004871f0";
      event = "method=00472e90;";
      break;
    case 0x004730D0U:
      result = 1U;
      extra = " store=00487400 memory=00487400";
      event = "method=00472f50;";
      break;
    case 0x0045E69AU:
      event = "method=0045bc05:object=004b5e98;"
          "method=0041c2b0:object=004b5ebc;";
      break;
    case 0x0045B6D0U:
      event = "method=0044268c:object=" + receiver +
          ":first=" + hex32((vector.receiver & 0xFFFFFF00U) |
                            (vector.argument0 & 0xFFU)) +
          ":second=" + hex32((vector.receiver & 0xFFFFFF00U) |
                             (vector.argument1 & 0xFFU)) + ";";
      break;
    case 0x00449ECAU:
      event = "call=0047631d:first=" +
          hex32((vector.argument0 & 0xFFU) + 1U) +
          ":second=" + hex32((vector.receiver & 0xFFFFFF00U) |
                             (vector.argument1 & 0xFFU)) + ";";
      break;
    case 0x00442ABBU:
      event = "call=00435900:object=" + hex32(vector.receiver + 6U) +
          ":second=" + hex32((vector.receiver & 0xFFFFFF00U) |
                             (vector.argument0 & 0xFFU)) +
          ";method=0043fcc9:object=" + receiver + ";";
      break;
    case 0x00433310U:
      extra = " state=" + hex32(vector.callee_result);
      event = "method=0043327a:object=" + receiver +
          ";call=0040bc37;call=0040bba8;";
      break;
    case 0x00433512U:
      event = "method=0045965d:object=004b5df0:argument=0048cc24:"
          "mode=00000000;method=0045965d:object=004b5df0:"
          "argument=0048cc50:mode=0000009d;";
      break;
    default:
      return {};
  }
  return "name=" + vector.name + " result=" + hex32(result) + extra +
      " events=" + event;
}

bool verify_default_file_dependencies() {
  using namespace caocao::native;
  std::array<char, MAX_PATH> directory{};
  std::array<char, MAX_PATH> path{};
  if (::GetTempPathA(static_cast<DWORD>(directory.size()), directory.data()) ==
          0U ||
      ::GetTempFileNameA(directory.data(), "cct", 0U, path.data()) == 0U) {
    return false;
  }

  const HANDLE file = ::CreateFileA(
      path.data(), GENERIC_READ | GENERIC_WRITE, 0U, nullptr, CREATE_ALWAYS,
      FILE_ATTRIBUTE_TEMPORARY, nullptr);
  if (file == INVALID_HANDLE_VALUE) {
    ::DeleteFileA(path.data());
    return false;
  }

  reset_small_forwarder_variant_dependencies();
  std::uint32_t handle = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(file));
  constexpr std::array<std::uint8_t, 8> expected = {
      'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
  bool ok =
      write_file_write_file_at(
          &handle, nullptr, expected.data(),
          static_cast<std::uint32_t>(expected.size())) == expected.size();
  seek_file(&handle, nullptr, 0, FILE_BEGIN);

  std::array<std::uint8_t, 8> actual{};
  ok = ok &&
      read_file_default_read_file(
          &handle, nullptr, actual.data(),
          static_cast<std::uint32_t>(actual.size())) == actual.size() &&
      actual == expected && file_size(&handle, nullptr) == expected.size();

  constexpr std::array<std::uint8_t, 2> replacement = {'Z', 'Y'};
  ok = ok &&
      write_file_at(
          &handle, nullptr, 2, replacement.data(),
          static_cast<std::uint32_t>(replacement.size())) ==
          replacement.size();
  seek_file(&handle, nullptr, 0, FILE_BEGIN);
  actual.fill(0U);
  ok = ok &&
      read_file_default_read_file(
          &handle, nullptr, actual.data(),
          static_cast<std::uint32_t>(actual.size())) == actual.size() &&
      actual[2] == 'Z' && actual[3] == 'Y';

  ok = ok && remove_file(&handle, nullptr, path.data()) == 1U && handle == 0U;
  reset_small_forwarder_variant_dependencies();
  if (handle != 0U) {
    ::CloseHandle(reinterpret_cast<HANDLE>(
        static_cast<std::uintptr_t>(handle)));
  }
  ::DeleteFileA(path.data());
  return ok;
}

}  // namespace

int main() {
  using namespace small_forwarder_variants_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/small_forwarder_variants.tsv");
  if (vectors.size() != 69U) return 10;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto& vector = vectors[index];
    const auto expected = expected_output(vector);
    if (expected.empty()) return 11;
    const auto actual = run(vector);
    if (actual != expected) {
      std::cerr << "mismatch at row " << index + 2U << '\n'
                << "expected: " << expected << '\n'
                << "actual:   " << actual << '\n';
      return 12;
    }
  }
  if (!verify_default_file_dependencies()) return 13;
  return 0;
}
