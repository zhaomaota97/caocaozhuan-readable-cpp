/* Ghidra pseudocode, not original source. Address: 00477b62 */

void __thiscall FUN_00477b62(void *this,HWND param_1)

{
  byte bVar1;
  bool bVar2;
  undefined1 uVar3;
  HWND pHVar4;
  uint uVar5;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined1 *puVar6;
  byte *pbVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  HWND pHVar12;
  BOOL bSigned;
  tagRECT *ptVar13;
  UINT UVar14;
  uint local_214;
  CHAR local_200 [204];
  uint local_134;
  byte *local_130;
  tagRECT local_12c;
  uint local_11c;
  uint local_118;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485d4c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  pHVar4 = GetDlgItem(param_1,0x5a6);
  if (pHVar4 != (HWND)0x0) {
    SetDlgItemTextA(param_1,0x3f8,(&PTR_DAT_0048bea8)[*(byte *)((int)this + 0x2b)]);
    for (local_134 = 0; local_134 < 7; local_134 = local_134 + 1) {
      uVar5 = FUN_004095c0(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b,local_134 << 1);
      if ((uVar5 & 0xff) != 0) {
        SetDlgItemTextA(param_1,0x5a8,(&PTR_DAT_0048bc20)[local_134]);
        break;
      }
    }
    if (local_134 == 7) {
      SetDlgItemTextA(param_1,0x5a8,&DAT_0048ebcc);
    }
    for (local_134 = 7; local_134 < 9; local_134 = local_134 + 1) {
      uVar5 = FUN_004095c0(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b,local_134 << 1);
      if ((uVar5 & 0xff) != 0) {
        SetDlgItemTextA(param_1,0x5a7,(&PTR_DAT_0048bc20)[local_134]);
        break;
      }
    }
    if (local_134 == 9) {
      SetDlgItemTextA(param_1,0x5a7,&DAT_0048ebd0);
    }
    uVar5 = FUN_004095a0(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b,0);
    SetDlgItemTextA(param_1,0x474,(&PTR_DAT_0048be24)[uVar5 & 0xff]);
    uVar5 = FUN_004095a0(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b,2);
    SetDlgItemTextA(param_1,0x561,(&PTR_DAT_0048be24)[uVar5 & 0xff]);
    uVar5 = FUN_004095a0(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b,1);
    SetDlgItemTextA(param_1,0x3f1,(&PTR_DAT_0048be24)[uVar5 & 0xff]);
    uVar5 = FUN_004095a0(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b,3);
    SetDlgItemTextA(param_1,0x562,(&PTR_DAT_0048be24)[uVar5 & 0xff]);
    uVar5 = FUN_004095a0(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b,4);
    SetDlgItemTextA(param_1,0x563,(&PTR_DAT_0048be24)[uVar5 & 0xff]);
    bSigned = 0;
    bVar1 = FUN_0040b8b0(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b);
    SetDlgItemInt(param_1,0x564,(uint)bVar1,bSigned);
    FUN_0040bfc6(local_200,(uint)*(byte *)((int)this + 0x2b));
    SetDlgItemTextA(param_1,0x5a6,local_200);
    FUN_00409500(this);
    local_118 = FUN_00406947(this);
    local_118 = local_118 & 0xff;
    bVar1 = FUN_00477adc(this);
    if (local_118 < 0x22) {
      bVar2 = FUN_0040b922();
      if ((CONCAT31(extraout_var,bVar2) == 0) || (0x72 < bVar1)) {
        local_118 = local_118 * 3;
      }
      else {
        uVar5 = FUN_0043fc1a((uint)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
        if ((uVar5 & 0xff) < 3) {
          local_214 = FUN_0043fc1a((uint)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
          local_214 = local_214 & 0xff;
        }
        else {
          local_214 = 2;
        }
        local_118 = local_118 * 3 + local_214;
      }
    }
    else {
      local_118 = local_118 + 0x44;
    }
    FUN_004032b0(local_114);
    local_8 = 0;
    bVar2 = FUN_0040b922();
    if ((CONCAT31(extraout_var_00,bVar2) == 0) || (0x72 < bVar1)) {
      FUN_0041fb35(local_114,(uint *)s_UNIT_MOV_E5_0048bbe0);
      puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
      FUN_0041fc89(local_114,local_118,puVar6);
      local_130 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x9f00,0,4);
      FUN_004192c5(local_114);
    }
    else {
      local_130 = (byte *)FUN_0043e572((uint)bVar1);
    }
    FUN_0047cae3(2);
    FUN_0047d1ca(7);
    FUN_0047d1f1(4,0x12,0);
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x18dc0,0,4);
    FUN_0047e09b((byte *)0x0,(HGLOBAL)0x0,DAT_00486808,DAT_0048680c,pbVar7);
    FUN_0047e09b((byte *)0x0,(HGLOBAL)0x0,DAT_00486808,DAT_0048680c,local_130);
    pHVar4 = GetDlgItem(param_1,0x3fa);
    SetParent(DAT_004b5fd4,pHVar4);
    ptVar13 = &local_12c;
    pHVar4 = GetDlgItem(param_1,0x3fa);
    FUN_00461b6a(pHVar4,ptVar13);
    UVar14 = 0xc;
    iVar10 = DAT_0048680c + 2;
    iVar11 = DAT_00486808 + 2;
    iVar8 = ((local_12c.top + -2 + local_12c.bottom) - DAT_0048680c) / 2;
    iVar9 = (int)((local_12c.left + -2 + local_12c.right) - DAT_00486808) / 2;
    pHVar12 = (HWND)0x0;
    pHVar4 = GetDlgItem(param_1,0x3fa);
    SetWindowPos(pHVar4,pHVar12,iVar9,iVar8,iVar11,iVar10,UVar14);
    MoveWindow(DAT_004b5fd4,0,0,DAT_00486808,DAT_0048680c,0);
    ShowWindow(DAT_004b5fd4,5);
    uVar3 = FUN_0044f9a0((int)(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b));
    local_11c = CONCAT31(local_11c._1_3_,uVar3);
    FUN_0041fb35(local_114,(uint *)s_HITAREA_E5_0048bb40);
    FUN_0041fc89(local_114,local_11c & 0xff,&DAT_004b0a18);
    FUN_004192c5(local_114);
    ShowWindow(DAT_004b6010,0);
    FUN_0047cae3(0x11);
    FUN_0047d1ca(7);
    FUN_0047d1f1(0,0,0);
    FUN_0047e09b((byte *)0x0,(HGLOBAL)0x0,DAT_004868f8,DAT_004868fc,&DAT_004b0a18);
    ptVar13 = &local_12c;
    pHVar4 = GetDlgItem(param_1,0x5a9);
    FUN_00461b6a(pHVar4,ptVar13);
    UVar14 = 0xc;
    iVar11 = DAT_004868fc + 2;
    iVar8 = DAT_004868f8 + 2;
    iVar9 = ((local_12c.top + -2 + local_12c.bottom) - DAT_004868fc) / 2;
    iVar10 = (int)((local_12c.left + -2 + local_12c.right) - DAT_004868f8) / 2;
    pHVar12 = (HWND)0x0;
    pHVar4 = GetDlgItem(param_1,0x5a9);
    SetWindowPos(pHVar4,pHVar12,iVar10,iVar9,iVar8,iVar11,UVar14);
    pHVar4 = GetDlgItem(param_1,0x5a9);
    SetParent(DAT_004b6010,pHVar4);
    MoveWindow(DAT_004b6010,0,0,DAT_004868f8,DAT_004868fc,0);
    ShowWindow(DAT_004b6010,5);
    FUN_0047cae3(0);
    local_8 = 0xffffffff;
    FUN_004032d0(local_114);
  }
  ExceptionList = local_10;
  return;
}

