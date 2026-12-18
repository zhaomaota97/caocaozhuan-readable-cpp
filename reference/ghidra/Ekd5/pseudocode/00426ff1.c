/* Ghidra pseudocode, not original source. Address: 00426ff1 */

uint __cdecl FUN_00426ff1(undefined1 param_1)

{
  ushort uVar1;
  uint uVar2;
  uint local_8;
  
  uVar1 = FUN_0042702e();
  local_8 = (uint)uVar1;
  uVar2 = (uint)uVar1;
  if (uVar2 == 0xf) {
    uVar2 = FUN_00427040();
    local_8 = uVar2 & 0xffff;
  }
  (&DAT_0049efb0)[local_8] = param_1;
  return CONCAT22((short)(uVar2 >> 0x10),(undefined2)local_8);
}

