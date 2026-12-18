/* Ghidra pseudocode, not original source. Address: 0047fdff */

undefined4 __cdecl FUN_0047fdff(undefined4 *param_1)

{
  char cVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  cVar1 = *(char *)*param_1;
  if (cVar1 == 'F') {
    uVar2 = 2;
  }
  else if (cVar1 == 'N') {
    uVar2 = 3;
  }
  else if (cVar1 != 'h') {
    if (cVar1 != 'l') {
      return 0;
    }
    uVar2 = 1;
  }
  *param_1 = (char *)*param_1 + 1;
  return uVar2;
}

