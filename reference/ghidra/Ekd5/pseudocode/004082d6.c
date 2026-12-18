/* Ghidra pseudocode, not original source. Address: 004082d6 */

void __thiscall FUN_004082d6(void *this,byte param_1,int param_2)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  undefined2 extraout_var;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  byte bVar6;
  uint extraout_EDX;
  undefined4 extraout_EDX_00;
  uint local_14;
  uint local_8;
  
  if ((param_1 < 2) &&
     (uVar3 = FUN_004065f0(this,CONCAT31((int3)((uint)this >> 8),param_1)), (uVar3 & 0xff) != 0xff))
  {
    iVar4 = FUN_0040c76e((uint)(&DAT_004a1140 + (uVar3 & 0xff) * 0x19));
    bVar1 = (-(iVar4 != 0) & 6U) + 3;
    local_8 = FUN_004095e0(this,(uint)param_1);
    local_8 = local_8 & 0xff;
    uVar5 = FUN_00409680(this,CONCAT31((int3)((uint)extraout_ECX >> 8),param_1));
    uVar3 = extraout_EDX;
    local_14 = (uVar5 & 0xff) + param_2;
    while ((99 < local_14 && (local_8 < bVar1))) {
      bVar6 = (char)local_8 + 1;
      local_8 = (uint)bVar6;
      FUN_00409620(this,(uint)param_1,bVar6);
      bVar6 = param_1;
      uVar2 = FUN_00409500(this);
      FUN_004083ef(extraout_ECX_00,extraout_EDX_00,CONCAT22(extraout_var,uVar2),bVar6);
      uVar3 = local_14 - 100;
      local_14 = uVar3;
    }
    if (local_8 < bVar1) {
      FUN_00409650(this,(uint)param_1,(char)local_14);
    }
    else {
      FUN_00409650(this,CONCAT31((int3)(uVar3 >> 8),param_1),0xff);
    }
  }
  return;
}

