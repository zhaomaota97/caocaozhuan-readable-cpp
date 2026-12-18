/* Ghidra pseudocode, not original source. Address: 0041eec0 */

uint __cdecl FUN_0041eec0(byte *param_1)

{
  byte *pbVar1;
  uint uVar2;
  uint local_8;
  
  local_8 = 0;
  while( true ) {
    if (0x1ff < local_8) {
      return 0xffff;
    }
    pbVar1 = (byte *)FUN_0041ef20((int)(&DAT_004a1b68 + local_8 * 0x48));
    uVar2 = FUN_0047fcc3(param_1,pbVar1);
    if (uVar2 == 0) break;
    local_8 = local_8 + 1;
  }
  return local_8;
}

