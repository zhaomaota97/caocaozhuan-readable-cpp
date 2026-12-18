/* Ghidra pseudocode, not original source. Address: 00409580 */

undefined4 __thiscall FUN_00409580(void *this,int param_1)

{
  return CONCAT31((int3)((uint)((int)this + param_1) >> 8),
                  *(undefined1 *)((int)this + param_1 + 0x11));
}

