/* Ghidra pseudocode, not original source. Address: 0045dd81 */

int __cdecl FUN_0045dd81(uint param_1,uint param_2,int param_3)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  
  iVar1 = *(int *)(param_3 + (param_1 & 0xff) * 4);
  bVar2 = FUN_004065d0(*(int *)(param_3 + (param_2 & 0xff) * 4));
  bVar3 = FUN_004065d0(iVar1);
  return (uint)bVar2 - (uint)bVar3;
}

