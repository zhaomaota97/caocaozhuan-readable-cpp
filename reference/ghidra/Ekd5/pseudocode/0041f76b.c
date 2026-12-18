/* Ghidra pseudocode, not original source. Address: 0041f76b */

void FUN_0041f76b(void)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined1 local_8 [4];
  
  bVar1 = FUN_0041f690();
  if (CONCAT31(extraout_var,bVar1) != 0) {
    mciSendCommandA((uint)DAT_00497ae0,0x809,0,(DWORD_PTR)local_8);
  }
  return;
}

