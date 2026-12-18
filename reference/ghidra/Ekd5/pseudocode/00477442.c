/* Ghidra pseudocode, not original source. Address: 00477442 */

undefined4 __cdecl FUN_00477442(HWND param_1,uint param_2)

{
  byte bVar1;
  undefined4 uVar2;
  
  if ((param_2 & 0xffff) == 0xffffffff) {
    uVar2 = 0;
  }
  else {
    bVar1 = FUN_0047733c(param_1);
    if (bVar1 < 3) {
      SetCapture(param_1);
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}

