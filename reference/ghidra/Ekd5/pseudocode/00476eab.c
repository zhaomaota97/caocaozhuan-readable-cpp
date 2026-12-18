/* Ghidra pseudocode, not original source. Address: 00476eab */

void __thiscall FUN_00476eab(void *this,HWND param_1)

{
  undefined1 uVar1;
  byte bVar2;
  HWND pHVar3;
  uint uVar4;
  void *this_00;
  void *this_01;
  RECT *pRVar6;
  LPCSTR pCVar7;
  HRGN pHVar8;
  BOOL BVar9;
  UINT UVar10;
  int iVar11;
  CHAR local_24 [32];
  undefined4 uVar5;
  
  pHVar3 = GetDlgItem(param_1,0x56f);
  if (pHVar3 != (HWND)0x0) {
    uVar4 = FUN_004065f0(this,0);
    if ((uVar4 & 0xff) == 0xff) {
      pCVar7 = &DAT_00486cd0;
      pHVar3 = GetDlgItem(param_1,0x56f);
      FUN_00461ddc(pHVar3,pCVar7);
      SetDlgItemTextA(param_1,0x570,&DAT_004b751c);
      SetDlgItemTextA(param_1,0x58a,&DAT_004b7520);
      SetDlgItemTextA(param_1,0x58b,&DAT_004b7524);
      iVar11 = 0;
      pHVar3 = GetDlgItem(param_1,0x58e);
      ShowWindow(pHVar3,iVar11);
      SetDlgItemTextA(param_1,0x579,&DAT_004b7528);
      FUN_004633cf(&DAT_004b6cd8,0x68);
    }
    else {
      uVar4 = FUN_004065f0(this,0);
      FUN_0045f710(&DAT_004a1140 + (uVar4 & 0xff) * 0x19);
      pCVar7 = &DAT_00486cd0;
      pHVar3 = GetDlgItem(param_1,0x56f);
      FUN_00461ddc(pHVar3,pCVar7);
      BVar9 = 0;
      uVar4 = FUN_004095e0(this,0);
      SetDlgItemInt(param_1,0x570,uVar4 & 0xff,BVar9);
      UVar10 = 1;
      pHVar8 = (HRGN)0x0;
      pRVar6 = (RECT *)0x0;
      pHVar3 = GetDlgItem(param_1,0x58e);
      RedrawWindow(pHVar3,pRVar6,pHVar8,UVar10);
      iVar11 = 5;
      pHVar3 = GetDlgItem(param_1,0x58e);
      ShowWindow(pHVar3,iVar11);
      uVar5 = FUN_004095e0(this,0);
      uVar1 = (undefined1)uVar5;
      uVar4 = FUN_004065f0(this,0);
      FUN_00462005(this_00,local_24,uVar4 & 0xff,uVar1);
      SetDlgItemTextA(param_1,0x579,local_24);
      uVar4 = FUN_004065f0(this,0);
      bVar2 = FUN_00472c70((int)(&DAT_004a1140 + (uVar4 & 0xff) * 0x19));
      FUN_004633cf(&DAT_004b6cd8,(uint)bVar2);
    }
    uVar4 = FUN_004065f0(this,1);
    if ((uVar4 & 0xff) == 0xff) {
      pCVar7 = &DAT_00486ce0;
      pHVar3 = GetDlgItem(param_1,0x572);
      FUN_00461ddc(pHVar3,pCVar7);
      SetDlgItemTextA(param_1,0x573,&DAT_004b752c);
      SetDlgItemTextA(param_1,0x58c,&DAT_004b7530);
      SetDlgItemTextA(param_1,0x58d,&DAT_004b7534);
      iVar11 = 0;
      pHVar3 = GetDlgItem(param_1,0x58f);
      ShowWindow(pHVar3,iVar11);
      SetDlgItemTextA(param_1,0x578,&DAT_004b7538);
      FUN_004633cf(&DAT_004b6a78,0x68);
    }
    else {
      uVar4 = FUN_004065f0(this,1);
      FUN_0045f710(&DAT_004a1140 + (uVar4 & 0xff) * 0x19);
      pCVar7 = &DAT_00486ce0;
      pHVar3 = GetDlgItem(param_1,0x572);
      FUN_00461ddc(pHVar3,pCVar7);
      BVar9 = 0;
      uVar4 = FUN_004095e0(this,1);
      SetDlgItemInt(param_1,0x573,uVar4 & 0xff,BVar9);
      UVar10 = 1;
      pHVar8 = (HRGN)0x0;
      pRVar6 = (RECT *)0x0;
      pHVar3 = GetDlgItem(param_1,0x58f);
      RedrawWindow(pHVar3,pRVar6,pHVar8,UVar10);
      iVar11 = 5;
      pHVar3 = GetDlgItem(param_1,0x58f);
      ShowWindow(pHVar3,iVar11);
      uVar5 = FUN_004095e0(this,1);
      uVar1 = (undefined1)uVar5;
      uVar4 = FUN_004065f0(this,1);
      FUN_00462005(this_01,local_24,uVar4 & 0xff,uVar1);
      SetDlgItemTextA(param_1,0x578,local_24);
      uVar4 = FUN_004065f0(this,1);
      bVar2 = FUN_00472c70((int)(&DAT_004a1140 + (uVar4 & 0xff) * 0x19));
      FUN_004633cf(&DAT_004b6a78,(uint)bVar2);
    }
    uVar4 = FUN_004065f0(this,2);
    if ((uVar4 & 0xff) == 0xff) {
      pCVar7 = &DAT_00486cf0;
      pHVar3 = GetDlgItem(param_1,0x575);
      FUN_00461ddc(pHVar3,pCVar7);
      SetDlgItemTextA(param_1,0x57a,&DAT_004b753c);
      FUN_004633cf(&DAT_004b74f0,0x68);
    }
    else {
      uVar4 = FUN_004065f0(this,2);
      FUN_0045f710(&DAT_004a1140 + (uVar4 & 0xff) * 0x19);
      pCVar7 = &DAT_00486cf0;
      pHVar3 = GetDlgItem(param_1,0x575);
      FUN_00461ddc(pHVar3,pCVar7);
      uVar5 = FUN_004095e0(this,2);
      uVar1 = (undefined1)uVar5;
      uVar4 = FUN_004065f0(this,2);
      FUN_00462005(local_24,local_24,uVar4 & 0xff,uVar1);
      SetDlgItemTextA(param_1,0x57a,local_24);
      uVar4 = FUN_004065f0(this,2);
      bVar2 = FUN_00472c70((int)(&DAT_004a1140 + (uVar4 & 0xff) * 0x19));
      FUN_004633cf(&DAT_004b74f0,(uint)bVar2);
    }
  }
  return;
}

