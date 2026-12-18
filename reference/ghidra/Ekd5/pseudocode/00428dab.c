/* Ghidra pseudocode, not original source. Address: 00428dab */

void __cdecl FUN_00428dab(ushort *param_1,ushort *param_2,short param_3)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  uint uVar4;
  undefined *local_8;
  
  while( true ) {
    do {
      uVar4 = FUN_0047fb13(100);
      *param_1 = (ushort)uVar4;
      uVar4 = FUN_0047fb13(100);
      *param_2 = (ushort)uVar4;
      uVar4 = FUN_0042830a(param_1,param_2,3,3,4);
    } while ((uVar4 & 0xffff) == 0xffff);
    if (param_3 != 1) break;
    local_8 = &DAT_0049cf68;
    uVar1 = 0;
    while ((uVar1 < 0x80 &&
           (((uVar2 = FUN_00418e50((int)local_8), (uVar2 & 0x8000) == 0 ||
             (uVar2 = *param_1, uVar3 = FUN_0042aa20((int)local_8), uVar2 != uVar3)) ||
            (uVar2 = *param_2, uVar3 = FUN_0042add0((int)local_8), uVar2 != uVar3))))) {
      uVar1 = uVar1 + 1;
      local_8 = local_8 + 0x40;
    }
    if (uVar1 == 0x80) {
      return;
    }
  }
  return;
}

