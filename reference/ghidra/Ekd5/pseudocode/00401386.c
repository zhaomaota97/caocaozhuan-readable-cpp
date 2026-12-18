/* Ghidra pseudocode, not original source. Address: 00401386 */

undefined4 __thiscall FUN_00401386(void *this,uint param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  if (*(byte *)((int)this + 0x319) < 0x75) {
    uVar1 = FUN_00480ff0(0);
    uVar2 = FUN_00480fe0(param_1);
    *(undefined4 *)((int)this + (uint)*(byte *)((int)this + 0x319) * 4 + 0xdfc) = uVar2;
    FUN_00480ff0(uVar1);
    if (*(int *)((int)this + (uint)*(byte *)((int)this + 0x319) * 4 + 0xdfc) != 0) {
      uVar1 = *(undefined4 *)((int)this + (uint)*(byte *)((int)this + 0x319) * 4 + 0xdfc);
      *(char *)((int)this + 0x319) = *(char *)((int)this + 0x319) + '\x01';
      return uVar1;
    }
  }
  return 0;
}

