/* Ghidra pseudocode, not original source. Address: 0045ade5 */

void FUN_0045ade5(undefined1 param_1,undefined1 param_2,uint param_3,uint param_4,uint param_5,
                 byte param_6,byte param_7)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  bool bVar4;
  byte local_14;
  char local_13;
  uint local_10;
  uint local_c;
  uint local_8;
  
  FUN_0045f710(&local_14);
  local_10 = CONCAT31(local_10._1_3_,param_2);
  while ((local_10 & 0xff) <= (param_4 & 0xff)) {
    local_c = CONCAT31(local_c._1_3_,param_1);
    while ((local_c & 0xff) <= (param_3 & 0xff)) {
      local_14 = (byte)local_c;
      local_13 = (char)local_10;
      bVar1 = FUN_00435884(&local_14);
      local_8 = CONCAT31(local_8._1_3_,bVar1);
      if ((bVar1 != 0xff) &&
         (cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24)), cVar2 == '\x02')) {
        bVar4 = false;
        uVar3 = FUN_0043fc1a((uint)(&DAT_004b2c50 + (local_8 & 0xff) * 0x24));
        switch(param_5 & 0xff) {
        case 0:
        case 1:
        case 2:
        case 3:
          bVar4 = (param_5 & 0xff) == (uVar3 & 0xff);
          break;
        case 4:
          if (((uVar3 & 0xff) == 0) || ((uVar3 & 0xff) == 1)) {
            bVar4 = true;
          }
          else {
            bVar4 = false;
          }
          break;
        case 5:
          if (((uVar3 & 0xff) == 2) || ((uVar3 & 0xff) == 3)) {
            bVar4 = true;
          }
          else {
            bVar4 = false;
          }
          break;
        case 6:
          bVar4 = true;
        }
        if (bVar4) {
          uVar3 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (local_8 & 0xff) * 0x24));
          FUN_0045aa5c(uVar3,param_6,param_7,1);
        }
      }
      local_c = CONCAT31(local_c._1_3_,(byte)local_c + '\x01');
    }
    local_10 = CONCAT31(local_10._1_3_,(char)local_10 + '\x01');
  }
  return;
}

