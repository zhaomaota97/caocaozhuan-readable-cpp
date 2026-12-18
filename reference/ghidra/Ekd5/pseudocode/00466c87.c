/* Ghidra pseudocode, not original source. Address: 00466c87 */

int __thiscall FUN_00466c87(void *this,int param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  int extraout_ECX;
  int iVar4;
  int extraout_ECX_00;
  int local_14;
  int local_c;
  
  local_c = 0;
  uVar2 = FUN_0040d28f(0x4b0770);
  iVar4 = extraout_ECX;
  for (local_14 = 0; local_14 < 0x10; local_14 = local_14 + 1) {
    cVar1 = FUN_00472c50(&DAT_004aeb68 + (uVar2 & 0xff) * 0x28,
                         CONCAT31((int3)((uint)iVar4 >> 8),(undefined1)local_14));
    *(char *)(param_1 + local_14 * 8) = cVar1;
    *(undefined1 *)(param_1 + 1 + local_14 * 8) = (undefined1)local_14;
    *(undefined1 *)(param_1 + 2 + local_14 * 8) = 0;
    *(undefined1 *)(param_1 + 3 + local_14 * 8) = 0;
    *(undefined4 *)(param_1 + 4 + local_14 * 8) = 1;
    iVar4 = param_1;
    if (cVar1 != -1) {
      iVar4 = param_1 + local_14 * 8;
      uVar3 = FUN_0041c3c0((int)this);
      FUN_00463d83(this,uVar3,iVar4);
      local_c = local_c + 1;
      iVar4 = extraout_ECX_00;
    }
  }
  return local_c;
}

