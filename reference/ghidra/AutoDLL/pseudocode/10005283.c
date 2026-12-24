/* Ghidra pseudocode, not original source. Address: 10005283 */


undefined4 * __fastcall FUN_10005283(undefined4 *param_1)

{
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[1] = "bad exception";
  *param_1 = std::bad_exception::vftable;
  return param_1;
}

