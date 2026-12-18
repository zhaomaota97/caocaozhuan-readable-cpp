/* Ghidra pseudocode, not original source. Address: 00460936 */

void __thiscall FUN_00460936(void *this,byte *param_1,undefined2 param_2)

{
  undefined2 uVar1;
  short sVar2;
  undefined4 in_EAX;
  undefined2 extraout_var;
  int nWidth;
  int iVar3;
  uint uVar4;
  uint local_24;
  uint local_20;
  undefined *local_1c;
  int local_18;
  tagRECT local_14;
  
  local_1c = FUN_00426aa8(CONCAT22((short)((uint)in_EAX >> 0x10),param_2));
  uVar1 = FUN_0042aa20((int)local_1c);
  local_20 = CONCAT22(local_20._2_2_,uVar1);
  uVar1 = FUN_0042add0((int)local_1c);
  local_24 = CONCAT22(local_24._2_2_,uVar1);
  sVar2 = FUN_0042adf0((int)local_1c);
  FUN_004272c5((short *)&local_20,(short *)&local_24,sVar2);
  GetClientRect(DAT_004b6a68,&local_14);
  local_18 = lstrlenA((LPCSTR)param_1);
  if (((((local_18 == 0) || (uVar1 = FUN_0040d261(0x4b0770), CONCAT22(extraout_var,uVar1) == 0)) ||
       ((local_24 & 0xffff) < 0x28)) ||
      (((int)(local_20 & 0xffff) < local_14.left || (local_14.right < (int)(local_20 & 0xffff)))))
     || (local_14.bottom < (int)(local_24 & 0xffff))) {
    FUN_00460b9e((int)this);
    FUN_0047fc7d((char *)((int)this + 0xc),&DAT_004b6044);
    return;
  }
  FUN_00460c6c();
  nWidth = FUN_00460bcb(param_1,local_18);
  iVar3 = FUN_00425c0d(&DAT_00497fb0);
  if (iVar3 == 1) {
    FUN_00460b9e((int)this);
    return;
  }
  if (((*(int *)this <= (int)((local_20 & 0xffff) + 8)) &&
      ((int)((local_20 & 0xffff) - 8) <= *(int *)this)) &&
     ((*(int *)((int)this + 4) <= (int)((local_24 & 0xffff) + 8) &&
      (((int)((local_24 & 0xffff) - 8) <= *(int *)((int)this + 4) &&
       (uVar4 = FUN_0047fcc3(param_1,(byte *)((int)this + 0xc)), uVar4 == 0)))))) {
    return;
  }
  FUN_00460b9e((int)this);
  uVar4 = local_20 & 0xffff;
  iVar3 = FUN_00455e44(0x4b4250);
  if ((iVar3 - nWidth) + -0x20 <= (int)uVar4) {
    local_20 = CONCAT22(local_20._2_2_,((short)local_20 - (short)nWidth) + -0x28);
  }
  if ((int)((local_24 & 0xffff) - 0x20) < 0x28) {
    local_24 = CONCAT22(local_24._2_2_,0x48);
  }
  MoveWindow(DAT_004b5ff0,(local_20 & 0xffff) + 0x20,(local_24 & 0xffff) - 0x20,nWidth,DAT_0048687c,
             0);
  if (*(int *)((int)this + 8) == 0) {
    return;
  }
  ShowWindow(DAT_004b5ff0,5);
  *(undefined4 *)((int)this + 8) = 0;
  FUN_0047fc7d((char *)((int)this + 0xc),&DAT_004b6048);
  FUN_0047fc7d((char *)((int)this + 0xc),(char *)param_1);
  UpdateWindow(DAT_004b5ff0);
  return;
}

