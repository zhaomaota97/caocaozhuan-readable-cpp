/* Ghidra pseudocode, not original source. Address: 00468c7d */

undefined4 __cdecl FUN_00468c7d(byte param_1,uint param_2)

{
  uint uVar1;
  undefined4 local_8;
  
  if (((param_1 < 0x27) && ((uint)param_1 % 3 < 2)) &&
     (uVar1 = ((uint)param_1 % 3 + 1) * 0xf,
     uVar1 - (param_2 & 0xff) == 0 || uVar1 < (param_2 & 0xff))) {
    local_8 = 1;
  }
  else {
    local_8 = 0;
  }
  return local_8;
}

