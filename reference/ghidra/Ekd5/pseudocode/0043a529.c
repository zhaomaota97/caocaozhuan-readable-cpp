/* Ghidra pseudocode, not original source. Address: 0043a529 */

void __thiscall FUN_0043a529(void *this,byte *param_1)

{
  byte bVar1;
  bool bVar2;
  char cVar3;
  int iVar4;
  byte *pbVar5;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int local_20;
  uint local_10;
  uint local_8;
  
  iVar4 = FUN_0047fa40(&DAT_004aab68,0,0,4);
  pbVar5 = (byte *)(iVar4 + 0x640 + (uint)*param_1 + (uint)param_1[1] * (uint)DAT_004b422c);
  local_10 = 0;
  local_8 = 0;
  bVar1 = FUN_00435884(param_1);
  if ((bVar1 == 0xff) || (iVar4 = FUN_0043b420((char *)param_1,(char *)((int)this + 6)), iVar4 != 0)
     ) {
    bVar2 = FUN_00425af0(this,0x80);
    if (CONCAT31(extraout_var,bVar2) == 0) {
      cVar3 = FUN_00425ad0((int)this);
      if (cVar3 != '\x04') {
        iVar4 = FUN_0047fa40(&DAT_004aab68,0,0,4);
        if ((*(char *)(iVar4 + (uint)*param_1 + (uint)param_1[1] * (uint)DAT_004b422c) != -1) ||
           (iVar4 = FUN_0043b420((char *)param_1,(char *)((int)this + 6)), iVar4 != 0)) {
          local_10 = FUN_00438965(this,param_1,param_1);
          local_10 = local_10 & 0xff;
        }
        bVar1 = FUN_004066e0(this,4);
        if (CONCAT31(extraout_var_00,bVar1) == 0) {
          local_8 = FUN_004391dc(this,param_1);
          local_8 = local_8 & 0xff;
        }
        cVar3 = (char)local_8;
        if (local_8 < local_10) {
          cVar3 = (char)local_10;
        }
        *pbVar5 = *pbVar5 + cVar3;
      }
      local_20 = FUN_0043a4bf(this,param_1);
      if ((int)(0xff - (uint)*pbVar5) <= local_20) {
        local_20 = 0xff - (uint)*pbVar5;
      }
      *pbVar5 = *pbVar5 + (char)local_20;
      iVar4 = FUN_0043b420((char *)param_1,(char *)((int)this + 6));
      if ((iVar4 != 0) && (local_10 == 0)) {
        if ((int)(0xff - (uint)*pbVar5) < 2) {
          cVar3 = -1 - *pbVar5;
        }
        else {
          cVar3 = '\x01';
        }
        *pbVar5 = *pbVar5 + cVar3;
      }
    }
    if ((DAT_004b2c38 != -1) && (iVar4 = FUN_0043b420((char *)param_1,&DAT_004b2c38), iVar4 != 0)) {
      *pbVar5 = 0;
    }
    if (DAT_004b2c4c < *pbVar5) {
      if (local_10 < local_8) {
        DAT_004b2c44 = DAT_004b2c40;
        DAT_004b2c28 = DAT_004b2c2c;
      }
      else {
        DAT_004b2c44 = 0xff;
        DAT_004b2c28 = DAT_004b2c30;
      }
      DAT_004b2c4c = *pbVar5;
      FUN_004065a0(&DAT_004b2c20,param_1);
    }
  }
  return;
}

