/* Ghidra pseudocode, not original source. Address: 004688eb */

undefined4 __thiscall FUN_004688eb(void *this,byte *param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  WPARAM local_7c;
  byte local_70;
  undefined4 local_64 [20];
  byte *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048588d;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  uVar2 = FUN_0040e070((int)(&DAT_004a1140 + (uint)*param_1 * 0x19));
  uVar3 = FUN_0040e1d0(0x4b0770);
  cVar1 = FUN_0040db3e(&DAT_004b0770,*param_1);
  local_70 = 99 - cVar1;
  if (uVar3 <= uVar2 * local_70 && uVar2 * local_70 - uVar3 != 0) {
    local_70 = (byte)(uVar3 / uVar2);
  }
  FUN_00472e50(local_64);
  local_8 = 0;
  FUN_00463e67((int)this);
  iVar4 = FUN_0046dd57(local_64,*(HWND *)((int)this + 0xc),(uint)*param_1,local_70,1);
  FUN_00463e95(this);
  if (iVar4 < 1) {
    local_8 = 0xffffffff;
    FUN_00472ef0((int)local_64);
    uVar6 = 0;
  }
  else {
    cVar1 = FUN_0040db3e(&DAT_004b0770,*param_1);
    FUN_0040dafb(&DAT_004b0770,*param_1,cVar1 + (char)iVar4);
    uVar3 = FUN_0040e1d0(0x4b0770);
    FUN_0040dc23(&DAT_004b0770,uVar2 * iVar4);
    uVar2 = FUN_0040e1d0(0x4b0770);
    SetDlgItemInt(*(HWND *)((int)this + 0xc),0x475,uVar2,0);
    for (local_7c = 0; iVar4 = FUN_0041c3c0((int)this), (int)local_7c < iVar4;
        local_7c = local_7c + 1) {
      local_14 = (byte *)FUN_00463f9c(this,local_7c);
      uVar5 = FUN_0040e070((int)(&DAT_004a1140 + (uint)*local_14 * 0x19));
      if ((uVar5 <= uVar3) &&
         (uVar5 = FUN_0040e070((int)(&DAT_004a1140 + (uint)*local_14 * 0x19)), uVar2 < uVar5)) {
        SendMessageA(*(HWND *)((int)this + 0x10),0x1015,local_7c,local_7c);
      }
    }
    FUN_00464060(this,param_1);
    local_8 = 0xffffffff;
    FUN_00472ef0((int)local_64);
    uVar6 = 1;
  }
  ExceptionList = local_10;
  return uVar6;
}

