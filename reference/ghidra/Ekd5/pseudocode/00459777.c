/* Ghidra pseudocode, not original source. Address: 00459777 */

void FUN_00459777(ushort *param_1,int param_2,uint param_3)

{
  char cVar1;
  byte bVar2;
  bool bVar3;
  int iVar4;
  uint uVar5;
  undefined2 *puVar6;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint uVar7;
  byte local_10;
  byte bStack_f;
  undefined4 *local_8;
  
  local_8 = (undefined4 *)0x0;
  for (bVar2 = 0; bVar2 < 0x73; bVar2 = bVar2 + 1) {
    iVar4 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
    if (iVar4 == param_2) {
      local_8 = (undefined4 *)(&DAT_004b2c50 + (uint)bVar2 * 0x24);
      break;
    }
  }
  if ((local_8 == (undefined4 *)0x0) || (cVar1 = FUN_00418c90((int)local_8), cVar1 != '\x02')) {
    for (bVar2 = 0; bVar2 < 0x73; bVar2 = bVar2 + 1) {
      uVar5 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
      if (uVar5 == param_3) {
        local_8 = (undefined4 *)(&DAT_004b2c50 + (uint)bVar2 * 0x24);
        break;
      }
    }
  }
  if ((local_8 == (undefined4 *)0x0) || (cVar1 = FUN_00418c90((int)local_8), cVar1 != '\x02')) {
    FUN_0042c557();
    FUN_0042d5f1(param_1,param_3,0);
  }
  else {
    puVar6 = (undefined2 *)FUN_00403360((int)local_8);
    bStack_f = (byte)((ushort)*puVar6 >> 8);
    local_10 = (byte)*puVar6;
    FUN_0045503f(&DAT_004b4250,local_10,bStack_f);
    bVar3 = FUN_00425af0(local_8,2);
    if ((CONCAT31(extraout_var,bVar3) == 0) ||
       (bVar3 = FUN_00425af0(local_8,4), CONCAT31(extraout_var_00,bVar3) == 0)) {
      FUN_0042c557();
      uVar7 = 0;
      uVar5 = FUN_0045f670(local_8);
      FUN_0042d5f1(param_1,uVar5,uVar7);
    }
    else {
      FUN_00406690(local_8,6);
      FUN_0043fcc9((int)local_8);
      FUN_0042c557();
      uVar7 = 0;
      uVar5 = FUN_0045f670(local_8);
      FUN_0042d5f1(param_1,uVar5,uVar7);
      FUN_00442718(local_8,6);
      FUN_0043fcc9((int)local_8);
    }
  }
  return;
}

