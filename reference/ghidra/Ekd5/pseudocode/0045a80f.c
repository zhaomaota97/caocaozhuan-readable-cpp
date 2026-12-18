/* Ghidra pseudocode, not original source. Address: 0045a80f */

void FUN_0045a80f(undefined1 param_1,undefined1 param_2,uint param_3,uint param_4,uint param_5,
                 int param_6,int param_7)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  bool bVar5;
  int iVar6;
  int iVar7;
  uint local_28;
  uint local_24;
  byte local_14;
  char local_13;
  uint local_10;
  uint local_c;
  uint local_8;
  
  FUN_0045f710(&local_14);
  if ((int)(DAT_004b422c - 1) < (int)(param_3 & 0xff)) {
    local_24 = DAT_004b422c - 1;
  }
  else {
    local_24 = param_3 & 0xff;
  }
  if ((int)(DAT_004b422d - 1) < (int)(param_4 & 0xff)) {
    local_28 = DAT_004b422d - 1;
  }
  else {
    local_28 = param_4 & 0xff;
  }
  local_10 = CONCAT31(local_10._1_3_,param_2);
  while ((local_10 & 0xff) <= (local_28 & 0xff)) {
    local_c = CONCAT31(local_c._1_3_,param_1);
    while ((local_c & 0xff) <= (local_24 & 0xff)) {
      local_14 = (byte)local_c;
      local_13 = (char)local_10;
      bVar1 = FUN_00435884(&local_14);
      local_8 = CONCAT31(local_8._1_3_,bVar1);
      if ((bVar1 != 0xff) &&
         (cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24)), cVar2 == '\x02')) {
        bVar5 = false;
        uVar3 = FUN_0043fc1a((uint)(&DAT_004b2c50 + (local_8 & 0xff) * 0x24));
        switch(param_5 & 0xff) {
        case 0:
        case 1:
        case 2:
        case 3:
          bVar5 = (param_5 & 0xff) == (uVar3 & 0xff);
          break;
        case 4:
          if (((uVar3 & 0xff) == 0) || ((uVar3 & 0xff) == 1)) {
            bVar5 = true;
          }
          else {
            bVar5 = false;
          }
          break;
        case 5:
          if (((uVar3 & 0xff) == 2) || ((uVar3 & 0xff) == 3)) {
            bVar5 = true;
          }
          else {
            bVar5 = false;
          }
          break;
        case 6:
          bVar5 = true;
        }
        if (bVar5) {
          iVar6 = param_6;
          iVar7 = param_7;
          iVar4 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (local_8 & 0xff) * 0x24));
          FUN_0045a7b7(iVar4,iVar6,iVar7);
        }
      }
      local_c = CONCAT31(local_c._1_3_,(byte)local_c + '\x01');
    }
    local_10 = CONCAT31(local_10._1_3_,(char)local_10 + '\x01');
  }
  return;
}

