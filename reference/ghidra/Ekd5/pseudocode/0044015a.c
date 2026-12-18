/* Ghidra pseudocode, not original source. Address: 0044015a */

undefined4 __fastcall FUN_0044015a(int *param_1,undefined4 param_2)

{
  bool bVar1;
  uint uVar2;
  undefined3 extraout_var;
  
  uVar2 = FUN_0040721b(&DAT_004a1b68 + *param_1 * 0x48,param_2);
  if ((uVar2 / 5 <= (uint)param_1[4]) &&
     (bVar1 = FUN_00425af0(param_1,0x20), CONCAT31(extraout_var,bVar1) == 0)) {
    return 0;
  }
  return 1;
}

