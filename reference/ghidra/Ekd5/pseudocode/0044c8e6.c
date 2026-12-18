/* Ghidra pseudocode, not original source. Address: 0044c8e6 */

char FUN_0044c8e6(uint param_1,char param_2,undefined1 param_3,undefined1 param_4,uint param_5,
                 uint param_6)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  bool bVar4;
  byte local_18;
  char local_17;
  uint local_14;
  uint local_10;
  uint local_c;
  char local_8;
  
  local_8 = '\0';
  if (param_2 == '\x01') {
    FUN_0045f710(&local_18);
    local_14 = CONCAT31(local_14._1_3_,param_4);
    while ((local_14 & 0xff) <= (param_6 & 0xff)) {
      local_10 = CONCAT31(local_10._1_3_,param_3);
      while ((local_10 & 0xff) <= (param_5 & 0xff)) {
        local_18 = (byte)local_10;
        local_17 = (char)local_14;
        bVar1 = FUN_00435884(&local_18);
        local_c = CONCAT31(local_c._1_3_,bVar1);
        if ((bVar1 != 0xff) &&
           (cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24)), cVar2 == '\x02')) {
          bVar4 = false;
          uVar3 = FUN_0043fc1a((uint)(&DAT_004b2c50 + (local_c & 0xff) * 0x24));
          switch(param_1 & 0xff) {
          case 0:
          case 1:
          case 2:
          case 3:
            bVar4 = (param_1 & 0xff) == (uVar3 & 0xff);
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
          local_8 = local_8 + bVar4;
        }
        local_10 = CONCAT31(local_10._1_3_,(byte)local_10 + '\x01');
      }
      local_14 = CONCAT31(local_14._1_3_,(char)local_14 + '\x01');
    }
  }
  else {
    for (bVar1 = 0; bVar1 < 0x73; bVar1 = bVar1 + 1) {
      cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      if (cVar2 == '\x02') {
        bVar4 = false;
        uVar3 = FUN_0043fc1a((uint)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
        switch(param_1 & 0xff) {
        case 0:
        case 1:
        case 2:
        case 3:
          bVar4 = (param_1 & 0xff) == (uVar3 & 0xff);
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
        local_8 = local_8 + bVar4;
      }
    }
  }
  return local_8;
}

