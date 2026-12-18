/* Ghidra pseudocode, not original source. Address: 004796dc */

uint __cdecl FUN_004796dc(int param_1)

{
  int iVar1;
  uint local_8;
  
  local_8 = 0;
  while( true ) {
    if (0x72 < local_8) {
      return 0xffff;
    }
    iVar1 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + local_8 * 0x24));
    if (iVar1 == param_1) break;
    local_8 = local_8 + 1;
  }
  return local_8;
}

