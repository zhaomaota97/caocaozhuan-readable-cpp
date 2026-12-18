#include <caocao/native/trivial_calls.hpp>

#include <caocao/native/game_globals.hpp>

namespace caocao::native {

void empty_thiscall_40e240(const void* object, std::uint32_t argument) noexcept {
  (void)object;
  (void)argument;
}

void empty_thiscall_41799a(const void* object) noexcept { (void)object; }
void empty_thiscall_42b510(const void* object) noexcept { (void)object; }
void empty_thiscall_451a44(const void* object) noexcept { (void)object; }
void empty_thiscall_46d42f(const void* object) noexcept { (void)object; }
void empty_thiscall_47c29f(const void* object) noexcept { (void)object; }
void empty_thiscall_47c5a9(const void* object) noexcept { (void)object; }
void empty_cdecl_47f96b() noexcept {}
void empty_cdecl_40b913() noexcept {}
// The following native cleanup entries load a fixed object into ECX and call
// an empty thiscall. There are no arguments, return values or state changes.
void empty_cdecl_4195a0() noexcept {}
void empty_cdecl_426806() noexcept {}
void empty_cdecl_42b0a0() noexcept {}
void empty_cdecl_42b07f() noexcept {}
void empty_cdecl_42b2c8() noexcept {}
void empty_cdecl_42b2e9() noexcept {}
void empty_cdecl_4327e0() noexcept { empty_cdecl_4327ea(); }
void empty_cdecl_42b4d0() noexcept {}
void empty_cdecl_42c45a() noexcept {}
void empty_cdecl_4327ea() noexcept {}
void empty_cdecl_4431a0() noexcept { empty_cdecl_4431aa(); }
void empty_cdecl_435aa8() noexcept {}
void empty_cdecl_4431aa() noexcept {}
void empty_cdecl_453ffe() noexcept {}
void empty_cdecl_45418a() noexcept {}
void empty_cdecl_4544ce() noexcept {}
void empty_cdecl_449ac0() noexcept {}
void empty_cdecl_44fa10() noexcept {}
void empty_cdecl_43334a() noexcept {}
void empty_cdecl_449ad9() noexcept {}
void empty_cdecl_43515a() noexcept {}
void empty_cdecl_435173() noexcept {}
void empty_cdecl_455fd0() noexcept { empty_cdecl_455fda(); }
void empty_cdecl_455fda() noexcept {}
void empty_cdecl_45f880() noexcept {}
void empty_cdecl_45f8bf() noexcept {}
void empty_cdecl_47c50e() noexcept {}
void empty_cdecl_47c638() noexcept {}
void clear_global_492e20_40b118() noexcept { clear_global_492e20(); }
void clear_global_492e08_40b592() noexcept { clear_global_492e08(); }
void clear_global_4ae4bc_42b47f() noexcept { clear_global_4ae4bc(); }
void discard_word_4b0772_42c88d() noexcept {
  discard_global_word_4b0772();
}
void call_cleanup_43334a_433340() noexcept { empty_cdecl_43334a(); }
void call_cleanup_43515a_435150() noexcept { empty_cdecl_43515a(); }
void call_cleanup_435173_435169() noexcept { empty_cdecl_435173(); }
void call_cleanup_449ad9_449acf() noexcept { empty_cdecl_449ad9(); }
void initialize_global_4b69b0_47439e() noexcept {
  initialize_global_pair_4b69b0();
}

std::uint32_t constant_40e3d0(const void* object) noexcept {
  (void)object;
  return 1;
}

std::uint32_t constant_410598(const void* object) noexcept {
  (void)object;
  return 5;
}

std::uint32_t constant_4108e9(const void* object,
                              std::uint32_t argument) noexcept {
  (void)object;
  (void)argument;
  return 1;
}

std::uint32_t constant_4108fb(const void* object) noexcept {
  (void)object;
  return 1;
}

std::uint32_t constant_413ef1() noexcept { return 2; }
std::uint32_t constant_4143a4() noexcept { return 8; }
std::uint32_t constant_41947e() noexcept { return 1; }
std::uint8_t constant_41c3b0() noexcept { return 5; }

std::uint32_t ignored_return_4758a0(const void* object,
                                    std::uint32_t argument0,
                                    std::uint32_t argument1,
                                    std::uint32_t argument2) noexcept {
  (void)object;
  (void)argument0;
  (void)argument1;
  (void)argument2;
  return 0;
}

std::uint32_t constant_4805c9() noexcept { return 1; }
std::uint32_t constant_480612() noexcept { return 0; }
std::uint32_t constant_48061d() noexcept { return 0; }

std::uint32_t ignored_return_47f96c(std::uint32_t argument0,
                                    std::uint32_t argument1) noexcept {
  (void)argument0;
  (void)argument1;
  return 0;
}

}  // namespace caocao::native
