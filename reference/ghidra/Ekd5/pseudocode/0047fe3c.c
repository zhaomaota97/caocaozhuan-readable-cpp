/* Ghidra pseudocode, not original source. Address: 0047fe3c */

int __cdecl FUN_0047fe3c(undefined *param_1,char *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  
  iVar2 = param_3;
  if (0 < param_3) {
    do {
      (*(code *)param_1)(0x30);
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  cVar1 = *param_2;
  while (cVar1 != '\0') {
    cVar1 = *param_2;
    param_2 = param_2 + 1;
    param_3 = param_3 + 1;
    (*(code *)param_1)(cVar1);
    cVar1 = *param_2;
  }
  return param_3;
}

