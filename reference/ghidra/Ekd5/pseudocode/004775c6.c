/* Ghidra pseudocode, not original source. Address: 004775c6 */

void __cdecl FUN_004775c6(undefined4 param_1,HDC param_2,HWND param_3,byte param_4)

{
  int iVar1;
  DWORD DVar2;
  DWORD DVar3;
  byte bVar4;
  LONG *pLVar5;
  
  iVar1 = GetDlgCtrlID(param_3);
  bVar4 = 0;
  while ((bVar4 < 3 && (iVar1 != *(int *)(&DAT_00487618 + (uint)bVar4 * 4)))) {
    bVar4 = bVar4 + 1;
  }
  if ((bVar4 < 3) && (param_4 == bVar4)) {
    pLVar5 = (LONG *)0x0;
    iVar1 = 0;
    DVar2 = GetSysColor(0xe);
    DVar3 = GetSysColor(0xd);
    FUN_004715ba(param_2,param_3,DVar3,DVar2,iVar1,pLVar5);
  }
  else {
    FUN_0047158b(param_2,param_3,1,(LONG *)0x0);
    FUN_00477697(param_2,param_3,&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48);
  }
  return;
}

