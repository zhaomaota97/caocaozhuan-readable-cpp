/* Ghidra pseudocode, not original source. Address: 0045965d */

void FUN_0045965d(ushort *param_1,uint param_2)

{
  byte bVar1;
  char cVar2;
  bool bVar3;
  uint uVar4;
  undefined2 *puVar5;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  byte local_10;
  byte bStack_f;
  undefined *local_8;
  
  local_8 = (undefined *)0x0;
  bVar1 = 0;
  do {
    if (0x72 < bVar1) {
LAB_004596be:
      if ((local_8 != (undefined *)0x0) && (cVar2 = FUN_00418c90((int)local_8), cVar2 == '\x02')) {
        puVar5 = (undefined2 *)FUN_00403360((int)local_8);
        bStack_f = (byte)((ushort)*puVar5 >> 8);
        local_10 = (byte)*puVar5;
        FUN_0045503f(&DAT_004b4250,local_10,bStack_f);
        bVar3 = FUN_00425af0(local_8,2);
        if ((CONCAT31(extraout_var,bVar3) != 0) &&
           (bVar3 = FUN_00425af0(local_8,4), CONCAT31(extraout_var_00,bVar3) != 0)) {
          FUN_00406690(local_8,6);
          FUN_00453b13(&DAT_004b4250);
          FUN_0042c557();
          FUN_0042d5f1(param_1,param_2,0);
          FUN_00442718(local_8,6);
          FUN_0043fcc9((int)local_8);
          return;
        }
        FUN_0042c557();
        FUN_0042d5f1(param_1,param_2,0);
      }
      return;
    }
    uVar4 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
    if (uVar4 == param_2) {
      local_8 = &DAT_004b2c50 + (uint)bVar1 * 0x24;
      goto LAB_004596be;
    }
    bVar1 = bVar1 + 1;
  } while( true );
}

