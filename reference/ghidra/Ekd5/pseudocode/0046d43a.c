/* Ghidra pseudocode, not original source. Address: 0046d43a */

void FUN_0046d43a(ushort *param_1)

{
  int iVar1;
  int local_c;
  ushort *local_8;
  
  FUN_0047cae3(0x14);
  FUN_0041e5db();
  FUN_0041e6a3(0x71,0x1b,DAT_00486928 + -0x94,0x40,0,0x12);
  FUN_0040ec84(&DAT_00492f38,0x1f);
  local_8 = param_1;
  for (local_c = 0x1f; ((char)*local_8 != '\0' && (local_c < 0x5b)); local_c = local_c + 0x14) {
    iVar1 = FUN_0042c8b0(0xe,local_c,local_8,0);
    local_8 = (ushort *)((int)local_8 + iVar1);
  }
  FUN_0041e5f6();
  FUN_0047cae3(0);
  return;
}

