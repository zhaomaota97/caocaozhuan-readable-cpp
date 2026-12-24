/* Ghidra pseudocode, not original source. Address: 100019f0 */


undefined * __cdecl FUN_100019f0(char *param_1,char *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  char *pcVar6;
  char *pcVar7;
  
  pcVar6 = "KERNEL32.dll";
  cVar4 = *param_1;
  pcVar7 = param_1;
  if (cVar4 == '\0') {
LAB_10001a48:
    if (*pcVar7 != '\0') goto LAB_10001ac2;
  }
  else {
    do {
      cVar3 = *pcVar6;
      if (cVar3 == '\0') goto LAB_10001a48;
      cVar5 = *pcVar7;
      pcVar6 = pcVar6 + 1;
      pcVar7 = pcVar7 + 1;
      if ((byte)(cVar5 + 0xbfU) < 0x1a) {
        cVar5 = cVar5 + ' ';
      }
      if ((byte)(cVar3 + 0xbfU) < 0x1a) {
        cVar3 = cVar3 + ' ';
      }
      if (cVar5 != cVar3) {
        pcVar7 = "USER32.dll";
        goto LAB_10001ad0;
      }
    } while (*pcVar7 != '\0');
  }
  if (*pcVar6 != '\0') goto LAB_10001ac2;
  pcVar6 = "GetTickCount";
  pcVar7 = param_2;
  if (*param_2 == '\0') {
LAB_10001a8c:
    if (*pcVar7 == '\0') goto LAB_10001a91;
  }
  else {
    do {
      cVar3 = *pcVar6;
      if (cVar3 == '\0') goto LAB_10001a8c;
      cVar5 = *pcVar7;
      pcVar6 = pcVar6 + 1;
      pcVar7 = pcVar7 + 1;
      if ((byte)(cVar5 + 0xbfU) < 0x1a) {
        cVar5 = cVar5 + ' ';
      }
      if ((byte)(cVar3 + 0xbfU) < 0x1a) {
        cVar3 = cVar3 + ' ';
      }
      if (cVar5 != cVar3) goto LAB_10001aa0;
    } while (*pcVar7 != '\0');
LAB_10001a91:
    if (*pcVar6 == '\0') {
      return &LAB_10001480;
    }
  }
LAB_10001aa0:
  uVar1 = FUN_10001000(param_2,"Sleep");
  if ((char)uVar1 != '\0') {
    return FUN_10001960;
  }
LAB_10001ac2:
  pcVar7 = "USER32.dll";
  if (cVar4 == '\0') {
LAB_10001afb:
    if (*param_1 != '\0') {
      return (undefined *)0x0;
    }
  }
  else {
LAB_10001ad0:
    do {
      cVar4 = *pcVar7;
      if (cVar4 == '\0') goto LAB_10001afb;
      cVar3 = *param_1;
      pcVar7 = pcVar7 + 1;
      param_1 = param_1 + 1;
      if ((byte)(cVar3 + 0xbfU) < 0x1a) {
        cVar3 = cVar3 + ' ';
      }
      if ((byte)(cVar4 + 0xbfU) < 0x1a) {
        cVar4 = cVar4 + ' ';
      }
      if (cVar3 != cVar4) {
        return (undefined *)0x0;
      }
    } while (*param_1 != '\0');
  }
  if (*pcVar7 != '\0') {
    return (undefined *)0x0;
  }
  uVar1 = FUN_10001000(param_2,"SetTimer");
  if ((char)uVar1 != '\0') {
    return FUN_10001840;
  }
  uVar2 = FUN_10001000(param_2,"KillTimer");
  return (undefined *)(-(uint)((uVar2 & 0xff) != 0) & 0x100014d0);
}

