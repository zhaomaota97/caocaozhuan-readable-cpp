/* Ghidra pseudocode, not original source. Address: 004668e1 */

int __thiscall FUN_004668e1(void *this,void *param_1,uint param_2,void *param_3,int param_4)

{
  undefined4 uVar1;
  uint uVar2;
  void *pvVar3;
  int local_10;
  int local_c;
  int local_8;
  
  local_8 = 0;
  if (param_4 != 0) {
    pvVar3 = this;
    for (local_10 = 0; local_10 < 200; local_10 = local_10 + 1) {
      uVar1 = FUN_00472bd0(&DAT_004b0770,CONCAT31((int3)((uint)pvVar3 >> 8),(undefined1)local_10));
      *(char *)((int)param_1 + local_10 * 0xc) = (char)uVar1;
      *(undefined1 *)((int)param_1 + local_10 * 0xc + 1) = (undefined1)local_10;
      uVar1 = FUN_00472bf0(&DAT_004b0770,
                           CONCAT31((int3)((uint)(local_10 * 0xc) >> 8),(undefined1)local_10));
      *(char *)((int)param_1 + local_10 * 0xc + 2) = (char)uVar1;
      uVar1 = FUN_00472c10(&DAT_004b0770,CONCAT31((int3)((uint)uVar1 >> 8),(undefined1)local_10));
      *(char *)((int)param_1 + local_10 * 0xc + 3) = (char)uVar1;
      if (param_3 == (void *)0x0) {
        *(undefined4 *)((int)param_1 + local_10 * 0xc + 4) = 1;
      }
      else {
        uVar2 = FUN_00407907(param_3,*(byte *)((int)param_1 + local_10 * 0xc));
        *(uint *)((int)param_1 + local_10 * 0xc + 4) = uVar2;
      }
      *(undefined4 *)((int)param_1 + local_10 * 0xc + 8) = 0xffffffff;
      pvVar3 = param_1;
    }
  }
  for (local_c = 0; local_c < 200; local_c = local_c + 1) {
    if ((*(char *)((int)param_1 + local_c * 0xc) != -1) &&
       ((uVar2 = FUN_0040c6ea((uint)(&DAT_004a1140 +
                                    (uint)*(byte *)((int)param_1 + local_c * 0xc) * 0x19)),
        (uVar2 & 0xff) == (param_2 & 0xff) || ((param_2 & 0xff) == 0xff)))) {
      pvVar3 = (void *)((int)param_1 + local_c * 0xc);
      uVar2 = FUN_0041c3c0((int)this);
      FUN_00463d83(this,uVar2,pvVar3);
      local_8 = local_8 + 1;
    }
  }
  return local_8;
}

