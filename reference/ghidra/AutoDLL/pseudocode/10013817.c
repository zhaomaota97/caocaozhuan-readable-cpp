/* Ghidra pseudocode, not original source. Address: 10013817 */


undefined4 __cdecl FUN_10013817(uint param_1,int param_2)

{
  int iVar1;
  int iVar2;
  HANDLE hObject;
  BOOL BVar3;
  undefined4 uVar4;
  DWORD DVar5;
  
  iVar1 = FUN_1001077b(param_1);
  if (iVar1 != -1) {
    if (((param_1 == 1) && ((*(byte *)(DAT_1001f460 + 0x98) & 1) != 0)) ||
       ((param_1 == 2 && ((*(byte *)(DAT_1001f460 + 0x60) & 1) != 0)))) {
      iVar1 = FUN_1001077b(2);
      iVar2 = FUN_1001077b(1);
      if (iVar2 == iVar1) goto LAB_1001382d;
    }
    hObject = (HANDLE)FUN_1001077b(param_1);
    BVar3 = CloseHandle(hObject);
    if (BVar3 == 0) {
      DVar5 = GetLastError();
      goto LAB_1001387f;
    }
  }
LAB_1001382d:
  DVar5 = 0;
LAB_1001387f:
  FUN_100106ea(param_1);
  *(undefined1 *)((&DAT_1001f460)[(int)param_1 >> 6] + 0x28 + (param_1 & 0x3f) * 0x38) = 0;
  if (DVar5 == 0) {
    uVar4 = 0;
  }
  else {
    FUN_1000a922(DVar5,param_2);
    uVar4 = 0xffffffff;
  }
  return uVar4;
}

