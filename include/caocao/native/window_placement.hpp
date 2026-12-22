#pragma once

#include <cstdint>

namespace caocao::native {

struct Point32 {
  std::int32_t x{0};
  std::int32_t y{0};

  friend constexpr bool operator==(const Point32&,
                                   const Point32&) noexcept = default;
};

struct Size32 {
  std::int32_t width{0};
  std::int32_t height{0};
};

struct Rect32 {
  std::int32_t left{0};
  std::int32_t top{0};
  std::int32_t right{0};
  std::int32_t bottom{0};

  friend constexpr bool operator==(const Rect32&,
                                   const Rect32&) noexcept = default;
};

// Mirrors Win32 MulDiv, including the -1 failure result for a non-positive
// denominator or an out-of-range result.
[[nodiscard]] std::int32_t mul_div(std::int32_t number,
                                   std::int32_t numerator,
                                   std::int32_t denominator) noexcept;

// Native place_floating_window reads the target HWND from the object's +4 field after
// prepare_floating_window has run. Keeping the operation callbacks explicit makes the
// original ordering and every Win32 side effect observable in differential
// tests, while the desktop host supplies the concrete Win32 implementation.
class FloatingWindowHost {
 public:
  static constexpr std::uint32_t kSystemMetricScreenWidth = 0;
  static constexpr std::uint32_t kSystemMetricScreenHeight = 1;
  static constexpr std::uint32_t kSetWindowPosFlags = 0x0DU;

  virtual ~FloatingWindowHost() = default;

  virtual void update_char_bold() noexcept = 0;
  virtual void prepare_window(void* object) noexcept = 0;
  [[nodiscard]] virtual bool cursor_position(Point32& point) noexcept = 0;
  [[nodiscard]] virtual bool window_rectangle(
      std::uint32_t window, Rect32& rectangle) noexcept = 0;
  [[nodiscard]] virtual std::int32_t system_metric(
      std::uint32_t index) noexcept = 0;
  [[nodiscard]] virtual std::int32_t multiply_divide(
      std::int32_t number, std::int32_t numerator,
      std::int32_t denominator) noexcept = 0;
  [[nodiscard]] virtual bool set_window_position(
      std::uint32_t window, std::int32_t x, std::int32_t y,
      std::int32_t width, std::int32_t height,
      std::uint32_t flags) noexcept = 0;
};

// Translation of native Ekd5.exe function place_floating_window. `object` must have the
// native layout: field +4 is the target HWND.
void place_floating_window(FloatingWindowHost& host, void* object) noexcept;

// Win32 operations used by native prepare_floating_window. The embedded window object starts
// at object+0xC and is updated only when the target has a parent window.
class FloatingWindowPreparationHost {
 public:
  static constexpr std::uint32_t kArrowCursorResource = 0x7F00U;

  virtual ~FloatingWindowPreparationHost() = default;

  [[nodiscard]] virtual std::uint32_t parent_window(
      std::uint32_t window) noexcept = 0;
  virtual void enable_window(std::uint32_t window,
                             std::int32_t enable) noexcept = 0;
  virtual void attach_embedded_window(
      void* embedded_object, std::uint32_t window,
      std::uint32_t parent) noexcept = 0;
  [[nodiscard]] virtual std::uint32_t load_cursor(
      std::uint32_t instance, std::uint32_t resource) noexcept = 0;
  virtual void set_cursor(std::uint32_t cursor) noexcept = 0;
};

// Translation of native Ekd5.exe function prepare_floating_window. `object` must have the
// native layout: field +4 is the HWND and the embedded target starts at +0xC.
void prepare_floating_window(FloatingWindowPreparationHost& host,
                             void* object) noexcept;

// Mirrors MFC CPane::SetBorders at native 0x0044A842. The destination write
// order is left, right, top, bottom at offsets 0x50C, 0x514, 0x510 and 0x518.
void set_pane_borders(void* object,
                             const std::int32_t* rectangle) noexcept;

}  // namespace caocao::native
