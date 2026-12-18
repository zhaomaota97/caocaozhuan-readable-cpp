/* Ghidra pseudocode, not original source. Address: 0045c57a */

undefined4 __thiscall FUN_0045c57a(void *this,int param_1,int param_2)

{
  undefined1 uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = (param_1 - 8U) / 0x38;
  uVar3 = (param_2 - 8U) / 0x48;
  if ((uVar2 < 7) && (uVar3 < 4)) {
    uVar3 = uVar2 + uVar3 * 7;
    if (uVar3 < *(uint *)((int)this + 4)) {
      uVar3 = (int)this + uVar3;
      uVar1 = *(undefined1 *)(uVar3 + 10);
    }
    else {
      uVar1 = 0xff;
    }
  }
  else {
    uVar1 = 0xff;
  }
  return CONCAT31((int3)(uVar3 >> 8),uVar1);
}

