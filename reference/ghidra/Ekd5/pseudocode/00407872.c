/* Ghidra pseudocode, not original source. Address: 00407872 */

undefined4 __fastcall FUN_00407872(int param_1)

{
  byte bVar1;
  int iVar2;
  uint local_10;
  char local_8;
  
  local_10 = FUN_004077d0(param_1);
  local_10 = local_10 & 0xff;
  bVar1 = 0;
  while ((bVar1 < 0x1b && (local_10 != (byte)(&DAT_00486408)[bVar1]))) {
    bVar1 = bVar1 + 1;
  }
  iVar2 = (0x1b - (uint)bVar1) * 3;
  local_8 = (char)iVar2;
  if (*(byte *)(param_1 + 0x2b) < 0x27) {
    local_8 = local_8 + *(byte *)(param_1 + 0x2b) % 3;
    iVar2 = 0;
  }
  return CONCAT31((int3)((uint)iVar2 >> 8),local_8);
}

