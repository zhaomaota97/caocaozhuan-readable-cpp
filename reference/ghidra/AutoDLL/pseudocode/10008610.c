/* Ghidra pseudocode, not original source. Address: 10008610 */


void __fastcall FUN_10008610(int *param_1)

{
  int iVar1;
  
  iVar1 = FUN_100076e0(param_1);
  param_1[3] = *(int *)(iVar1 + 0x4c);
  param_1[4] = *(int *)(iVar1 + 0x48);
  FUN_1000a489(iVar1,param_1 + 3,param_1[1]);
  FUN_1000a4e7(iVar1,param_1 + 4,param_1[1]);
  if ((*(uint *)(iVar1 + 0x350) & 2) == 0) {
    *(uint *)(iVar1 + 0x350) = *(uint *)(iVar1 + 0x350) | 2;
    *(undefined1 *)(param_1 + 5) = 2;
  }
  return;
}

