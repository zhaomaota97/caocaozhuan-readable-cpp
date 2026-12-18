/* Ghidra pseudocode, not original source. Address: 00401425 */

undefined4 __thiscall FUN_00401425(void *this,undefined *param_1)

{
  byte bVar1;
  
  if (param_1 != (undefined *)0x0) {
    for (bVar1 = 0; bVar1 < *(byte *)((int)this + 0x319); bVar1 = bVar1 + 1) {
      if (param_1 == *(undefined **)((int)this + (uint)bVar1 * 4 + 0xdfc)) {
        FUN_00481020(param_1);
        *(char *)((int)this + 0x319) = *(char *)((int)this + 0x319) + -1;
        *(undefined4 *)((int)this + (uint)bVar1 * 4 + 0xdfc) =
             *(undefined4 *)((int)this + (uint)*(byte *)((int)this + 0x319) * 4 + 0xdfc);
        *(undefined4 *)((int)this + (uint)*(byte *)((int)this + 0x319) * 4 + 0xdfc) = 0;
        return 1;
      }
    }
  }
  return 0;
}

