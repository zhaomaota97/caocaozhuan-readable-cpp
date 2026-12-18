/* Ghidra pseudocode, not original source. Address: 00413b07 */

undefined4 __cdecl FUN_00413b07(void *param_1)

{
  char *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (char *)FUN_004183f7(param_1,5);
  if (pcVar1 == (char *)0x80000000) {
    uVar2 = 5;
  }
  else {
    FUN_0040bb48(pcVar1);
    uVar2 = 1;
  }
  return uVar2;
}

