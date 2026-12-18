/* Ghidra pseudocode, not original source. Address: 004783c1 */

void __thiscall FUN_004783c1(void *this,HWND param_1)

{
  bool bVar1;
  ushort uVar2;
  HWND pHVar3;
  uint uVar4;
  undefined2 extraout_var_00;
  undefined3 extraout_var;
  BOOL BVar5;
  CHAR local_d0 [204];
  
  pHVar3 = GetDlgItem(param_1,0x5a6);
  if (pHVar3 != (HWND)0x0) {
    BVar5 = 0;
    uVar4 = FUN_0041de30(this,1);
    SetDlgItemInt(param_1,0x3fa,uVar4 & 0xff,BVar5);
    BVar5 = 0;
    uVar4 = FUN_0041deb0(this,1);
    SetDlgItemInt(param_1,0x561,uVar4 & 0xff,BVar5);
    BVar5 = 0;
    uVar4 = FUN_0041de70(this,1);
    SetDlgItemInt(param_1,0x3f1,uVar4 & 0xff,BVar5);
    BVar5 = 0;
    uVar4 = FUN_0041df30(this,1);
    SetDlgItemInt(param_1,0x562,uVar4 & 0xff,BVar5);
    BVar5 = 0;
    uVar4 = FUN_0041def0(this,1);
    SetDlgItemInt(param_1,0x563,uVar4 & 0xff,BVar5);
    uVar2 = FUN_00409500(this);
    uVar4 = CONCAT22(extraout_var_00,uVar2);
    if (uVar4 < 0xae) {
      FUN_0040bfe8(local_d0,uVar4);
    }
    else {
      local_d0[0] = '\0';
    }
    SetDlgItemTextA(param_1,0x5a6,local_d0);
    bVar1 = FUN_0041a190(uVar4);
    if (CONCAT31(extraout_var,bVar1) == 0) {
      local_d0[0] = '\0';
    }
    else {
      wsprintfA(local_d0,&DAT_0048ebd4,(uint)*(byte *)((int)this + 0x27),
                (uint)*(byte *)((int)this + 0x29));
    }
    SetDlgItemTextA(param_1,0x5ce,local_d0);
  }
  return;
}

