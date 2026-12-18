/* Ghidra pseudocode, not original source. Address: 0041c4e9 */

undefined4 __cdecl FUN_0041c4e9(uint param_1,uint param_2,int param_3)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  undefined4 *this;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  int iVar5;
  undefined4 local_10;
  
  uVar1 = FUN_00409540((int)(&DAT_004a1140 + (param_1 & 0xff) * 0x19));
  this = (undefined4 *)(&DAT_004b2c50 + (param_2 & 0xff) * 0x24);
  local_10 = 1;
  switch(uVar1) {
  case 0x3f:
    break;
  case 0x41:
    if ((param_3 != 0) && (bVar3 = FUN_004066e0(this,8), CONCAT31(extraout_var,bVar3) == 0)) {
      local_10 = 0;
    }
    break;
  case 0x42:
    if ((param_3 != 0) && (bVar3 = FUN_004066e0(this,0x10), CONCAT31(extraout_var_00,bVar3) == 0)) {
      local_10 = 0;
    }
    break;
  case 0x43:
    if ((param_3 != 0) && (bVar3 = FUN_004066e0(this,2), CONCAT31(extraout_var_01,bVar3) == 0)) {
      local_10 = 0;
    }
    break;
  case 0x44:
    if ((param_3 != 0) && (bVar3 = FUN_004066e0(this,4), CONCAT31(extraout_var_02,bVar3) == 0)) {
      local_10 = 0;
    }
    break;
  case 0x45:
    if ((param_3 != 0) && (cVar2 = FUN_0041e030((int)this), cVar2 == '\0')) {
      local_10 = 0;
    }
    break;
  case 0x4b:
    iVar5 = FUN_0045f670(this);
    bVar3 = FUN_004065d0((int)(&DAT_004a1b68 + iVar5 * 0x48));
    if (0x31 < bVar3) {
      if (param_3 == 0) {
        FUN_0042f699(2);
      }
      local_10 = 0;
    }
    break;
  case 0x4c:
    iVar5 = FUN_0045f670(this);
    bVar3 = FUN_00406610((int)(&DAT_004a1b68 + iVar5 * 0x48));
    if (bVar3 < 0x27) {
      if (bVar3 % 3 == 2) {
        if (param_3 == 0) {
          FUN_0042f699(2);
        }
        local_10 = 0;
      }
      else {
        iVar5 = FUN_0045f670(this);
        bVar4 = FUN_004065d0((int)(&DAT_004a1b68 + iVar5 * 0x48));
        if (bVar4 < (byte)((bVar3 % 3 + 1) * '\x0f')) {
          if (param_3 == 0) {
            FUN_0042f699(2);
          }
          local_10 = 0;
        }
      }
    }
    else {
      if (param_3 == 0) {
        FUN_0042f699(2);
      }
      local_10 = 0;
    }
  }
  return local_10;
}

