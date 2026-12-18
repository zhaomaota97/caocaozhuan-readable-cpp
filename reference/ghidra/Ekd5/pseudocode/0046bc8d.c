/* Ghidra pseudocode, not original source. Address: 0046bc8d */

void __thiscall FUN_0046bc8d(void *this,int param_1)

{
  void *this_00;
  uint uVar1;
  LRESULT LVar2;
  int iVar3;
  undefined4 uVar4;
  byte bVar5;
  undefined4 local_10;
  undefined4 local_c;
  byte *local_8;
  
  if (-1 < param_1) {
    local_8 = (byte *)FUN_00463f9c(this,param_1);
    bVar5 = *local_8;
    this_00 = (void *)FUN_00472f30(*(int *)((int)this + 0x50));
    uVar1 = FUN_00407907(this_00,bVar5);
    if (uVar1 != 0) {
      FUN_0040d4f3(&DAT_004b0770,local_8[1]);
      *(int *)((int)this + 0x54) = param_1;
      local_10 = *(undefined4 *)local_8;
      local_c = *(undefined4 *)(local_8 + 4);
      *local_8 = 0xff;
      local_8[2] = 0;
      local_8[3] = 0;
      FUN_0047467a(&DAT_004b69b0,9,1);
      FUN_00463f36((int)this);
      LVar2 = SendMessageA(*(HWND *)((int)this + 0x10),0x1028,0,0);
      iVar3 = FUN_0041c3c0((int)this);
      if (LVar2 < iVar3) {
        FUN_00468d7e(*(void **)((int)this + 0x50),(byte *)&local_10);
        FUN_00463dfa(this,local_8);
      }
      else {
        FUN_00463dfa(this,local_8);
        FUN_00468d7e(*(void **)((int)this + 0x50),(byte *)&local_10);
      }
      FUN_00463f67((int)this);
      FUN_004640cd(this);
      uVar4 = (**(code **)(*(int *)this + 0x10))();
      (**(code **)(*(int *)this + 0x30))(uVar4);
    }
  }
  return;
}

