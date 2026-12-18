/* Ghidra pseudocode, not original source. Address: 00461e1b */

uint __cdecl FUN_00461e1b(int param_1,undefined1 param_2,uint param_3)

{
  bool bVar1;
  byte bVar2;
  uint uVar3;
  undefined3 extraout_var;
  int iVar4;
  undefined4 extraout_ECX;
  uint local_8;
  
  local_8 = 0;
  if (param_1 == 0xff) {
    local_8 = 0;
  }
  else {
    uVar3 = FUN_0040681a(param_1);
    if (param_3 == (uVar3 & 0xff)) {
      bVar1 = FUN_0040c74c((uint)(&DAT_004a1140 + param_1 * 0x19));
      if (CONCAT31(extraout_var,bVar1) == 0) {
        bVar2 = FUN_0041dd70((int)(&DAT_004a1140 + param_1 * 0x19));
        local_8 = (uint)bVar2;
      }
      else {
        bVar2 = FUN_0040c674(&DAT_004a1140 + param_1 * 0x19,
                             CONCAT31((int3)((uint)extraout_ECX >> 8),param_2));
        local_8 = (uint)bVar2;
      }
    }
    iVar4 = FUN_0040c76e((uint)(&DAT_004a1140 + param_1 * 0x19));
    if ((iVar4 != 0) && (uVar3 = FUN_0040678e(param_1), param_3 == (uVar3 & 0xff))) {
      bVar2 = FUN_0041ddb0((int)(&DAT_004a1140 + param_1 * 0x19));
      local_8 = local_8 + bVar2;
    }
  }
  return local_8;
}

