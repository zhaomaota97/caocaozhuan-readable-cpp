/* Ghidra pseudocode, not original source. Address: 0047c32a */

undefined4 __fastcall FUN_0047c32a(int *param_1)

{
  undefined4 uVar1;
  DWORD local_8;
  
  if (*param_1 == 0) {
    uVar1 = 1;
  }
  else {
    GetExitCodeThread((HANDLE)*param_1,&local_8);
    if (local_8 == 0x103) {
      uVar1 = 0;
    }
    else {
      uVar1 = 1;
    }
  }
  return uVar1;
}

