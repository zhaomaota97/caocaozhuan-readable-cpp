/* Ghidra pseudocode, not original source. Address: 00407c0e */

undefined4 __fastcall FUN_00407c0e(void *param_1,undefined4 param_2,uint param_3)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined3 extraout_var;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  char local_10;
  
  local_10 = '\0';
  for (bVar1 = 0; bVar1 < 2; bVar1 = bVar1 + 1) {
    uVar4 = FUN_004065f0(param_1,CONCAT31((int3)((uint)param_2 >> 8),bVar1));
    param_2 = extraout_EDX;
    if ((uVar4 & 0xff) != 0xff) {
      uVar5 = FUN_0040681a(uVar4 & 0xff);
      if ((uVar5 & 0xff) == (param_3 & 0xff)) {
        uVar5 = FUN_004095e0(param_1,(uint)bVar1);
        bVar2 = FUN_0040c674(&DAT_004a1140 + (uVar4 & 0xff) * 0x19,uVar5);
        local_10 = local_10 + bVar2;
      }
      iVar6 = FUN_0040c76e((uint)(&DAT_004a1140 + (uVar4 & 0xff) * 0x19));
      param_2 = extraout_EDX_00;
      if (iVar6 != 0) {
        uVar5 = FUN_0040678e(uVar4 & 0xff);
        param_2 = extraout_EDX_01;
        if ((uVar5 & 0xff) == (param_3 & 0xff)) {
          cVar3 = FUN_0041ddb0((int)(&DAT_004a1140 + (uVar4 & 0xff) * 0x19));
          local_10 = local_10 + cVar3;
          param_2 = CONCAT31((int3)((uint)extraout_EDX_02 >> 8),local_10);
        }
      }
    }
  }
  uVar4 = FUN_004065f0(param_1,2);
  uVar5 = uVar4 & 0xff;
  if (uVar5 != 0xff) {
    uVar5 = FUN_0040681a(uVar4 & 0xff);
    uVar5 = uVar5 & 0xff;
    if (uVar5 == (param_3 & 0xff)) {
      cVar3 = FUN_0041dd70((int)(&DAT_004a1140 + (uVar4 & 0xff) * 0x19));
      uVar5 = CONCAT31(extraout_var,cVar3);
      local_10 = local_10 + cVar3;
    }
  }
  return CONCAT31((int3)(uVar5 >> 8),local_10);
}

