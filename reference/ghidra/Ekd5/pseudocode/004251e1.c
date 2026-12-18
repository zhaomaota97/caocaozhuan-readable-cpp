/* Ghidra pseudocode, not original source. Address: 004251e1 */

void __thiscall FUN_004251e1(void *this,byte param_1,byte param_2)

{
  bool bVar1;
  char cVar2;
  undefined1 uVar3;
  int iVar4;
  undefined3 extraout_var;
  undefined4 uVar5;
  undefined4 local_c;
  
  *(undefined4 *)((int)this + 0x4ac) = 0;
  *(byte *)this = param_1;
  *(byte *)((int)this + 1) = param_2;
  *(undefined1 *)((int)this + 0xc) = 0xff;
  *(undefined **)((int)this + 8) = &DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24;
  iVar4 = FUN_0045f670(*(undefined4 **)((int)this + 8));
  *(undefined **)((int)this + 4) = &DAT_004a1b68 + iVar4 * 0x48;
  bVar1 = FUN_0043ff54(*(int *)((int)this + 8));
  if (CONCAT31(extraout_var,bVar1) == 0) {
    cVar2 = FUN_00425ad0(*(int *)((int)this + 8));
    if (cVar2 != '\a') {
      local_c = 0;
      goto LAB_00425273;
    }
  }
  local_c = 1;
LAB_00425273:
  *(undefined4 *)((int)this + 0x4a8) = local_c;
  uVar3 = FUN_00418c90((int)(&DAT_004af4c0 + (uint)*(byte *)this * 0x46));
  *(undefined1 *)((int)this + 0x2c9) = uVar3;
  uVar3 = FUN_00425b50((int)(&DAT_004af4c0 + (uint)*(byte *)this * 0x46));
  *(undefined1 *)((int)this + 0x2ca) = uVar3;
  *(undefined4 *)((int)this + 0x2d0) = 0;
  *(undefined4 *)((int)this + 0x2d4) = 0;
  FUN_0047fd13((undefined4 *)((int)this + 0x2d8),0x74,0);
  FUN_0047fd13((undefined4 *)((int)this + 0xd),0x74,0xff);
  FUN_0047fd13((undefined4 *)((int)this + 0x84),0x74,0);
  FUN_0047fd13((undefined4 *)((int)this + 0x255),0x74,0);
  uVar5 = FUN_0045f670(*(undefined4 **)((int)this + 8));
  FUN_0044f960(&DAT_004b5df0,uVar5);
  return;
}

