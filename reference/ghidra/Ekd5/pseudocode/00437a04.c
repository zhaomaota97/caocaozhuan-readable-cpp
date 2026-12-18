/* Ghidra pseudocode, not original source. Address: 00437a04 */

void __cdecl FUN_00437a04(byte param_1,byte param_2,byte param_3,uint param_4,char param_5)

{
  byte bVar1;
  bool bVar2;
  bool bVar3;
  int iVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  byte local_c [4];
  uint local_8;
  
  if ((param_1 < DAT_004b422c) && (param_2 < DAT_004b422d)) {
    if ((param_4 & 0x80) == 0) {
      iVar4 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
      *(byte *)(iVar4 + 0x12c0 + (uint)param_1 + (uint)param_2 * (uint)DAT_004b422c) = param_3;
      iVar4 = FUN_0047fa40(&DAT_004aab68,0,0,4);
      *(byte *)(iVar4 + (uint)param_1 + (uint)param_2 * (uint)DAT_004b422c) = param_3;
    }
    if (param_5 == '\0') {
      FUN_00418cd0(local_c,param_1,param_2);
      bVar1 = FUN_00435884(local_c);
      local_8 = CONCAT31(local_8._1_3_,bVar1);
      if (bVar1 != 0xff) {
        bVar2 = FUN_00406710((int)(&DAT_004b2c50 + (uint)param_3 * 0x24));
        bVar3 = FUN_00406710((int)(&DAT_004b2c50 + (local_8 & 0xff) * 0x24));
        if ((param_4 & 1) == 0) {
          if ((CONCAT31(extraout_var,bVar2) != CONCAT31(extraout_var_00,bVar3)) &&
             (iVar4 = FUN_00472c90((int)(&DAT_004b2c50 + (local_8 & 0xff) * 0x24)), iVar4 != 0)) {
            *DAT_004b2c34 = (undefined1)local_8;
            DAT_004b2c34 = DAT_004b2c34 + 1;
          }
        }
        else if ((CONCAT31(extraout_var,bVar2) == CONCAT31(extraout_var_00,bVar3)) &&
                (iVar4 = FUN_00472c90((int)(&DAT_004b2c50 + (local_8 & 0xff) * 0x24)), iVar4 != 0))
        {
          *DAT_004b2c34 = (undefined1)local_8;
          DAT_004b2c34 = DAT_004b2c34 + 1;
        }
      }
    }
    else {
      iVar4 = FUN_0047fa40(&DAT_004aab68,0xc80,0,4);
      *(undefined1 *)(iVar4 + (uint)param_1 + (uint)param_2 * (uint)DAT_004b422c) = 1;
    }
  }
  return;
}

