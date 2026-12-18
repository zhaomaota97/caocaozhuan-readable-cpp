/* Ghidra pseudocode, not original source. Address: 004653a9 */

int FUN_004653a9(int param_1,int param_2,int param_3)

{
  byte bVar1;
  byte bVar2;
  int local_8;
  
  local_8 = 0;
  if (param_3 == 0) {
    local_8 = param_1 - param_2;
  }
  else if (param_3 == 1) {
    bVar1 = FUN_0043e320((int)(&DAT_004af4c0 + param_1 * 0x46));
    bVar2 = FUN_0043e320((int)(&DAT_004af4c0 + param_2 * 0x46));
    local_8 = (uint)bVar1 - (uint)bVar2;
  }
  else if (param_3 == 2) {
    bVar1 = FUN_00425ad0((int)(&DAT_004af4c0 + param_1 * 0x46));
    bVar2 = FUN_00425ad0((int)(&DAT_004af4c0 + param_2 * 0x46));
    local_8 = (uint)bVar1 - (uint)bVar2;
  }
  return local_8;
}

