/* Ghidra pseudocode, not original source. Address: 0042896a */

ushort __cdecl FUN_0042896a(short param_1)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  undefined *local_8;
  
  local_8 = &DAT_0049cf68;
  uVar1 = 0;
  while ((uVar1 < 0x80 &&
         ((uVar2 = FUN_00418e50((int)local_8), (uVar2 & 0x8000) == 0 ||
          (sVar3 = FUN_0042ac90((int)local_8), sVar3 != param_1))))) {
    uVar1 = uVar1 + 1;
    local_8 = local_8 + 0x40;
  }
  if (uVar1 == 0x80) {
    uVar1 = 0xffff;
  }
  return uVar1;
}

