/* Ghidra pseudocode, not original source. Address: 0043f67f */

uint __fastcall FUN_0043f67f(int *param_1)

{
  uint uVar1;
  byte bVar2;
  uint local_10;
  
  bVar2 = *(byte *)(param_1 + 7);
  uVar1 = FUN_004071ea(&DAT_004a1b68 + *param_1 * 0x48,param_1);
  local_10 = FUN_0043f54c(uVar1,bVar2);
  if (399 < local_10) {
    local_10 = 400;
  }
  return local_10;
}

