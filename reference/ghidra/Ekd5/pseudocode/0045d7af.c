/* Ghidra pseudocode, not original source. Address: 0045d7af */

void __fastcall FUN_0045d7af(int *param_1)

{
  ushort uVar1;
  undefined2 extraout_var;
  
  if ((char)param_1[2] != -1) {
    uVar1 = FUN_00409500(*(ushort **)(*param_1 + (uint)*(byte *)(param_1 + 2) * 4));
    FUN_00479795(CONCAT22(extraout_var,uVar1));
    SetActiveWindow(DAT_004b7508);
  }
  return;
}

