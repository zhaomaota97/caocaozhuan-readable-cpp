/* Ghidra pseudocode, not original source. Address: 0040ad27 */

undefined4 __thiscall
FUN_0040ad27(void *this,HDC param_1,uint param_2,int *param_3,int *param_4,int param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_30;
  int local_2c;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  
  iVar3 = FUN_0040b0e8((int *)&DAT_00492e20);
  if (-1 < iVar3) {
    if ((DAT_00492e24 == (HDC)0x0) &&
       (DAT_00492e24 = CreateCompatibleDC(param_1), DAT_00492e24 == (HDC)0x0)) {
      return 0;
    }
    iVar3 = FUN_0040a83b(this,param_1,param_2,param_5);
    if (iVar3 != 0) {
      local_20 = 0;
      local_1c = 0;
      if (param_4 != (int *)0x0) {
        local_20 = *param_4;
        local_1c = param_4[1];
      }
      iVar3 = *param_3;
      local_18 = param_3[1];
      iVar1 = param_3[2];
      iVar2 = param_3[3];
      local_20 = (local_20 + iVar3) % 0x30;
      if (local_20 < 0) {
        local_20 = local_20 + 0x30;
      }
      local_1c = (local_1c + local_18) % 0x30;
      if (local_1c < 0) {
        local_1c = local_1c + 0x30;
      }
      SelectObject(DAT_00492e24,*(HGDIOBJ *)((int)this + 0x20));
      for (; local_24 = iVar3, local_18 < iVar2; local_18 = local_18 + iVar4) {
        for (; local_24 < iVar1; local_24 = local_24 + iVar4) {
          if (iVar2 - local_18 < *(int *)((int)this + 0x28) - local_1c) {
            local_2c = iVar2 - local_18;
          }
          else {
            local_2c = *(int *)((int)this + 0x28) - local_1c;
          }
          if (iVar1 - local_24 < *(int *)((int)this + 0x24) - local_20) {
            local_30 = iVar1 - local_24;
          }
          else {
            local_30 = *(int *)((int)this + 0x24) - local_20;
          }
          BitBlt(param_1,local_24,local_18,local_30,local_2c,DAT_00492e24,local_20,local_1c,0xcc0020
                );
          iVar4 = *(int *)((int)this + 0x24) - local_20;
          local_20 = 0;
        }
        iVar4 = *(int *)((int)this + 0x28) - local_1c;
        local_1c = 0;
      }
      return 1;
    }
  }
  return 0;
}

