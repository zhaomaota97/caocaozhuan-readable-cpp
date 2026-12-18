/* Ghidra pseudocode, not original source. Address: 004072bd */

uint __fastcall FUN_004072bd(void *param_1,undefined4 param_2)

{
  uint uVar1;
  undefined4 extraout_EDX;
  undefined4 local_c;
  
  uVar1 = FUN_00407c0e(param_1,param_2,8);
  if ((uVar1 & 0xff) < 10) {
    local_c = 10;
  }
  else {
    local_c = FUN_00407c0e(param_1,extraout_EDX,8);
    local_c = local_c & 0xff;
  }
  return local_c;
}

