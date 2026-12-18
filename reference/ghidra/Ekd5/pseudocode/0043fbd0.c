/* Ghidra pseudocode, not original source. Address: 0043fbd0 */

void __thiscall FUN_0043fbd0(void *this,byte param_1)

{
  if (param_1 < 4) {
    *(byte *)((int)this + 5) = param_1;
  }
  else {
    FUN_004430e0(this);
    FUN_0042f699(0);
  }
  return;
}

