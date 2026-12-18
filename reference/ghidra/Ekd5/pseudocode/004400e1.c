/* Ghidra pseudocode, not original source. Address: 004400e1 */

undefined4 __fastcall FUN_004400e1(int *param_1)

{
  undefined1 uVar1;
  undefined4 local_8;
  
  uVar1 = FUN_0043b470(param_1);
  switch(uVar1) {
  case 0:
  case 1:
  case 7:
  case 9:
  case 10:
  case 0xe:
  case 0xf:
  case 0x12:
    local_8 = 1;
    break;
  default:
    local_8 = 0;
  }
  return local_8;
}

