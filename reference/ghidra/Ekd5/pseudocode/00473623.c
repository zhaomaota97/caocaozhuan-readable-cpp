/* Ghidra pseudocode, not original source. Address: 00473623 */

void __fastcall FUN_00473623(int param_1)

{
  byte *pbVar1;
  uint local_c;
  uint local_8;
  
  FUN_004735fe(param_1);
  local_8 = 0;
  for (local_c = 0; local_c < *(byte *)(param_1 + 0x78); local_c = local_c + 1) {
    local_8 = local_8 + *(int *)(param_1 + 0x60 + local_c * 4);
  }
  FUN_0047cae3(0);
  FUN_0047d1f1(4,0x1f,0);
  FUN_0041e5db();
  pbVar1 = (byte *)FUN_0047fa40(&DAT_004aab68,local_8,0,4);
  FUN_0047e09b(*(byte **)(param_1 + (uint)*(byte *)(param_1 + 0x78) * 4),
               *(HGLOBAL *)(param_1 + 0x18 + (uint)*(byte *)(param_1 + 0x78) * 4),
               *(uint *)(param_1 + 0x30 + (uint)*(byte *)(param_1 + 0x78) * 4),
               *(int *)(param_1 + 0x48 + (uint)*(byte *)(param_1 + 0x78) * 4),pbVar1);
  FUN_0041e5f6();
  return;
}

