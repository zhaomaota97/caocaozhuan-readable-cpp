/* Ghidra pseudocode, not original source. Address: 0043ffed */

undefined4 __fastcall FUN_0043ffed(int *param_1)

{
  undefined1 uVar1;
  undefined4 local_8;
  
  uVar1 = FUN_0043b470(param_1);
  switch(uVar1) {
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0x12:
  case 0x13:
  case 0x14:
    local_8 = 1;
    break;
  default:
    local_8 = 0;
  }
  return local_8;
}

