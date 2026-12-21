#include <caocao/native/dialog_format_render.hpp>

#include <caocao/native/dialog_fragment_render.hpp>

#include <array>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kDialogFormatBufferSize = 0x80U;
constexpr std::size_t kDialogFormatClearSize = 0x40U;

void __fastcall render_formatted_text(
    void* receiver, void* unused_edx, const std::uint8_t* text) noexcept {
  render_dialog_fragment_46d43a(receiver, unused_edx, text);
}

constexpr DialogFormatRenderDependencies kDefaultDependencies = {
    &render_formatted_text,
};

DialogFormatRenderDependencies dependencies = kDefaultDependencies;

}  // namespace

DialogFormatRenderDependencies& dialog_format_render_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_format_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl format_dialog_fragment_46dcbb(
    void* receiver, const char* format, ...) noexcept {
  std::array<std::uint8_t, kDialogFormatBufferSize> buffer{};
  std::memset(buffer.data(), 0, kDialogFormatClearSize);

  va_list arguments;
  va_start(arguments, format);
  (void)::wvsprintfA(
      reinterpret_cast<LPSTR>(buffer.data()), format, arguments);
  va_end(arguments);

  auto* const nested_receiver =
      static_cast<std::uint8_t*>(receiver) + 0x0cU;
  dialog_format_render_dependencies().render(
      nested_receiver, nullptr, buffer.data());
}

}  // namespace caocao::native
