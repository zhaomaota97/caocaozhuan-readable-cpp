/* Ghidra pseudocode, not original source. Address: 0046b479 */

void __thiscall FUN_0046b479(void *this,byte *param_1)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  UINT uValue;
  BOOL bSigned;
  undefined4 local_60 [20];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004858e3;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  uVar2 = FUN_0040c7a9(&DAT_004a1140 + (uint)*param_1 * 0x19,0);
  FUN_0040e1d0(0x4b0770);
  bVar1 = FUN_0040db3e(&DAT_004b0770,*param_1);
  FUN_00472e50(local_60);
  local_8 = 0;
  FUN_00463e67((int)this);
  iVar3 = FUN_0046dd57(local_60,*(HWND *)((int)this + 0xc),(uint)*param_1,bVar1,0);
  FUN_00463e95(this);
  if (0 < iVar3) {
    bVar1 = FUN_0040db3e(&DAT_004b0770,*param_1);
    FUN_0040dafb(&DAT_004b0770,*param_1,bVar1 - (char)iVar3);
    if (iVar3 < (int)(uint)bVar1) {
      FUN_00464060(this,param_1);
    }
    else {
      FUN_00463f36((int)this);
      FUN_00463dfa(this,param_1);
      FUN_004640cd(this);
      FUN_00463f67((int)this);
    }
    FUN_0040dbed(&DAT_004b0770,uVar2 * iVar3);
    bSigned = 0;
    uValue = FUN_0040e1d0(0x4b0770);
    SetDlgItemInt(*(HWND *)((int)this + 0xc),0x475,uValue,bSigned);
  }
  local_8 = 0xffffffff;
  FUN_00472ef0((int)local_60);
  ExceptionList = local_10;
  return;
}

