/* Ghidra pseudocode, not original source. Address: 00466a73 */

int __thiscall FUN_00466a73(void *this,int param_1)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int local_c;
  int local_8;
  
  local_8 = 0;
  for (local_c = 0; local_c < 0x11; local_c = local_c + 1) {
    cVar1 = (char)local_c;
    *(char *)(param_1 + local_c * 8) = cVar1 + 'W';
    *(char *)(param_1 + 1 + local_c * 8) = cVar1;
    *(undefined1 *)(param_1 + 2 + local_c * 8) = 0;
    *(undefined1 *)(param_1 + 3 + local_c * 8) = 0;
    *(undefined4 *)(param_1 + 4 + local_c * 8) = 1;
    cVar1 = FUN_0040db3e(&DAT_004b0770,cVar1 + 0x57);
    if (cVar1 != '\0') {
      iVar3 = param_1 + local_c * 8;
      uVar2 = FUN_0041c3c0((int)this);
      FUN_00463d83(this,uVar2,iVar3);
      local_8 = local_8 + 1;
    }
  }
  return local_8;
}

