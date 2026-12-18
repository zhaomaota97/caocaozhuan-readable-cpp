/* Ghidra pseudocode, not original source. Address: 00466d5d */

int __thiscall FUN_00466d5d(void *this,int param_1,undefined1 param_2,void *param_3)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  undefined4 extraout_EDX;
  uint local_c;
  int local_8;
  
  local_8 = 0;
  for (local_c = 0; local_c < 0xae; local_c = local_c + 1) {
    bVar1 = FUN_0041a190(local_c);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      uVar2 = FUN_004065f0(&DAT_004a1b68 + local_c * 0x48,
                           CONCAT31((int3)((uint)extraout_EDX >> 8),param_2));
      *(char *)(param_1 + local_8 * 0xc) = (char)uVar2;
      *(undefined1 *)(param_1 + 1 + local_8 * 0xc) = (undefined1)local_8;
      uVar2 = FUN_004095e0(&DAT_004a1b68 + local_c * 0x48,
                           CONCAT31((int3)((uint)(local_8 * 0xc) >> 8),param_2));
      *(char *)(param_1 + 2 + local_8 * 0xc) = (char)uVar2;
      uVar2 = FUN_00409680(&DAT_004a1b68 + local_c * 0x48,CONCAT31((int3)((uint)uVar2 >> 8),param_2)
                          );
      *(char *)(param_1 + 3 + local_8 * 0xc) = (char)uVar2;
      if (param_3 == (void *)0x0) {
        *(undefined4 *)(param_1 + 4 + local_c * 0xc) = 1;
      }
      else {
        uVar4 = FUN_00407907(param_3,*(byte *)(param_1 + local_c * 0xc));
        *(uint *)(param_1 + 4 + local_c * 0xc) = uVar4;
      }
      *(uint *)(param_1 + 8 + local_8 * 0xc) = local_c;
      if (*(char *)(param_1 + local_8 * 0xc) != -1) {
        iVar3 = param_1 + local_8 * 0xc;
        uVar4 = FUN_0041c3c0((int)this);
        FUN_00463d83(this,uVar4,iVar3);
        local_8 = local_8 + 1;
      }
    }
  }
  return local_8;
}

