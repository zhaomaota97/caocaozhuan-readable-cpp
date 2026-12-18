/* Ghidra pseudocode, not original source. Address: 0046a77f */

undefined4 __fastcall FUN_0046a77f(int param_1)

{
  uint uVar1;
  int *piVar2;
  HWND local_8;
  
  local_8 = *(HWND *)(param_1 + 4);
  while (uVar1 = GetWindowLongA(local_8,-0x10), (uVar1 & 0x40000000) == 0x40000000) {
    local_8 = GetParent(local_8);
  }
  if ((*(int *)(param_1 + 0x2c) == 0) && (piVar2 = FUN_0046e7e6((int)local_8), piVar2 == (int *)0x0)
     ) {
    return 1;
  }
  return 0;
}

