/* Ghidra pseudocode, not original source. Address: 00453ee3 */

undefined * __fastcall FUN_00453ee3(int param_1)

{
  int iVar1;
  int iVar2;
  char local_8;
  undefined1 local_7;
  
  if ((DAT_004b5de0 & 1) == 0) {
    DAT_004b5de0 = DAT_004b5de0 | 1;
    FUN_0045f710(&DAT_004b5ddc);
    FUN_00481100(0x453ffe);
  }
  FUN_0045f710(&local_8);
  iVar2 = *(int *)(param_1 + 0x1b70);
  iVar1 = *(int *)(param_1 + 0x1b74);
  if ((((iVar2 < *(int *)(param_1 + 0x3c)) || (iVar1 < *(int *)(param_1 + 0x40))) ||
      (*(int *)(param_1 + 0x3c) + *(int *)(param_1 + 0x14) <= iVar2)) ||
     (*(int *)(param_1 + 0x40) + *(int *)(param_1 + 0x18) <= iVar1)) {
    local_8 = -1;
    local_7 = 0xff;
  }
  else {
    iVar2 = iVar2 - *(int *)(param_1 + 0x3c);
    iVar2 = iVar2 + (iVar2 >> 0x1f & 0xfU);
    local_8 = (char)(CONCAT44(iVar2 >> 0x1f,iVar2 >> 4) / 3);
    iVar1 = iVar1 - *(int *)(param_1 + 0x40);
    iVar1 = iVar1 + (iVar1 >> 0x1f & 0xfU);
    local_7 = (undefined1)(CONCAT44(iVar1 >> 0x1f,iVar1 >> 4) / 3);
  }
  if (*(char *)(param_1 + 0x54) == -1) {
    DAT_004b5ddc = 0xff;
  }
  iVar2 = FUN_0043b420(&DAT_004b5ddc,&local_8);
  if (iVar2 == 0) {
    FUN_004065a0(&DAT_004b5ddc,&local_8);
  }
  return &DAT_004b5ddc;
}

