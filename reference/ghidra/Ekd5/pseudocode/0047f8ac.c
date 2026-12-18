/* Ghidra pseudocode, not original source. Address: 0047f8ac */

void __cdecl FUN_0047f8ac(uint param_1,int param_2,char *param_3,char *param_4)

{
  byte *pbVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  uVar3 = param_1 & 1;
  iVar5 = (int)param_1 >> 1;
  if (0 < param_2) {
    param_1 = param_2;
    do {
      if ((iVar5 != 0) && (iVar4 = iVar5, 0 < iVar5)) {
        do {
          cVar2 = *param_3;
          pbVar1 = (byte *)(param_3 + 1);
          param_3 = param_3 + 2;
          *param_4 = (*pbVar1 & 0xf) + cVar2 * '\x10';
          param_4 = param_4 + 1;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      if (uVar3 != 0) {
        cVar2 = *param_3;
        param_3 = param_3 + 1;
        *param_4 = cVar2 << 4;
        param_4 = param_4 + 1;
      }
      param_1 = param_1 - 1;
    } while (param_1 != 0);
  }
  return;
}

