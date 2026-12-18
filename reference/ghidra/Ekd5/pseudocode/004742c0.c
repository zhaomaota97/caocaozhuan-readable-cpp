/* Ghidra pseudocode, not original source. Address: 004742c0 */

uint __thiscall FUN_004742c0(void *this,int param_1)

{
  undefined4 local_10;
  
  local_10 = (uint)(((param_1 - *(int *)((int)this + 4)) + -0x10) *
                   (*(int *)((int)this + 0x10) - *(int *)((int)this + 0xc))) /
             (*(int *)((int)this + 8) - 0x30U);
  if (*(int *)((int)this + 0x10) - *(int *)((int)this + 0xc) <= (int)local_10) {
    local_10 = *(int *)((int)this + 0x10) - *(int *)((int)this + 0xc);
  }
  return local_10;
}

