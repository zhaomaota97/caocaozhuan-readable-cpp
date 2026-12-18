/* Ghidra pseudocode, not original source. Address: 00480061 */

uint __cdecl FUN_00480061(undefined *param_1,char *param_2,uint param_3,int param_4,uint param_5)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint local_8;
  
  local_8 = 0;
  if ((param_5 == 0) || (uVar2 = FUN_0047fc5a(param_2), uVar2 < param_5)) {
    param_5 = FUN_0047fc5a(param_2);
  }
  param_4 = param_4 - param_5;
  if (param_4 < 0) {
    param_4 = 0;
  }
  if ((param_3 & 1) == 0) {
    iVar4 = param_4;
    if ((param_3 & 0x80) != 0) {
      iVar4 = param_4 / 2;
    }
    iVar3 = FUN_0047feb5(param_1,iVar4,(-((param_3 & 4) == 0) & 0xf0U) + 0x30);
    local_8 = iVar3 + param_5;
    if (0 < (int)param_5) {
      do {
        cVar1 = *param_2;
        param_2 = param_2 + 1;
        (*(code *)param_1)(cVar1);
        param_5 = param_5 - 1;
      } while (param_5 != 0);
    }
    if ((param_3 & 0x80) == 0) {
      return local_8;
    }
    param_4 = param_4 - iVar4;
  }
  else {
    uVar2 = param_5;
    if (0 < (int)param_5) {
      do {
        cVar1 = *param_2;
        param_2 = param_2 + 1;
        (*(code *)param_1)(cVar1);
        uVar2 = uVar2 - 1;
        local_8 = param_5;
      } while (uVar2 != 0);
    }
  }
  iVar4 = FUN_0047feb5(param_1,param_4,0x20);
  return local_8 + iVar4;
}

