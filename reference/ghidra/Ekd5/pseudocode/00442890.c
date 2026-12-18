/* Ghidra pseudocode, not original source. Address: 00442890 */

void __thiscall FUN_00442890(void *this,char param_1,byte param_2)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  undefined *this_00;
  
  this_00 = &DAT_004a1b68 + *(int *)this * 0x48;
  bVar1 = FUN_0041df70(this);
  if (0xad < *(uint *)this) {
    uVar2 = FUN_00409560(0x4b0770);
    switch(uVar2) {
    case 0:
      param_1 = '\0';
      break;
    case 1:
      param_1 = '\x01';
      break;
    case 2:
    case 3:
      param_1 = '\x02';
    }
  }
  if (param_1 != '\0') {
    if (param_1 == '\x01') {
      if ((bVar1 < 0x27) && (0xe < param_2)) {
        FUN_0040dff0(this_00,bVar1 + 1);
      }
    }
    else if ((param_1 == '\x02') && (bVar1 < 0x27)) {
      if (param_2 < 0x1e) {
        if (0xe < param_2) {
          FUN_0040dff0(this_00,bVar1 + 1);
        }
      }
      else {
        FUN_0040dff0(this_00,bVar1 + 2);
      }
    }
  }
  FUN_0040e010(this_00,param_2);
  for (bVar1 = 0; bVar1 < 7; bVar1 = bVar1 + 1) {
    iVar3 = FUN_004089cb(this_00,(uint)bVar1);
    FUN_00406e17(this_00,bVar1,iVar3);
  }
  return;
}

