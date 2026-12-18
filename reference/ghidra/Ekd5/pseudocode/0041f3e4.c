/* Ghidra pseudocode, not original source. Address: 0041f3e4 */

undefined4 __thiscall FUN_0041f3e4(void *this,uint param_1)

{
  uint local_14 [3];
  undefined1 local_8 [4];
  
  *(undefined4 *)((int)this + 0x14) = 1;
  if (*(int *)((int)this + 0x14) == 0) {
    mciSendCommandA((uint)DAT_00497ae0,0x809,0,(DWORD_PTR)local_8);
  }
  else {
    local_14[0] = param_1 & 0xffff;
    local_14[2] = 0;
    local_14[1] = 0;
    mciSendCommandA((uint)DAT_00497ae0,0x807,0x100,0);
    mciSendCommandA((uint)DAT_00497ae0,0x806,1,(DWORD_PTR)local_14);
  }
  return 1;
}

