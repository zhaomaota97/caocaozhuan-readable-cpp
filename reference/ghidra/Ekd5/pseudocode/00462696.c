/* Ghidra pseudocode, not original source. Address: 00462696 */

undefined4 __thiscall FUN_00462696(void *this,int param_1)

{
  int *this_00;
  undefined4 uVar1;
  int *local_8;
  
  local_8 = *(int **)this;
  if (local_8[1] == param_1) {
    *(int *)this = *local_8;
    *local_8 = 0;
    if (local_8 != (int *)0x0) {
      FUN_004727c0(local_8,1);
    }
    uVar1 = 1;
  }
  else {
    for (; *local_8 != 0; local_8 = (int *)*local_8) {
      if (*(int *)(*local_8 + 4) == param_1) {
        this_00 = (int *)*local_8;
        *local_8 = *this_00;
        *this_00 = 0;
        if (this_00 != (int *)0x0) {
          FUN_004727c0(this_00,1);
        }
        return 1;
      }
    }
    uVar1 = 0;
  }
  return uVar1;
}

