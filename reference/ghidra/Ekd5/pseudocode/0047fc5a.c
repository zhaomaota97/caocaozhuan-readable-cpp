/* Ghidra pseudocode, not original source. Address: 0047fc5a */

int __cdecl FUN_0047fc5a(char *param_1)

{
  char cVar1;
  int iVar2;
  
  if (param_1 == (char *)0x0) {
    iVar2 = 0;
  }
  else {
    iVar2 = 0;
    cVar1 = *param_1;
    while (cVar1 != '\0') {
      param_1 = param_1 + 1;
      iVar2 = iVar2 + 1;
      cVar1 = *param_1;
    }
  }
  return iVar2;
}

