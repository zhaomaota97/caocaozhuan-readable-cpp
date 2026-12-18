/* Ghidra pseudocode, not original source. Address: 00467146 */

undefined4 __thiscall FUN_00467146(void *this,int param_1)

{
  bool bVar1;
  byte *pbVar2;
  undefined3 extraout_var;
  undefined4 local_10;
  
  if (param_1 < 0) {
    local_10 = 0;
  }
  else {
    pbVar2 = (byte *)FUN_00463f9c(this,param_1);
    if ((*(int *)(pbVar2 + 4) == 0) &&
       (bVar1 = FUN_0040c72a((uint)(&DAT_004a1140 + (uint)*pbVar2 * 0x19)),
       CONCAT31(extraout_var,bVar1) != 0)) {
      local_10 = 0;
    }
    else {
      local_10 = 1;
    }
  }
  return local_10;
}

