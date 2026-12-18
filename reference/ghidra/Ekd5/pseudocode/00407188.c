/* Ghidra pseudocode, not original source. Address: 00407188 */

void __fastcall FUN_00407188(void *param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 400;
  uVar1 = FUN_00407c0e(param_1,param_2,2);
  FUN_0047fa89((uint)*(byte *)((int)param_1 + 0x17),uVar1 & 0xff,iVar2);
  return;
}

