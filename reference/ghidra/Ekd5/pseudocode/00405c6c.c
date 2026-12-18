/* Ghidra pseudocode, not original source. Address: 00405c6c */

void __fastcall FUN_00405c6c(byte *param_1)

{
  byte bVar1;
  int iVar2;
  
  FUN_00450984(*param_1,param_1[1],0,0,*(uint *)(param_1 + 0x428),*(uint *)(param_1 + 0x42c),0,1);
  iVar2 = 1;
  bVar1 = FUN_00406650(*(int *)(param_1 + 8));
  FUN_00408950(*(void **)(param_1 + 8),(uint)bVar1 + *(int *)(param_1 + 0x428),iVar2);
  FUN_004082d6(*(void **)(param_1 + 8),0,*(int *)(param_1 + 0x42c));
  return;
}

