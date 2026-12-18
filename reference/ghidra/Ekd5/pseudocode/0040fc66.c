/* Ghidra pseudocode, not original source. Address: 0040fc66 */

void __thiscall FUN_0040fc66(void *this,undefined4 *param_1)

{
  int iVar1;
  
  for (iVar1 = 5; this = (void *)((int)this + 4), iVar1 != 0; iVar1 = iVar1 + -1) {
    *param_1 = *(undefined4 *)this;
    param_1 = param_1 + 1;
  }
  return;
}

