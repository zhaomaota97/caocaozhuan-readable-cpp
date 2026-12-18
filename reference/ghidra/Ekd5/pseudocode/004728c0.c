/* Ghidra pseudocode, not original source. Address: 004728c0 */

undefined4 * __fastcall FUN_004728c0(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485a5b;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0040e210(param_1 + 3);
  local_8 = 0;
  FUN_00472940(param_1 + 0x1a8);
  local_8 = CONCAT31(local_8._1_3_,1);
  FUN_0040e290(param_1 + 0x1de);
  *param_1 = 0;
  *(undefined1 *)(param_1 + 2) = 0;
  ExceptionList = local_10;
  return param_1;
}

