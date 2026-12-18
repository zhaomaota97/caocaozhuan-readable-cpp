/* Ghidra pseudocode, not original source. Address: 0045aa5c */

void FUN_0045aa5c(uint param_1,byte param_2,byte param_3,int param_4)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int local_28;
  uint local_24;
  int local_20;
  uint local_1c;
  
  if (((param_1 < 0x201) && (uVar2 = FUN_0043e4d6(param_1), (uVar2 & 0xff) != 0xff)) &&
     (cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24)), cVar1 == '\x02')) {
    if ((param_4 != 0) && (param_2 < 7)) {
      FUN_0043e69f((byte)uVar2,param_2,param_3);
    }
    switch(param_2) {
    case 0:
      FUN_0045b850(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24,param_3);
      break;
    case 1:
      FUN_0045b870(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24,param_3);
      break;
    case 2:
      FUN_0045b890(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24,param_3);
      break;
    case 3:
      FUN_0045b8b0(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24,param_3);
      break;
    case 4:
      FUN_0045b8d0(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24,param_3);
      break;
    case 5:
      FUN_0045b8f0(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24,param_3);
      break;
    case 6:
      if ((param_3 & 0x80) == 0) {
        FUN_004066c0(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24,param_3);
      }
      else {
        FUN_00418da0(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24,param_3);
      }
      break;
    case 7:
      iVar3 = FUN_00472c90((int)(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24));
      if (iVar3 < (int)(uint)param_3) {
        local_1c = FUN_00472c90((int)(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24));
      }
      else {
        local_1c = (uint)param_3;
      }
      iVar3 = FUN_00472c90((int)(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24));
      if (iVar3 - local_1c < 2) {
        local_20 = 1;
      }
      else {
        local_20 = FUN_00472c90((int)(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24));
        local_20 = local_20 - local_1c;
      }
      FUN_0043f6cd((int *)(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24),local_20,local_20);
      break;
    case 8:
      iVar3 = FUN_00472840((int)(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24));
      if (iVar3 < (int)(uint)param_3) {
        local_24 = FUN_00472840((int)(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24));
      }
      else {
        local_24 = (uint)param_3;
      }
      iVar3 = FUN_00472840((int)(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24));
      if (iVar3 - local_24 < 2) {
        local_28 = 1;
      }
      else {
        local_28 = FUN_00472840((int)(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24));
        local_28 = local_28 - local_24;
      }
      FUN_0043f70e((int *)(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24),local_28,local_28);
    }
    FUN_0043fcc9((int)(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24));
    uVar2 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uVar2 & 0xff) * 0x24));
    FUN_00479a01(uVar2);
  }
  return;
}

