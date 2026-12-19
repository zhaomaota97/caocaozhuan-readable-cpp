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

// Native 0x0046F9BA reads the target HWND from the object's +4 field after
// 0x0046E982 has run. Keeping the operation callbacks explicit makes the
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
      std::uintptr_t window, Rect32& rectangle) noexcept = 0;
  [[nodiscard]] virtual std::int32_t system_metric(
      std::uint32_t index) noexcept = 0;
  [[nodiscard]] virtual std::int32_t multiply_divide(
      std::int32_t number, std::int32_t numerator,
      std::int32_t denominator) noexcept = 0;
  [[nodiscard]] virtual bool set_window_position(
      std::uintptr_t window, std::int32_t x, std::int32_t y,
      std::int32_t width, std::int32_t height,
      std::uint32_t flags) noexcept = 0;
};

// Translation of native Ekd5.exe function 0x0046F9BA. `object` must have the
// native layout: field +4 is the target HWND.
void place_floating_window(FloatingWindowHost& host, void* object) noexcept;

// Mirrors MFC CPane::SetBorders at native 0x0044A842. The destination write
// order is left, right, top, bottom at offsets 0x50C, 0x514, 0x510 and 0x518.
void set_pane_borders_44a842(void* object,
                             const std::int32_t* rectangle) noexcept;

}  // namespace caocao::native
