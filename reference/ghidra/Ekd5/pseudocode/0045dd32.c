/* Ghidra pseudocode, not original source. Address: 0045dd32 */

int __cdecl FUN_0045dd32(uint param_1,uint param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  iVar1 = *(int *)(param_3 + (param_1 & 0xff) * 4);
  uVar2 = FUN_00407872(*(int *)(param_3 + (param_2 & 0xff) * 4));
  uVar3 = FUN_00407872(iVar1);
  return (uVar2 & 0xff) - (uVar3 & 0xff);
}

