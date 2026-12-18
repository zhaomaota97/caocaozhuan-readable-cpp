/* Ghidra pseudocode, not original source. Address: 00463c83 */

void __fastcall FUN_00463c83(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  puStack_c = &LAB_00485838;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *param_1 = &PTR_FUN_00486f20;
  local_8 = 1;
  if (param_1[6] != 0) {
    FUN_00481020((undefined *)param_1[6]);
  }
  local_8 = local_8 & 0xffffff00;
  FUN_0040e1f0(param_1 + 0x10);
  local_8 = 0xffffffff;
  FUN_0046279f(param_1);
  ExceptionList = local_10;
  return;
}

