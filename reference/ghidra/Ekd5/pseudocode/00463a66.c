/* Ghidra pseudocode, not original source. Address: 00463a66 */

undefined4 __thiscall FUN_00463a66(void *this,int *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  DWORD DVar2;
  undefined4 uVar3;
  LPRECT ptVar4;
  tagDRAWTEXTPARAMS *ptVar5;
  int iVar6;
  undefined4 local_60 [2];
  CHAR *local_58;
  undefined4 local_50;
  uint local_4c;
  tagDRAWTEXTPARAMS local_3c;
  CHAR local_28 [32];
  UINT local_8;
  
  if (*param_1 == 100) {
    local_60[0] = 6;
    local_58 = local_28;
    local_50 = 0x20;
    SendMessageA(*(HWND *)((int)this + 8),0x1203,param_1[2],(LPARAM)local_60);
    local_4c = local_4c & 3;
    if (local_4c == 0) {
      local_8 = 0x18124;
    }
    else if (local_4c == 1) {
      local_8 = 0x18126;
    }
    else if (local_4c == 2) {
      local_8 = 0x18125;
    }
    else {
      local_8 = 0x18124;
    }
    local_3c.cbSize = 0x14;
    local_3c.iTabLength = 1;
    local_3c.iLeftMargin = 5;
    local_3c.iRightMargin = 5;
    FUN_0047109e((HDC)param_1[6],*(HWND *)((int)this + 8),param_1 + 7,1,(LONG *)0x0);
    bVar1 = FUN_0040b0b8((int *)&DAT_00492e20);
    if (CONCAT31(extraout_var,bVar1) == 0) {
      iVar6 = 0;
      ptVar5 = &local_3c;
      ptVar4 = (LPRECT)(param_1 + 7);
      DVar2 = GetSysColor(8);
      FUN_00471411((HDC)param_1[6],local_58,-1,local_8,DVar2,ptVar4,ptVar5,iVar6);
    }
    else {
      iVar6 = 1;
      ptVar5 = &local_3c;
      ptVar4 = (LPRECT)(param_1 + 7);
      DVar2 = GetSysColor(8);
      FUN_00471411((HDC)param_1[6],local_58,-1,local_8,DVar2,ptVar4,ptVar5,iVar6);
    }
    uVar3 = 1;
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}

