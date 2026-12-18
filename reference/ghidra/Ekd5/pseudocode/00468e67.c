/* Ghidra pseudocode, not original source. Address: 00468e67 */

BOOL __cdecl FUN_00468e67(HWND param_1,byte *param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  BOOL BVar4;
  byte local_44 [64];
  
  iVar1 = FUN_0047fc5a((char *)param_2);
  iVar2 = GetWindowTextA(param_1,(LPSTR)local_44,0x40);
  if ((iVar2 == iVar1) && (uVar3 = FUN_0047fcc3(param_2,local_44), uVar3 == 0)) {
    return 1;
  }
  BVar4 = SetWindowTextA(param_1,(LPCSTR)param_2);
  return BVar4;
}

