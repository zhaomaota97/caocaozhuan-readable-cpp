/* Ghidra pseudocode, not original source. Address: 00462650 */

undefined4 __thiscall FUN_00462650(void *this,int param_1,undefined4 *param_2)

{
  undefined4 *local_8;
  
  local_8 = *(undefined4 **)this;
  while( true ) {
    if (local_8 == (undefined4 *)0x0) {
      return 0;
    }
    if (param_1 == local_8[1]) break;
    local_8 = (undefined4 *)*local_8;
  }
  *param_2 = local_8[2];
  return 1;
}

