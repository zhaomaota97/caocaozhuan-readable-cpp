/* Ghidra pseudocode, not original source. Address: 1000c3aa */


int __cdecl FUN_1000c3aa(char *param_1,int param_2,uint param_3,int *param_4)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  
  pcVar4 = param_1;
  do {
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  pcVar4 = pcVar4 + (1 - (int)(param_1 + 1));
  if ((char *)~param_3 < pcVar4) {
    iVar3 = 0xc;
  }
  else {
    pcVar5 = pcVar4 + param_3 + 1;
    pcVar2 = FUN_1000c020((uint)pcVar5,1);
    if (param_3 != 0) {
      iVar3 = FUN_10010c30(pcVar2,(int)pcVar5,param_2,param_3);
      if (iVar3 != 0) goto LAB_1000c44e;
    }
    iVar3 = FUN_10010c30(pcVar2 + param_3,(int)pcVar5 - param_3,(int)param_1,(int)pcVar4);
    if (iVar3 != 0) {
LAB_1000c44e:
                    /* WARNING: Subroutine does not return */
      __invoke_watson((wchar_t *)0x0,(wchar_t *)0x0,(wchar_t *)0x0,0,0);
    }
    iVar3 = expand_if_necessary(param_4);
    if (iVar3 == 0) {
      *(char **)param_4[1] = pcVar2;
      iVar3 = 0;
      param_4[1] = param_4[1] + 4;
    }
    else {
      FUN_1000a970(pcVar2);
    }
    FUN_1000a970((LPVOID)0x0);
  }
  return iVar3;
}

