/* Ghidra pseudocode, not original source. Address: 100112b8 */


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

DWORD * __cdecl FUN_100112b8(DWORD *param_1,uint param_2,uint *param_3,int param_4,int *param_5)

{
  undefined1 *puVar1;
  byte bVar2;
  ushort uVar3;
  byte *pbVar4;
  byte *pbVar5;
  BOOL BVar6;
  DWORD DVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint *puVar11;
  uint uVar12;
  undefined8 local_80;
  int local_78;
  UINT local_74;
  uint *local_70;
  HANDLE local_6c;
  uint *local_68;
  uint *local_64;
  undefined2 local_60 [2];
  undefined8 local_5c;
  uint *local_54;
  int local_50;
  uint local_4c;
  int local_48;
  undefined4 local_44;
  int *local_40;
  uint *local_3c;
  void *local_38;
  char local_31;
  uint *local_30;
  CHAR local_2c [8];
  undefined1 local_24;
  undefined1 local_23;
  uint local_1c [3];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
  uStack_8 = 0xffffffff;
  puStack_c = &LAB_10015c96;
  local_10 = ExceptionList;
  local_1c[2] = DAT_1001e040 ^ (uint)&stack0xfffffffc;
  ExceptionList = &local_10;
  local_50 = (param_2 & 0x3f) * 0x38;
  local_48 = (int)param_2 >> 6;
  local_68 = param_3;
  local_40 = param_5;
  local_6c = *(HANDLE *)(local_50 + 0x18 + (&DAT_1001f460)[local_48]);
  local_54 = (uint *)(param_4 + (int)param_3);
  local_74 = GetConsoleOutputCP();
  if ((char)param_5[5] == '\0') {
    FUN_10008610(param_5);
  }
  local_78 = *(int *)(param_5[3] + 8);
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  local_30 = local_68;
  if (local_54 <= local_68) {
    ExceptionList = local_10;
    return param_1;
  }
  local_5c = (ulonglong)(uint)local_5c;
  iVar9 = local_50;
  do {
    iVar10 = 0;
    local_31 = (char)*local_30;
    local_44 = 0;
    local_38 = (void *)0x1;
    if (local_78 == 0xfde9) {
      pbVar4 = (byte *)((&DAT_1001f460)[local_48] + 0x2e + iVar9);
      local_5c = CONCAT44(pbVar4,(uint)local_5c);
      pbVar5 = pbVar4;
      local_38 = (void *)iVar10;
      do {
        if (*pbVar5 == 0) break;
        local_38 = (void *)((int)local_38 + 1);
        pbVar5 = pbVar5 + 1;
      } while ((int)local_38 < 5);
      iVar9 = (int)local_54 - (int)local_30;
      if ((int)local_38 < 1) {
        local_4c = (int)(char)(&DAT_1001e7e0)[(byte)*local_30] + 1;
        if (iVar9 < (int)local_4c) {
          if (0 < iVar9) {
            do {
              *(undefined1 *)((&DAT_1001f460)[local_48] + local_50 + 0x2e + iVar10) =
                   *(undefined1 *)(iVar10 + (int)local_30);
              iVar10 = iVar10 + 1;
            } while (iVar10 < iVar9);
          }
          goto LAB_10011613;
        }
        local_5c = 0;
        local_38 = (void *)((local_4c == 4) + 1);
        local_3c = local_30;
        iVar10 = FUN_1000babd(local_38,(ushort *)&local_44,&local_3c,(uint)local_38,
                              (uint *)&local_5c,(int)local_40);
        iVar9 = local_50;
      }
      else {
        local_3c = (uint *)((int)(char)(&DAT_1001e7e0)[*pbVar4] + 1);
        local_4c = (int)local_3c - (int)local_38;
        if (iVar9 < (int)local_4c) {
          if (0 < iVar9) {
            do {
              puVar1 = (undefined1 *)(iVar10 + (int)local_30);
              iVar8 = (&DAT_1001f460)[local_48] + local_50 + iVar10;
              iVar10 = iVar10 + 1;
              *(undefined1 *)(iVar8 + 0x2e + (int)local_38) = *puVar1;
            } while (iVar10 < iVar9);
          }
LAB_10011613:
          param_1[1] = param_1[1] + iVar9;
          ExceptionList = local_10;
          return param_1;
        }
        do {
          *(byte *)((int)local_1c + iVar10) = *pbVar4;
          iVar10 = iVar10 + 1;
          pbVar4 = pbVar4 + 1;
        } while (iVar10 < (int)local_38);
        if (0 < (int)local_4c) {
          FUN_10005bb0((uint *)((int)local_1c + (int)local_38),local_30,local_4c);
        }
        iVar9 = local_50;
        iVar10 = 0;
        do {
          *(undefined1 *)((&DAT_1001f460)[local_48] + local_50 + 0x2e + iVar10) = 0;
          iVar10 = iVar10 + 1;
        } while (iVar10 < (int)local_38);
        local_70 = local_1c;
        local_80 = 0;
        local_38 = (void *)((local_3c == (uint *)0x4) + 1);
        iVar10 = FUN_1000babd(&local_80,(ushort *)&local_44,&local_70,(uint)local_38,
                              (uint *)&local_80,(int)local_40);
      }
      if (iVar10 == -1) {
        ExceptionList = local_10;
        return param_1;
      }
      local_30 = (uint *)((int)local_30 + (local_4c - 1));
    }
    else {
      local_4c = (&DAT_1001f460)[local_48];
      bVar2 = *(byte *)(local_4c + 0x2d + iVar9);
      if ((bVar2 & 4) == 0) {
        if (*(short *)(*(int *)local_40[3] + (uint)(byte)*local_30 * 2) < 0) {
          local_3c = (uint *)((int)local_30 + 1);
          if (local_54 <= local_3c) {
            *(char *)(local_4c + 0x2e + iVar9) = (char)*local_30;
            pbVar5 = (byte *)((&DAT_1001f460)[local_48] + 0x2d + iVar9);
            *pbVar5 = *pbVar5 | 4;
            param_1[1] = local_5c._4_4_ + 1;
            ExceptionList = local_10;
            return param_1;
          }
          uVar12 = FUN_1000b724((LPWSTR)&local_44,(byte *)local_30,2,local_40);
          local_30 = local_3c;
          if (uVar12 == 0xffffffff) {
            ExceptionList = local_10;
            return param_1;
          }
          goto LAB_1001153a;
        }
        uVar12 = 1;
        puVar11 = local_30;
      }
      else {
        uVar3 = CONCAT11(bVar2,*(undefined1 *)(local_4c + 0x2e + iVar9)) & 0xfbff;
        local_24 = (undefined1)uVar3;
        local_23 = (undefined1)*local_30;
        *(char *)(local_4c + 0x2d + iVar9) = (char)(uVar3 >> 8);
        uVar12 = 2;
        puVar11 = (uint *)&local_24;
      }
      uVar12 = FUN_1000b724((LPWSTR)&local_44,(byte *)puVar11,uVar12,local_40);
      if (uVar12 == 0xffffffff) {
        ExceptionList = local_10;
        return param_1;
      }
    }
LAB_1001153a:
    local_30 = (uint *)((int)local_30 + 1);
    local_3c = (uint *)FUN_1000d485(local_74,0,(LPCWSTR)&local_44,(int)local_38,local_2c,5,
                                    (LPCSTR)0x0,(LPBOOL)0x0);
    if (local_3c == (uint *)0x0) {
      ExceptionList = local_10;
      return param_1;
    }
    BVar6 = WriteFile(local_6c,local_2c,(DWORD)local_3c,(LPDWORD)&local_64,(LPOVERLAPPED)0x0);
    if (BVar6 == 0) {
LAB_1001165a:
      DVar7 = GetLastError();
      *param_1 = DVar7;
      ExceptionList = local_10;
      return param_1;
    }
    DVar7 = (param_1[2] - (int)local_68) + (int)local_30;
    local_5c = CONCAT44(DVar7,(uint)local_5c);
    param_1[1] = DVar7;
    if (local_64 < local_3c) {
      ExceptionList = local_10;
      return param_1;
    }
    if (local_31 == '\n') {
      local_60[0] = 0xd;
      BVar6 = WriteFile(local_6c,local_60,1,(LPDWORD)&local_64,(LPOVERLAPPED)0x0);
      if (BVar6 == 0) goto LAB_1001165a;
      if (local_64 == (uint *)0x0) {
        ExceptionList = local_10;
        return param_1;
      }
      param_1[2] = param_1[2] + 1;
      param_1[1] = param_1[1] + 1;
      local_5c = CONCAT44(param_1[1],(uint)local_5c);
    }
    if (local_54 <= local_30) {
      ExceptionList = local_10;
      return param_1;
    }
  } while( true );
}

