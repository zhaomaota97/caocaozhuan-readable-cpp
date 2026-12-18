/* Ghidra pseudocode, not original source. Address: 0045de14 */

int __cdecl FUN_0045de14(uint param_1,uint param_2,int param_3)

{
  void *pvVar1;
  void *pvVar2;
  int iVar3;
  undefined8 uVar4;
  
  pvVar1 = *(void **)(param_3 + (param_1 & 0xff) * 4);
  pvVar2 = *(void **)(param_3 + (param_2 & 0xff) * 4);
  uVar4 = FUN_00407188(pvVar2,pvVar2);
  iVar3 = FUN_00407188(pvVar1,(int)((ulonglong)uVar4 >> 0x20));
  return (int)uVar4 - iVar3;
}

