/* Ghidra pseudocode, not original source. Address: 0045c697 */

void __fastcall FUN_0045c697(int *param_1)

{
  ushort *this;
  byte bVar1;
  char cVar2;
  undefined1 *puVar3;
  int iVar4;
  byte *pbVar5;
  LPCSTR lpString;
  uint uVar6;
  UINT UVar7;
  undefined4 uVar8;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 extraout_EDX_06;
  undefined4 extraout_EDX_07;
  undefined4 extraout_EDX_08;
  undefined4 extraout_EDX_09;
  undefined4 extraout_EDX_10;
  undefined4 extraout_EDX_11;
  undefined4 extraout_EDX_12;
  undefined4 extraout_EDX_13;
  undefined4 uVar9;
  BOOL BVar10;
  undefined4 uVar11;
  
  if ((param_1[0x22] != 0) && ((char)param_1[2] != -1)) {
    this = *(ushort **)(*param_1 + (uint)*(byte *)(param_1 + 2) * 4);
    puVar3 = (undefined1 *)FUN_0047fa40(&DAT_004a1110,0,0,4);
    iVar4 = FUN_004075a7(this);
    FUN_0041fc89(&DAT_004ac538,iVar4,puVar3);
    FUN_0047cae3(0x10);
    FUN_0047d1ca(7);
    FUN_0047d1f1(4,0x12,0);
    pbVar5 = (byte *)FUN_0040e090(&DAT_004a1110);
    FUN_0047e09b((byte *)0x0,(HGLOBAL)0x0,DAT_004868e8,DAT_004868ec,pbVar5);
    FUN_0047cae3(0);
    lpString = (LPCSTR)FUN_00407757((int)this);
    SetDlgItemTextA((HWND)param_1[0x22],0x473,lpString);
    bVar1 = FUN_00406610((int)this);
    SetDlgItemTextA((HWND)param_1[0x22],0x475,(&PTR_DAT_0048bea8)[bVar1]);
    BVar10 = 0;
    bVar1 = FUN_004065d0((int)this);
    SetDlgItemInt((HWND)param_1[0x22],0x3f9,(uint)bVar1,BVar10);
    BVar10 = 0;
    uVar6 = FUN_0041de30(this,1);
    SetDlgItemInt((HWND)param_1[0x22],0x3fa,uVar6 & 0xff,BVar10);
    BVar10 = 0;
    uVar6 = FUN_0041deb0(this,1);
    SetDlgItemInt((HWND)param_1[0x22],0x561,uVar6 & 0xff,BVar10);
    BVar10 = 0;
    uVar6 = FUN_0041de70(this,1);
    SetDlgItemInt((HWND)param_1[0x22],0x3f1,uVar6 & 0xff,BVar10);
    BVar10 = 0;
    uVar6 = FUN_0041df30(this,1);
    SetDlgItemInt((HWND)param_1[0x22],0x562,uVar6 & 0xff,BVar10);
    BVar10 = 0;
    uVar6 = FUN_0041def0(this,1);
    SetDlgItemInt((HWND)param_1[0x22],0x563,uVar6 & 0xff,BVar10);
    BVar10 = 0;
    UVar7 = FUN_0040721b(this,extraout_EDX);
    SetDlgItemInt((HWND)param_1[0x22],0x3fe,UVar7,BVar10);
    uVar11 = 500;
    uVar9 = 0;
    uVar8 = FUN_0040721b(this,extraout_EDX_00);
    FUN_00461448(param_1 + 0x45,uVar8,uVar9,uVar11);
    BVar10 = 0;
    UVar7 = FUN_0040724a(this,extraout_EDX_01);
    SetDlgItemInt((HWND)param_1[0x22],0x3f3,UVar7,BVar10);
    uVar11 = 0xfa;
    uVar9 = 0;
    uVar8 = FUN_0040724a(this,extraout_EDX_02);
    FUN_00461448(param_1 + 0x4d,uVar8,uVar9,uVar11);
    cVar2 = FUN_00406650((int)this);
    if (cVar2 == -1) {
      SetDlgItemTextA((HWND)param_1[0x22],0x3f5,&DAT_00486ad4);
      FUN_00461448(param_1 + 0x55,100,0,100);
      uVar8 = extraout_EDX_03;
    }
    else {
      BVar10 = 0;
      bVar1 = FUN_00406650((int)this);
      SetDlgItemInt((HWND)param_1[0x22],0x3f5,(uint)bVar1,BVar10);
      uVar9 = 100;
      uVar8 = 0;
      bVar1 = FUN_00406650((int)this);
      FUN_00461448(param_1 + 0x55,(uint)bVar1,uVar8,uVar9);
      uVar8 = extraout_EDX_04;
    }
    BVar10 = 0;
    UVar7 = FUN_00407126(this,uVar8);
    SetDlgItemInt((HWND)param_1[0x22],0x3ee,UVar7,BVar10);
    uVar11 = 400;
    uVar9 = 0;
    uVar8 = FUN_00407126(this,extraout_EDX_05);
    FUN_00461448(param_1 + 0x5d,uVar8,uVar9,uVar11);
    BVar10 = 0;
    UVar7 = FUN_00407188(this,extraout_EDX_06);
    SetDlgItemInt((HWND)param_1[0x22],0x3ff,UVar7,BVar10);
    uVar11 = 400;
    uVar9 = 0;
    uVar8 = FUN_00407188(this,extraout_EDX_07);
    FUN_00461448(param_1 + 0x65,uVar8,uVar9,uVar11);
    BVar10 = 0;
    UVar7 = FUN_00407157(this,extraout_EDX_08);
    SetDlgItemInt((HWND)param_1[0x22],0x400,UVar7,BVar10);
    uVar11 = 400;
    uVar9 = 0;
    uVar8 = FUN_00407157(this,extraout_EDX_09);
    FUN_00461448(param_1 + 0x6d,uVar8,uVar9,uVar11);
    BVar10 = 0;
    UVar7 = FUN_004071b9(this,extraout_EDX_10);
    SetDlgItemInt((HWND)param_1[0x22],0x3f4,UVar7,BVar10);
    uVar11 = 400;
    uVar9 = 0;
    uVar8 = FUN_004071b9(this,extraout_EDX_11);
    FUN_00461448(param_1 + 0x75,uVar8,uVar9,uVar11);
    BVar10 = 0;
    UVar7 = FUN_004071ea(this,extraout_EDX_12);
    SetDlgItemInt((HWND)param_1[0x22],0x3ef,UVar7,BVar10);
    uVar11 = 400;
    uVar9 = 0;
    uVar8 = FUN_004071ea(this,extraout_EDX_13);
    FUN_00461448(param_1 + 0x7d,uVar8,uVar9,uVar11);
    BVar10 = 0;
    uVar6 = FUN_0040727b(this);
    SetDlgItemInt((HWND)param_1[0x22],0x3f0,uVar6 & 0xff,BVar10);
    FUN_0045d5a2((int)param_1);
  }
  return;
}

