/* Ghidra pseudocode, not original source. Address: 0040a83b */

undefined4 __thiscall FUN_0040a83b(void *this,HDC param_1,uint param_2,int param_3)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  HBITMAP pHVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int local_20;
  RECT local_1c;
  int local_c;
  HBRUSH local_8;
  
  if (((((*(int *)((int)this + 0x20) == 0) || (*(uint *)((int)this + 0x1c) != param_2)) ||
       ((*(int *)((int)this + 0x2c) != 0 && (param_3 == 0)))) ||
      (((*(int *)((int)this + 0x2c) == 0 && (param_3 != 0)) ||
       (iVar2 = FUN_0040a79d((int)this), iVar2 != 0)))) ||
     (bVar1 = FUN_0040b8b0(&DAT_00492e20), *(uint *)((int)this + 0x30) != (uint)bVar1)) {
    bVar1 = FUN_0040b8b0(&DAT_00492e20);
    *(uint *)((int)this + 0x30) = (uint)bVar1;
    iVar8 = 0x30;
    iVar7 = 0x30;
    iVar6 = 4;
    iVar2 = 0;
    uVar3 = FUN_0040b0e8((int *)&DAT_00492e20);
    puVar4 = (undefined4 *)FUN_0047fa40(&DAT_004aeb50,uVar3,iVar2,iVar6);
    iVar2 = FUN_0040979d(this,puVar4,iVar7,iVar8);
    if (iVar2 == 0) {
      return 0;
    }
    iVar2 = FUN_0040aa39(this,param_2,param_3);
    if (iVar2 == 0) {
      FUN_00409caa(this);
      return 0;
    }
    *(uint *)((int)this + 0x1c) = param_2;
    *(int *)((int)this + 0x2c) = param_3;
    FUN_0047e9f1(0xae,0x48,(byte *)((int)this + 0x34));
    if (*(int *)((int)this + 0x20) == 0) {
      pHVar5 = CreateCompatibleBitmap(param_1,*(int *)((int)this + 0x24),*(int *)((int)this + 0x28))
      ;
      *(HBITMAP *)((int)this + 0x20) = pHVar5;
      if (*(int *)((int)this + 0x20) == 0) {
        FUN_00409caa(this);
        return 0;
      }
    }
    SelectObject(DAT_00492e24,*(HGDIOBJ *)((int)this + 0x20));
    local_8 = CreateSolidBrush(param_2);
    local_1c.left = 0;
    local_1c.top = 0;
    local_1c.right = *(LONG *)((int)this + 0x24);
    local_1c.bottom = *(LONG *)((int)this + 0x28);
    FillRect(DAT_00492e24,&local_1c,local_8);
    for (local_c = 0; local_c < *(int *)((int)this + 0x28); local_c = local_c + 0x30) {
      for (local_20 = 0; local_20 < *(int *)((int)this + 0x24); local_20 = local_20 + 0x30) {
        FUN_0040a1c2(this,DAT_00492e24,local_20,local_c,'\0',1);
      }
    }
    DeleteObject(local_8);
    FUN_00409caa(this);
  }
  return 1;
}

