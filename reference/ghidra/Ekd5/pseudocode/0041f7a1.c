/* Ghidra pseudocode, not original source. Address: 0041f7a1 */

undefined4 FUN_0041f7a1(uint param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined4 uVar2;
  int iVar3;
  uint local_8;
  
  local_8 = param_1 & 0xffff;
  mciSendCommandA((uint)DAT_00497ae0,0x806,1,(DWORD_PTR)&local_8);
  bVar1 = FUN_0041f690();
  if (CONCAT31(extraout_var,bVar1) == 0) {
    iVar3 = FUN_0041f707();
    if (iVar3 == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

