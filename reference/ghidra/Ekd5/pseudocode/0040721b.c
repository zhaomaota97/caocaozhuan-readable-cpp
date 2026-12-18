/* Ghidra pseudocode, not original source. Address: 0040721b */

void __fastcall FUN_0040721b(void *param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 500;
  uVar1 = FUN_00407c0e(param_1,param_2,5);
  FUN_0047fa89(*(int *)((int)param_1 + 0x1c),uVar1 & 0xff,iVar2);
  return;
}

