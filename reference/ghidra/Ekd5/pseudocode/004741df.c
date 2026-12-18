/* Ghidra pseudocode, not original source. Address: 004741df */

char __fastcall FUN_004741df(byte *param_1)

{
  char cVar1;
  uint local_c;
  
  cVar1 = -1;
  local_c = 0;
  while ((local_c < *param_1 && (cVar1 == -1))) {
    cVar1 = FUN_00473e33((uint *)(param_1 + local_c * 0x18 + 8));
    local_c = local_c + 1;
  }
  return cVar1;
}

