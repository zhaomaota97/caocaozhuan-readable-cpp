#include <caocao/native/notice_record_text.hpp>

#include <caocao/native/memory_copy.hpp>
#include <caocao/native/resource_record_loaders.hpp>
#include <caocao/native/startup_notice_control.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr NoticeRecordTextDependencies kDefaultDependencies = {
    &load_resource_records_fa_40bfa4,
    &move_bytes_4807f0,
};

NoticeRecordTextDependencies dependencies = kDefaultDependencies;

}  // namespace

NoticeRecordTextDependencies& notice_record_text_dependencies() noexcept {
  return dependencies;
}

void reset_notice_record_text_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall set_notice_text_from_record_449e52(
    const std::uint8_t* selector) noexcept {
  const auto record_index = *selector;
  if (record_index >= 0x3AU) return;

  auto& hooks = notice_record_text_dependencies();
  std::array<std::uint8_t, 0xD0> record{};
  hooks.load_record_40bfa4(record.data(), record_index);
  (void)hooks.move_bytes_4807f0(
      notice_text_buffer_4b0758().data(), record.data(), 0x16U);
}

}  // namespace caocao::native
