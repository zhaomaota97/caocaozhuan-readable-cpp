/* Ghidra pseudocode, not original source. Address: 0040c843 */

void __thiscall FUN_0040c843(void *this,HWND param_1,void *param_2,byte param_3)

{
  bool bVar1;
  undefined1 uVar2;
  undefined3 extraout_var;
  HWND pHVar3;
  undefined3 extraout_var_00;
  uint uVar4;
  UINT uValue;
  uint uVar5;
  int iVar6;
  BOOL bSigned;
  BOOL local_e4;
  uint local_dc;
  int local_d8;
  CHAR local_d4 [204];
  uint local_8;
  
  FUN_0040bf56(local_d4,(int)param_2);
  SetDlgItemTextA(param_1,0x42e,local_d4);
  SetDlgItemTextA(param_1,0x3f9,&DAT_00492e28);
  SetDlgItemTextA(param_1,0x3f8,this);
  bVar1 = FUN_0040c74c((uint)this);
  if ((CONCAT31(extraout_var,bVar1) == 0) || (param_3 == 0xff)) {
    iVar6 = 0;
    pHVar3 = GetDlgItem(param_1,0x5ab);
    ShowWindow(pHVar3,iVar6);
    SetDlgItemTextA(param_1,0x5ac,&DAT_00492e2c);
  }
  else {
    iVar6 = 5;
    pHVar3 = GetDlgItem(param_1,0x5ab);
    ShowWindow(pHVar3,iVar6);
    SetDlgItemInt(param_1,0x5ac,(uint)param_3,0);
  }
  bVar1 = FUN_0040c74c((uint)this);
  if (CONCAT31(extraout_var_00,bVar1) == 0) {
    iVar6 = 0;
    pHVar3 = GetDlgItem(param_1,0x565);
    ShowWindow(pHVar3,iVar6);
    iVar6 = 0;
    pHVar3 = GetDlgItem(param_1,0x5ad);
    ShowWindow(pHVar3,iVar6);
  }
  uVar4 = FUN_0040c63a((int)this);
  SetDlgItemTextA(param_1,0x3ff,(&PTR_DAT_0048bc20)[uVar4 & 0xff]);
  if (*(char *)((int)this + 0x12) == -1) {
    SetDlgItemTextA(param_1,0x3fa,&DAT_0048b284);
  }
  else {
    bSigned = 0;
    uValue = FUN_0040e070((int)this);
    SetDlgItemInt(param_1,0x3fa,uValue,bSigned);
  }
  FUN_00462005(param_2,local_d4,(int)param_2,param_3);
  SetDlgItemTextA(param_1,0x401,local_d4);
  FUN_00462174(local_d4,(int)param_2);
  SetDlgItemTextA(param_1,0x5af,local_d4);
  local_dc = 0xff;
  uVar2 = FUN_0041ddf0((int)this);
  local_8 = CONCAT31(local_8._1_3_,uVar2);
  for (local_d8 = 0; local_d8 < 0x26; local_d8 = local_d8 + 1) {
    uVar4 = FUN_00406906((byte)local_d8);
    if (local_dc != (uVar4 & 0xff)) {
      uVar4 = FUN_00406906((byte)local_d8);
      local_dc = uVar4 & 0xff;
      if (*(byte *)((int)this + 0x11) < 0x12) {
        uVar5 = FUN_004095c0(&DAT_004abfa0 + local_d8 * 0x1b,(uint)*(byte *)((int)this + 0x11));
        uVar5 = uVar5 & 0xff;
        pHVar3 = GetDlgItem(param_1,(uVar4 & 0xff) + 0x5c0);
        EnableWindow(pHVar3,uVar5);
      }
      else if (*(byte *)((int)this + 0x11) < 0x3f) {
        if (((local_8 & 0xff) == (uVar4 & 0xff)) || ((local_8 & 0xff) == 0xff)) {
          local_e4 = 1;
        }
        else {
          local_e4 = 0;
        }
        pHVar3 = GetDlgItem(param_1,(uVar4 & 0xff) + 0x5c0);
        EnableWindow(pHVar3,local_e4);
      }
    }
  }
  return;
}

