/* Ghidra pseudocode, not original source. Address: 00413c0e */

undefined4 __cdecl FUN_00413c0e(void *param_1)

{
  bool bVar1;
  char *pcVar2;
  undefined4 uVar3;
  undefined3 extraout_var;
  
  pcVar2 = (char *)FUN_004183f7(param_1,5);
  if (pcVar2 == (char *)0x80000000) {
    uVar3 = 5;
  }
  else {
    bVar1 = FUN_0040b922();
    if (CONCAT31(extraout_var,bVar1) == 0) {
      uVar3 = 1;
    }
    else {
      FUN_0044bd27(&DAT_004b3d08,pcVar2);
      uVar3 = 1;
    }
  }
  return uVar3;
}

