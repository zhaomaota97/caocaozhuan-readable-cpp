/* Ghidra pseudocode, not original source. Address: 00465a40 */

/* WARNING: Type propagation algorithm not settling */

void __fastcall FUN_00465a40(int *param_1)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  undefined2 *puVar5;
  undefined1 *puVar6;
  undefined3 extraout_var;
  uint uVar7;
  LPCSTR lpString;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  HWND pHVar11;
  byte bVar12;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined8 uVar13;
  HWND pHVar14;
  LONG LVar15;
  int iVar16;
  int iVar17;
  char cVar18;
  tagRECT *ptVar19;
  UINT UVar20;
  int local_168;
  undefined4 local_164;
  undefined2 local_158 [2];
  uint local_154 [4];
  undefined1 local_144;
  uint local_140;
  tagPOINT local_13c;
  int local_134;
  undefined4 local_130;
  uint local_12c;
  byte local_128;
  int aiStack_124 [68];
  tagRECT local_14;
  
  if ((char)param_1[5] == '\0') {
    local_154[1] = 0;
    local_154[2] = 1;
    local_154[3] = 2;
    local_144 = 3;
    FUN_00463cfb(param_1,3,(int)(local_154 + 1));
    FUN_004654e1(param_1);
  }
  else {
    SendMessageA((HWND)param_1[4],0x1009,0,0);
  }
  uVar1 = FUN_0041df70((int *)param_1[0x14]);
  local_12c = CONCAT31(local_12c._1_3_,uVar1);
  local_128 = 0;
  local_140 = local_140 & 0xffffff00;
  while ((local_140 & 0xff) < 0x44) {
    aiStack_124[local_140 & 0xff] = 0;
    local_140 = CONCAT31(local_140._1_3_,(char)local_140 + '\x01');
  }
  cVar18 = '3';
  iVar4 = FUN_0045f670((undefined4 *)param_1[0x14]);
  iVar4 = FUN_00407a09(&DAT_004a1b68 + iVar4 * 0x48,extraout_EDX,cVar18);
  if (iVar4 != 0) {
    puVar5 = (undefined2 *)FUN_00403360(param_1[0x14]);
    local_158[0] = *puVar5;
    puVar6 = (undefined1 *)FUN_0045f710(local_154);
    for (bVar12 = 0; bVar12 < 4; bVar12 = bVar12 + 1) {
      puVar6 = FUN_004359f5((undefined1 *)local_158,CONCAT31((int3)((uint)puVar6 >> 8),bVar12));
      puVar6 = FUN_004065a0(local_154,puVar6);
      if ((local_154[0] & 0xff) != 0xff) {
        bVar2 = FUN_00435884((byte *)local_154);
        puVar6 = (undefined1 *)CONCAT31(extraout_var,bVar2);
        if (bVar2 != 0xff) {
          local_140 = local_140 & 0xffffff00;
          while (puVar6 = (undefined1 *)(local_140 & 0xff), puVar6 < (undefined1 *)0x44) {
            uVar7 = FUN_0041df70((int *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
            uVar7 = FUN_00409580(&DAT_004af4c0 + (local_140 & 0xff) * 0x46,uVar7 & 0xff);
            if ((uVar7 & 0xff) != 0) {
              uVar7 = FUN_0041df70((int *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
              uVar7 = FUN_00409580(&DAT_004af4c0 + (local_140 & 0xff) * 0x46,uVar7 & 0xff);
              iVar4 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
              bVar3 = FUN_004065d0((int)(&DAT_004a1b68 + iVar4 * 0x48));
              if ((uVar7 & 0xff) <= (uint)bVar3) {
                aiStack_124[local_140 & 0xff] = 1;
              }
            }
            local_140 = CONCAT31(local_140._1_3_,(char)local_140 + '\x01');
          }
        }
      }
    }
  }
  local_140 = local_140 & 0xffffff00;
  while ((local_140 & 0xff) < 0x44) {
    uVar7 = FUN_00409580(&DAT_004af4c0 + (local_140 & 0xff) * 0x46,local_12c & 0xff);
    if ((uVar7 & 0xff) != 0) {
      uVar7 = FUN_00409580(&DAT_004af4c0 + (local_140 & 0xff) * 0x46,local_12c & 0xff);
      iVar4 = FUN_0045f670((undefined4 *)param_1[0x14]);
      bVar12 = FUN_004065d0((int)(&DAT_004a1b68 + iVar4 * 0x48));
      if ((uVar7 & 0xff) <= (uint)bVar12) {
        aiStack_124[local_140 & 0xff] = 1;
      }
    }
    if (aiStack_124[local_140 & 0xff] != 0) {
      uVar7 = (uint)local_128;
      local_128 = local_128 + 1;
      FUN_00463d83(param_1,uVar7,local_140 & 0xff);
    }
    local_140 = CONCAT31(local_140._1_3_,(char)local_140 + '\x01');
  }
  FUN_00464d2b(param_1,0,0);
  lpString = (LPCSTR)FUN_004430e0((int *)param_1[0x14]);
  SetDlgItemTextA((HWND)param_1[3],0x3ea,lpString);
  iVar4 = FUN_0045f670((undefined4 *)param_1[0x14]);
  uVar8 = FUN_0040724a(&DAT_004a1b68 + iVar4 * 0x48,extraout_EDX_00);
  uVar9 = FUN_00472840(param_1[0x14]);
  uVar10 = FUN_00472840(param_1[0x14]);
  FUN_00461448(param_1 + 0x15,uVar10,uVar9,uVar8);
  uVar13 = FUN_00465ff9(param_1[0x14],(HWND)param_1[3],(HWND)param_1[4]);
  local_168 = (int)uVar13;
  local_134 = local_168;
  local_164 = (undefined4)((ulonglong)uVar13 >> 0x20);
  local_130 = local_164;
  ptVar19 = &local_14;
  pHVar11 = GetDlgItem((HWND)param_1[3],0x5cd);
  GetWindowRect(pHVar11,ptVar19);
  local_13c.x = local_14.left;
  local_13c.y = local_14.top;
  ScreenToClient((HWND)param_1[3],&local_13c);
  UVar20 = 0xd;
  iVar17 = 0;
  iVar16 = 0;
  iVar4 = local_13c.x + local_134;
  pHVar14 = (HWND)0x0;
  LVar15 = local_13c.y;
  pHVar11 = GetDlgItem((HWND)param_1[3],0x5cd);
  SetWindowPos(pHVar11,pHVar14,iVar4,LVar15,iVar16,iVar17,UVar20);
  ptVar19 = &local_14;
  pHVar11 = GetDlgItem((HWND)param_1[3],0x564);
  GetWindowRect(pHVar11,ptVar19);
  local_13c.x = local_14.left;
  local_13c.y = local_14.top;
  ScreenToClient((HWND)param_1[3],&local_13c);
  UVar20 = 0xd;
  iVar17 = 0;
  iVar16 = 0;
  iVar4 = local_13c.x + local_134;
  pHVar14 = (HWND)0x0;
  LVar15 = local_13c.y;
  pHVar11 = GetDlgItem((HWND)param_1[3],0x564);
  SetWindowPos(pHVar11,pHVar14,iVar4,LVar15,iVar16,iVar17,UVar20);
  return;
}

