/* Ghidra pseudocode, not original source. Address: 00461d18 */

void __cdecl FUN_00461d18(int param_1)

{
  undefined4 local_a1c [481];
  undefined4 local_298 [162];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004857be;
  local_10 = ExceptionList;
  if (param_1 == 0) {
    ExceptionList = &local_10;
    FUN_0046a917(local_298);
    local_8 = 0;
    FUN_0046a9cd(local_298,DAT_004b6a60,DAT_004b6a68);
    local_8 = 0xffffffff;
    FUN_004726d0((int)local_298);
  }
  else if (param_1 == 1) {
    ExceptionList = &local_10;
    FUN_004728c0(local_a1c);
    local_8 = 1;
    FUN_0046b799(local_a1c,DAT_004b6a60,DAT_004b6a68);
    local_8 = 0xffffffff;
    FUN_00472750((int)local_a1c);
  }
  ExceptionList = local_10;
  return;
}

