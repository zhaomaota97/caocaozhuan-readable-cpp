/* Ghidra pseudocode, not original source. Address: 00426db2 */

undefined * __cdecl FUN_00426db2(undefined2 param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  undefined2 extraout_var;
  undefined *local_c;
  
  if (param_2 < 0xce) {
    local_c = &DAT_0049cf68;
    uVar2 = 0;
    while ((uVar2 < 0x80 && (uVar1 = FUN_00418e50((int)local_c), (uVar1 & 0x8000) != 0))) {
      uVar2 = uVar2 + 1;
      local_c = local_c + 0x40;
    }
    if (uVar2 == 0x80) {
      local_c = FUN_00426aa8(0x80);
    }
    else {
      FUN_0042ac70(local_c,param_1);
      FUN_0042abf0((int)local_c);
      FUN_0042ae10(local_c,0x8000,0x8000);
      uVar2 = FUN_00426efe(param_2);
      if (uVar2 == 0xf) {
        uVar3 = FUN_00426ff1((char)param_2);
        uVar2 = (ushort)uVar3;
        FUN_00426c6a(CONCAT22(extraout_var,param_2),uVar3);
      }
      FUN_00426f52((uint)uVar2);
      iVar4 = FUN_0047fa40(&DAT_004ae4a8,(uint)uVar2 * 0x3c000,0,4);
      FUN_004728a0(local_c,iVar4);
    }
  }
  else {
    local_c = FUN_00426aa8(0x80);
  }
  return local_c;
}

