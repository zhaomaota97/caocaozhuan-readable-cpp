/* Ghidra pseudocode, not original source. Address: 00457428 */

void FUN_00457428(uint param_1,int param_2,byte param_3,int param_4,int param_5,int param_6)

{
  char cVar1;
  byte bVar2;
  bool bVar3;
  byte bVar4;
  byte bVar5;
  undefined1 uVar6;
  uint uVar7;
  undefined2 *puVar8;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int iVar9;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  int iVar10;
  int iVar11;
  byte local_18;
  byte bStack_17;
  undefined *local_10;
  undefined *local_8;
  
  local_8 = (undefined *)0x0;
  local_10 = (undefined *)0x0;
  if (param_1 < 0x200) {
    for (bVar2 = 0; bVar2 < 0x73; bVar2 = bVar2 + 1) {
      uVar7 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
      if (uVar7 == param_1) {
        local_8 = &DAT_004b2c50 + (uint)bVar2 * 0x24;
        break;
      }
    }
    if ((local_8 != (undefined *)0x0) && (cVar1 = FUN_00418c90((int)local_8), cVar1 == '\x02')) {
      bVar2 = FUN_0043e320((int)local_8);
      puVar8 = (undefined2 *)FUN_00403360((int)local_8);
      local_18 = (byte)*puVar8;
      bStack_17 = (byte)((ushort)*puVar8 >> 8);
      if (param_2 == 0xffff) {
        if (bVar2 != param_3) {
          if (param_5 != 0) {
            FUN_0045503f(&DAT_004b4250,local_18,bStack_17);
            FUN_00403340(&DAT_004b1b18,8);
            FUN_0042c4e0();
          }
          FUN_0047467a(&DAT_004b69b0,6,1);
          FUN_00406670(local_8,param_3);
          bVar4 = 0xff;
          bVar2 = FUN_0041c2b0((int)local_8);
          FUN_00435829(bVar2,bVar4);
          bVar3 = FUN_00425af0(local_8,2);
          if ((CONCAT31(extraout_var,bVar3) == 0) ||
             (bVar3 = FUN_00425af0(local_8,4), CONCAT31(extraout_var_00,bVar3) == 0)) {
            FUN_0043fcc9((int)local_8);
          }
          else {
            FUN_00406690(local_8,6);
            FUN_0043fcc9((int)local_8);
            FUN_00442718(local_8,6);
          }
          if (param_6 != 0) {
            FUN_00403340(&DAT_004b1b18,8);
            FUN_0042c4e0();
          }
        }
      }
      else if (param_1 < 0x200) {
        for (bVar4 = 0; bVar4 < 0x73; bVar4 = bVar4 + 1) {
          iVar9 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar4 * 0x24));
          if (iVar9 == param_2) {
            local_10 = &DAT_004b2c50 + (uint)bVar4 * 0x24;
            break;
          }
        }
        if ((local_10 != (undefined *)0x0) && (cVar1 = FUN_00418c90((int)local_10), cVar1 == '\x02')
           ) {
          iVar11 = 0;
          iVar10 = 0;
          iVar9 = 0;
          bVar4 = FUN_0041c2b0((int)local_10);
          bVar5 = FUN_0041c2b0((int)local_8);
          bVar4 = FUN_004351da(bVar5,bVar4,iVar9,iVar10,iVar11);
          if (CONCAT31(extraout_var_01,bVar4) != (uint)bVar2) {
            if (param_5 != 0) {
              FUN_0045503f(&DAT_004b4250,local_18,bStack_17);
              FUN_00403340(&DAT_004b1b18,8);
              FUN_0042c4e0();
            }
            FUN_0047467a(&DAT_004b69b0,6,1);
            bVar2 = FUN_0041c2b0((int)local_10);
            bVar4 = FUN_0041c2b0((int)local_8);
            FUN_00435829(bVar4,bVar2);
            if (param_4 != 0) {
              uVar6 = FUN_0043e320((int)local_8);
              switch(uVar6) {
              case 0:
                FUN_00406670(local_8,2);
                break;
              case 1:
                FUN_00406670(local_8,3);
                FUN_0043fd34(local_8,0);
                break;
              case 2:
                FUN_00406670(local_8,0);
                break;
              case 3:
                FUN_00406670(local_8,1);
                FUN_0043fd34(local_8,1);
              }
            }
            bVar3 = FUN_00425af0(local_8,2);
            if ((CONCAT31(extraout_var_02,bVar3) == 0) ||
               (bVar3 = FUN_00425af0(local_8,4), CONCAT31(extraout_var_03,bVar3) == 0)) {
              FUN_0043fcc9((int)local_8);
            }
            else {
              FUN_00406690(local_8,6);
              FUN_0043fcc9((int)local_8);
              FUN_00442718(local_8,6);
            }
            if (param_6 != 0) {
              FUN_00403340(&DAT_004b1b18,8);
              FUN_0042c4e0();
            }
          }
        }
      }
    }
  }
  return;
}

