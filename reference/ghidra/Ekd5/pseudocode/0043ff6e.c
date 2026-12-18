/* Ghidra pseudocode, not original source. Address: 0043ff6e */

undefined4 __fastcall FUN_0043ff6e(int *param_1)

{
  undefined1 uVar1;
  undefined4 local_8;
  
  uVar1 = FUN_0043b470(param_1);
  switch(uVar1) {
  case 0:
  case 3:
  case 4:
  case 0xb:
  case 0xd:
  case 0x11:
  case 0x14:
    local_8 = 1;
    break;
  default:
    local_8 = 0;
  }
  return local_8;
}

