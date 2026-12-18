/* Ghidra pseudocode, not original source. Address: 00472000 */

undefined4 __cdecl FUN_00472000(int *param_1,COLORREF param_2,int param_3,LONG *param_4)

{
  bool bVar1;
  int iVar2;
  LRESULT LVar3;
  BOOL BVar4;
  undefined3 extraout_var;
  DWORD DVar5;
  undefined4 uVar6;
  tagSIZE *psizl;
  uint uVar7;
  int local_80;
  undefined4 local_74 [2];
  int local_6c;
  tagRECT local_68;
  tagSIZE local_58;
  undefined1 local_50 [4];
  int local_4c;
  int local_44;
  int local_40;
  HBRUSH local_3c;
  undefined4 local_38 [3];
  char *local_2c;
  undefined4 local_28;
  int local_24;
  char local_1c [16];
  UINT local_c;
  DWORD local_8;
  
  local_8 = GetSysColor(8);
  if (*param_1 == 0x65) {
    local_c = 0;
    _memset(local_1c,0,0x10);
    local_c = 0x25;
    iVar2 = FUN_004710c8((HDC)param_1[6],(HWND)param_1[5],param_2,param_1 + 7,param_3,param_4);
    if (iVar2 == 0) {
      local_3c = CreateSolidBrush(param_2);
      FillRect((HDC)param_1[6],(RECT *)(param_1 + 7),local_3c);
      DeleteObject(local_3c);
    }
    local_38[0] = 3;
    local_2c = local_1c;
    local_28 = 0x10;
    LVar3 = SendMessageA((HWND)param_1[5],0x1305,param_1[2],(LPARAM)local_38);
    if (LVar3 != 0) {
      psizl = &local_58;
      iVar2 = FUN_0047fc5a(local_1c);
      GetTextExtentPoint32A((HDC)param_1[6],local_1c,iVar2,psizl);
      if (local_58.cy < 0x11) {
        local_80 = 0x10;
      }
      else {
        local_80 = local_58.cy;
      }
      local_6c = local_80 + 2;
      local_40 = local_58.cx + 0x12 + (local_6c - local_58.cy) / 2;
      SendMessageA((HWND)param_1[5],0x130a,0,(LPARAM)local_50);
      local_68.left = ((param_1[7] + param_1[9]) - local_40) / 2;
      local_68.top = param_1[8] + (((local_44 - local_4c) - local_6c) + 1) / 2;
      local_68.right = (param_1[7] + param_1[9] + 1 + local_40) / 2;
      local_68.bottom = param_1[8] + local_6c + ((local_44 - local_4c) - local_6c) / 2;
      if (-1 < local_24) {
        LVar3 = SendMessageA((HWND)param_1[5],0x1302,0,0);
        FUN_0040b73e(local_74,LVar3,local_24);
        uVar7 = 1;
        BVar4 = IsWindowEnabled((HWND)param_1[5]);
        FUN_00472403((HDC)param_1[6],local_74,&local_68.left,BVar4,uVar7);
        local_c = 0x26;
      }
      bVar1 = FUN_0040b0b8((int *)&DAT_00492e20);
      if (CONCAT31(extraout_var,bVar1) == 0) {
        DVar5 = GetSysColor(0x10);
        FUN_00471411((HDC)param_1[6],local_1c,-1,local_c,local_8,&local_68,(LPDRAWTEXTPARAMS)0x0,
                     (uint)(local_8 == DVar5));
      }
      else {
        FUN_00471411((HDC)param_1[6],local_1c,-1,local_c,local_8,&local_68,(LPDRAWTEXTPARAMS)0x0,1);
      }
    }
    uVar6 = 1;
  }
  else {
    uVar6 = 0;
  }
  return uVar6;
}

