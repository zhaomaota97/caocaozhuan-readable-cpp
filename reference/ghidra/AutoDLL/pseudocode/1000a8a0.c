/* Ghidra pseudocode, not original source. Address: 1000a8a0 */


uint __cdecl FUN_1000a8a0(uint param_1)

{
  uint *puVar1;
  uint uVar2;
  
  if (param_1 != 0) {
    if (param_1 < 0xe) {
      return *(uint *)(L"en-US" + param_1 * 4 + 4);
    }
    if ((param_1 < 0x719) && (puVar1 = FUN_1000a821(param_1,0x100178a8,0x2d), puVar1 != (uint *)0x0)
       ) {
      return puVar1[1];
    }
  }
  if (param_1 - 0x13 < 0x12) {
    uVar2 = 0xd;
  }
  else {
    uVar2 = (-(uint)(0xe < param_1 - 0xbc) & 0xe) + 8;
  }
  return uVar2;
}

