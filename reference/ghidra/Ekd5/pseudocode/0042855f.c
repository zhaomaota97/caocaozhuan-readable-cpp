/* Ghidra pseudocode, not original source. Address: 0042855f */

undefined4 __cdecl FUN_0042855f(short param_1,short param_2,short param_3,short param_4)

{
  short sVar1;
  undefined2 local_8;
  
  if (param_1 < param_3) {
    if (param_2 < param_4) {
      if ((ushort)(param_3 - param_1) < (ushort)(param_4 - param_2)) {
        local_8 = 2;
      }
      else {
        local_8 = 1;
      }
    }
    else if ((ushort)(param_3 - param_1) < (ushort)(param_2 - param_4)) {
      local_8 = 0;
    }
    else {
      local_8 = 1;
    }
    sVar1 = 0;
  }
  else if (param_2 < param_4) {
    sVar1 = param_2 >> 0xf;
    if ((ushort)(param_1 - param_3) < (ushort)(param_4 - param_2)) {
      local_8 = 2;
    }
    else {
      local_8 = 3;
    }
  }
  else {
    sVar1 = param_4 >> 0xf;
    if ((ushort)(param_1 - param_3) < (ushort)(param_2 - param_4)) {
      local_8 = 0;
    }
    else {
      local_8 = 3;
    }
  }
  return CONCAT22(sVar1,local_8);
}

