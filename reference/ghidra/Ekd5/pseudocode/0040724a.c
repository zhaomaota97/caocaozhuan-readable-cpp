/* Ghidra pseudocode, not original source. Address: 0040724a */

void __fastcall FUN_0040724a(void *param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0xfa;
  uVar1 = FUN_00407c0e(param_1,param_2,6);
  FUN_0047fa89((uint)*(byte *)((int)param_1 + 0x20),uVar1 & 0xff,iVar2);
  return;
}

