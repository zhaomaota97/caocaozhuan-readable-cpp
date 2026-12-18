/* Ghidra pseudocode, not original source. Address: 0047774e */

bool __cdecl FUN_0047774e(HWND param_1)

{
  uint uVar1;
  int *piVar2;
  undefined4 local_8;
  
  local_8 = param_1;
  while( true ) {
    uVar1 = GetWindowLongA(local_8,-0x10);
    if ((uVar1 & 0x40000000) != 0x40000000) break;
    local_8 = GetParent(local_8);
  }
  piVar2 = FUN_0046e7e6((int)local_8);
  return (bool)('\x01' - (piVar2 != (int *)0x0));
}

