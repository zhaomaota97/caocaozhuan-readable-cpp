/* Ghidra pseudocode, not original source. Address: 00426efe */

ushort __cdecl FUN_00426efe(ushort param_1)

{
  ushort uVar1;
  
  uVar1 = 0;
  while ((uVar1 < 0xf && ((byte)(&DAT_0049efb0)[uVar1] != param_1))) {
    uVar1 = uVar1 + 1;
  }
  return uVar1;
}

