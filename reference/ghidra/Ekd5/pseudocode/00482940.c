/* Ghidra pseudocode, not original source. Address: 00482940 */

void __cdecl FUN_00482940(undefined *param_1)

{
  undefined *lpMem;
  byte *pbVar1;
  int local_4;
  
  lpMem = param_1;
  if (param_1 != (undefined *)0x0) {
    pbVar1 = (byte *)FUN_00484140(param_1,&local_4,(uint *)&param_1);
    if (pbVar1 != (byte *)0x0) {
      FUN_004841a0(local_4,(int)param_1,pbVar1);
      return;
    }
    HeapFree(DAT_004bd764,0,lpMem);
  }
  return;
}

