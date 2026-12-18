/* Ghidra pseudocode, not original source. Address: 0046942a */

void __thiscall FUN_0046942a(void *this,byte param_1)

{
  byte bVar1;
  undefined4 in_EAX;
  uint uVar2;
  undefined4 uVar3;
  HWND pHVar4;
  undefined4 extraout_EDX;
  tagRECT *ptVar5;
  CHAR *pCVar6;
  int nCmdShow;
  LPCSTR pCVar7;
  tagRECT local_90;
  int local_80 [5];
  undefined *local_6c [3];
  int local_60 [3];
  CHAR local_54 [32];
  uint local_34;
  int local_30 [6];
  void *local_18;
  int local_14 [3];
  undefined1 local_8;
  undefined3 uStack_7;
  
  uVar2 = FUN_004065f0(*(void **)((int)this + 0x20),CONCAT31((int3)((uint)in_EAX >> 8),param_1));
  local_18 = (void *)(uVar2 & 0xff);
  local_80[2] = 0x56f;
  local_80[3] = 0x572;
  local_80[4] = 0x575;
  local_30[0] = 0x570;
  local_30[1] = 0x573;
  local_14[0] = 0x58a;
  local_14[1] = 0x58c;
  local_80[0] = 0x58b;
  local_80[1] = 0x58d;
  local_60[0] = 0x579;
  local_60[1] = 0x578;
  local_60[2] = 0x57a;
  local_30[2] = 0x588;
  local_30[3] = 0x589;
  local_30[4] = 0x58e;
  local_30[5] = 0x58f;
  local_6c[0] = &DAT_00486cd0;
  local_6c[1] = &DAT_00486ce0;
  local_6c[2] = &DAT_00486cf0;
  local_8 = 1;
  local_34 = local_34 & 0xffffff00;
  if (param_1 < 2) {
    if ((void *)(uVar2 & 0xff) == (void *)0xff) {
      pCVar7 = &DAT_004b6914;
      pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_14[param_1]);
      SetWindowTextA(pHVar4,pCVar7);
      pCVar7 = &DAT_004b6918;
      pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_30[param_1]);
      SetWindowTextA(pHVar4,pCVar7);
      pCVar7 = &DAT_004b691c;
      pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_80[param_1]);
      SetWindowTextA(pHVar4,pCVar7);
      local_14[2] = 0;
      pCVar7 = &DAT_004b6920;
      pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_30[param_1 + 2]);
      SetWindowTextA(pHVar4,pCVar7);
    }
    else {
      uVar3 = FUN_004095e0(*(void **)((int)this + 0x20),(uint)param_1);
      local_8 = (undefined1)uVar3;
      uVar3 = FUN_00409680(*(void **)((int)this + 0x20),
                           CONCAT31((int3)((uint)extraout_EDX >> 8),param_1));
      local_34 = CONCAT31(local_34._1_3_,(char)uVar3);
      pCVar7 = &DAT_00486ac4;
      pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_14[param_1]);
      SetWindowTextA(pHVar4,pCVar7);
      pCVar7 = &DAT_0048e740;
      pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_30[param_1]);
      FUN_00461ddc(pHVar4,pCVar7);
      pCVar7 = &DAT_00486ad0;
      pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_80[param_1]);
      SetWindowTextA(pHVar4,pCVar7);
      FUN_00461448((void *)((int)this + (uint)param_1 * 0x20 + 0x30),local_34 & 0xff,100,0);
      ptVar5 = &local_90;
      pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_30[param_1 + 4]);
      FUN_00461b6a(pHVar4,ptVar5);
      InvalidateRect(*(HWND *)((int)this + 4),&local_90,0);
      UpdateWindow(*(HWND *)((int)this + 4));
      local_14[2] = 5;
      FUN_00462174(local_54,(int)local_18);
      pCVar6 = local_54;
      pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_30[param_1 + 2]);
      SetWindowTextA(pHVar4,pCVar6);
    }
    nCmdShow = local_14[2];
    pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_30[param_1 + 4]);
    ShowWindow(pHVar4,nCmdShow);
  }
  if (local_18 == (void *)0xff) {
    FUN_004633cf((void *)((int)this + (uint)param_1 * 0x14 + 0x90),0x68);
    pCVar7 = local_6c[param_1];
    pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_80[param_1 + 2]);
    FUN_00461ddc(pHVar4,pCVar7);
    pCVar7 = &DAT_004b6924;
    pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_60[param_1]);
    SetWindowTextA(pHVar4,pCVar7);
  }
  else {
    bVar1 = FUN_00472c70((int)(&DAT_004a1140 + (int)local_18 * 0x19));
    FUN_004633cf((void *)((int)this + (uint)param_1 * 0x14 + 0x90),(uint)bVar1);
    FUN_0045f710(&DAT_004a1140 + (int)local_18 * 0x19);
    pCVar7 = local_6c[param_1];
    pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_80[param_1 + 2]);
    FUN_00461ddc(pHVar4,pCVar7);
    FUN_00462005(local_18,local_54,(int)local_18,local_8);
    pCVar6 = local_54;
    pHVar4 = GetDlgItem(*(HWND *)((int)this + 4),local_60[param_1]);
    SetWindowTextA(pHVar4,pCVar6);
  }
  return;
}

