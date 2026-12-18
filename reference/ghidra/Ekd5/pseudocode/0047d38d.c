/* Ghidra pseudocode, not original source. Address: 0047d38d */

void __cdecl FUN_0047d38d(undefined4 param_1,int param_2,byte *param_3)

{
  char *pcVar1;
  int iVar2;
  
  DAT_004bd760 = param_2;
  if ((&DAT_004b88b8)[DAT_004bd044] != 7) {
    iVar2 = param_2 << 2;
    pcVar1 = &DAT_004bd060;
    if (0 < iVar2) {
      do {
        *pcVar1 = (*param_3 >> 4) + 0x10;
        pcVar1[1] = (*param_3 & 0xf) + 0x10;
        pcVar1 = pcVar1 + 2;
        param_3 = param_3 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
    return;
  }
  FUN_004807f0((undefined4 *)&DAT_004bd060,(undefined4 *)param_3,param_2 << 3);
  return;
}

