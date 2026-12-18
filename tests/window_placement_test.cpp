
#include <caocao/native/window_placement.hpp>

#include <cstdlib>
#include <iostream>

using caocao::native::Point32;

void check(bool value) {
  if (value) return;
  std::exit(1);
}

Point32 place(int x, int y) {
  return caocao::native::place_floating_window({
      {x, y}, {1920, 1080}, {269, 222}});
}

int main() {
  check(place(960, 100) == Point32{960, 79});
  check(place(961, 100) == Point32{692, 79});
  check(place(100, 3) == Point32{100, 2});
  check(place(100, 0) == Point32{100, 0});
  check(place(100, 1079) == Point32{100, 857});
  check(caocao::native::mul_div(-3, 2, 3) == -2);
  return 0;
}
