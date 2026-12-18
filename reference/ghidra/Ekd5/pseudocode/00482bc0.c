/* Ghidra pseudocode, not original source. Address: 00482bc0 */

SIZE_T __cdecl FUN_00482bc0(undefined *param_1)

{
  undefined *lpMem;
  byte *pbVar1;
  SIZE_T SVar2;
  undefined4 local_4;
  
  lpMem = param_1;
  pbVar1 = (byte *)FUN_00484140(param_1,&local_4,(uint *)&param_1);
  if (pbVar1 != (byte *)0x0) {
    return (uint)*pbVar1 << 4;
  }
  SVar2 = HeapSize(DAT_004bd764,0,lpMem);
  return SVar2;
}

