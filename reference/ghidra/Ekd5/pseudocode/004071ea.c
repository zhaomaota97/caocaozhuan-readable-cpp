/* Ghidra pseudocode, not original source. Address: 004071ea */

void __fastcall FUN_004071ea(void *param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 300;
  uVar1 = FUN_00407c0e(param_1,param_2,4);
  FUN_0047fa89((uint)*(byte *)((int)param_1 + 0x19),uVar1 & 0xff,iVar2);
  return;
}

