/* Ghidra pseudocode, not original source. Address: 00402805 */

bool __fastcall FUN_00402805(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_00419184((void *)(param_1 + 8),0,(LPVOID)(param_1 + 0x1c),0x14);
  if (iVar1 == 0x14) {
    *(uint *)(param_1 + 0x20) = *(uint *)(param_1 + 0x20) / 0x32;
  }
  return iVar1 == 0x14;
}

