/* Ghidra pseudocode, not original source. Address: 0041f707 */

undefined4 FUN_0041f707(void)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined4 uVar2;
  undefined1 local_14 [4];
  int local_10;
  undefined4 local_c;
  
  bVar1 = FUN_0041f690();
  if (CONCAT31(extraout_var,bVar1) == 0) {
    uVar2 = 1;
  }
  else {
    local_c = 4;
    mciSendCommandA((uint)DAT_00497ae0,0x814,0x100,(DWORD_PTR)local_14);
    if (local_10 == 0x20e) {
      uVar2 = 0;
    }
    else if (local_10 == 0x211) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
  }
  return uVar2;
}

