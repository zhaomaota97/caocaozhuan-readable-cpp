/* Ghidra pseudocode, not original source. Address: 00478688 */

void __thiscall FUN_00478688(void *this,HWND param_1)

{
  byte bVar1;
  ushort uVar2;
  HWND pHVar3;
  int iVar4;
  uint uVar5;
  undefined1 *puVar6;
  byte *pbVar7;
  undefined2 extraout_var;
  UINT uValue;
  BOOL BVar8;
  LPCSTR pCVar9;
  byte local_68 [100];
  
  if (DAT_004b7504 == 0) {
    BVar8 = 0;
    pHVar3 = GetDlgItem(param_1,0x403);
    EnableWindow(pHVar3,BVar8);
  }
  else {
    BVar8 = 1;
    pHVar3 = GetDlgItem(param_1,0x403);
    EnableWindow(pHVar3,BVar8);
  }
  iVar4 = FUN_0047fa89(DAT_004b7504,1,0x200);
  if (*(uint *)(&DAT_004b6cf0 + iVar4 * 4) < 0x200) {
    BVar8 = 1;
    pHVar3 = GetDlgItem(param_1,0x404);
    EnableWindow(pHVar3,BVar8);
  }
  else {
    BVar8 = 0;
    pHVar3 = GetDlgItem(param_1,0x404);
    EnableWindow(pHVar3,BVar8);
  }
  bVar1 = FUN_00477adc(this);
  pCVar9 = &DAT_004b7540;
  pHVar3 = GetDlgItem(param_1,0x3eb);
  SetWindowTextA(pHVar3,pCVar9);
  pCVar9 = (LPCSTR)FUN_00407757((int)this);
  pHVar3 = GetDlgItem(param_1,0x3ea);
  SetWindowTextA(pHVar3,pCVar9);
  if (bVar1 == 0xff) {
    iVar4 = 0;
    pHVar3 = GetDlgItem(param_1,0x3f7);
    ShowWindow(pHVar3,iVar4);
  }
  else {
    uVar5 = FUN_0043fc1a((uint)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
    switch(uVar5 & 0xff) {
    case 0:
      SetDlgItemTextA(param_1,0x3f7,&DAT_0048ebec);
      break;
    case 1:
      SetDlgItemTextA(param_1,0x3f7,&DAT_0048ebf8);
      break;
    case 2:
    case 3:
      SetDlgItemTextA(param_1,0x3f7,&DAT_0048ec04);
      break;
    default:
      SetDlgItemTextA(param_1,0x3f7,&DAT_004b7544);
    }
    iVar4 = 5;
    pHVar3 = GetDlgItem(param_1,0x3f7);
    ShowWindow(pHVar3,iVar4);
  }
  pCVar9 = (&PTR_DAT_0048bea8)[*(byte *)((int)this + 0x2b)];
  pHVar3 = GetDlgItem(param_1,0x3f8);
  SetWindowTextA(pHVar3,pCVar9);
  pCVar9 = (LPCSTR)FUN_004758d0((uint)*(byte *)((int)this + 0x2c),local_68,10);
  pHVar3 = GetDlgItem(param_1,0x3f9);
  SetWindowTextA(pHVar3,pCVar9);
  bVar1 = FUN_00477adc(this);
  pHVar3 = GetDlgItem(param_1,0x5a3);
  FUN_00478a0f(pHVar3,bVar1);
  puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004a1110,0,0,4);
  iVar4 = FUN_004075a7(this);
  FUN_0041fc89(&DAT_004ac538,iVar4,puVar6);
  FUN_0047cae3(1);
  FUN_0047d1ca(7);
  FUN_0047d1f1(4,0x12,0);
  pbVar7 = (byte *)FUN_0040e090(&DAT_004a1110);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x0,DAT_004867f8,DAT_004867fc,pbVar7);
  FUN_0047cae3(0);
  FUN_00460863();
  FUN_00476987(this,DAT_004b6ba8);
  FUN_00476eab(this,DAT_004b6bac);
  FUN_00478615(DAT_004b6bb0);
  FUN_004783c1(this,DAT_004b6bb4);
  FUN_00477b62(this,DAT_004b6bb8);
  uVar2 = FUN_00409500(this);
  if (CONCAT22(extraout_var,uVar2) == 0) {
    iVar4 = 5;
    pHVar3 = GetDlgItem(param_1,0x52b);
    ShowWindow(pHVar3,iVar4);
    iVar4 = 5;
    pHVar3 = GetDlgItem(param_1,0x432);
    ShowWindow(pHVar3,iVar4);
    BVar8 = 0;
    uValue = FUN_0040e1d0(0x4b0770);
    SetDlgItemInt(param_1,0x432,uValue,BVar8);
  }
  else {
    iVar4 = 0;
    pHVar3 = GetDlgItem(param_1,0x52b);
    ShowWindow(pHVar3,iVar4);
    iVar4 = 0;
    pHVar3 = GetDlgItem(param_1,0x432);
    ShowWindow(pHVar3,iVar4);
  }
  return;
}

