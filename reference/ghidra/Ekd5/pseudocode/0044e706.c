/* Ghidra pseudocode, not original source. Address: 0044e706 */

undefined4 FUN_0044e706(void)

{
  bool bVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined4 uVar5;
  uint local_30;
  undefined1 auStack_28 [36];
  
  bVar4 = 0;
  for (local_30 = 0; local_30 < 0x23; local_30 = local_30 + 1) {
    bVar1 = FUN_00425af0(&DAT_004b2c50 + local_30 * 0x24,2);
    if (CONCAT31(extraout_var,bVar1) == 0) {
      bVar1 = FUN_00425af0(&DAT_004b2c50 + local_30 * 0x24,4);
      if (CONCAT31(extraout_var_00,bVar1) == 0) {
        cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + local_30 * 0x24));
        if (cVar2 == '\x02') {
          cVar2 = FUN_00425ad0((int)(&DAT_004b2c50 + local_30 * 0x24));
          if (cVar2 == '\a') {
            bVar1 = FUN_0043ff54((int)(&DAT_004b2c50 + local_30 * 0x24));
            if (CONCAT31(extraout_var_01,bVar1) != 0) {
              bVar3 = FUN_004066e0(&DAT_004b2c50 + local_30 * 0x24,8);
              if (CONCAT31(extraout_var_02,bVar3) == 0) {
                auStack_28[bVar4] = (undefined1)local_30;
                bVar4 = bVar4 + 1;
              }
            }
          }
        }
      }
    }
  }
  if (bVar4 == 0) {
    FUN_0042f699(0);
    uVar5 = 1;
  }
  else {
    DAT_004b4238 = DAT_004b4238 + 1;
    if (bVar4 <= DAT_004b4238) {
      DAT_004b4238 = 0;
    }
    uVar5 = FUN_00453e32(&DAT_004b4250);
    FUN_00455298(&DAT_004b4250,CONCAT31((int3)((uint)uVar5 >> 8),auStack_28[DAT_004b4238]));
    uVar5 = 0;
  }
  return uVar5;
}

