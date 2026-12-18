/* Ghidra pseudocode, not original source. Address: 0043e4d6 */

uint __cdecl FUN_0043e4d6(int param_1)

{
  uint in_EAX;
  int iVar1;
  uint local_8;
  
  local_8 = 0;
  while( true ) {
    if (0x72 < local_8) {
      return CONCAT31((int3)(in_EAX >> 8),0xff);
    }
    iVar1 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + local_8 * 0x24));
    if (iVar1 == param_1) break;
    in_EAX = local_8 + 1;
    local_8 = in_EAX;
  }
  return CONCAT31((int3)((uint)iVar1 >> 8),(undefined1)local_8);
}

