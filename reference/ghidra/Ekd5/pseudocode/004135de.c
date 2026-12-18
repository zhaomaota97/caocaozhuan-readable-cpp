/* Ghidra pseudocode, not original source. Address: 004135de */

undefined4 __cdecl FUN_004135de(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined1 local_c;
  
  uVar1 = FUN_004183f7(param_1,2);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,0x13);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      local_c = (undefined1)uVar3;
      FUN_00418c50(&DAT_004a1b68 + (uVar1 & 0xffff) * 0x48,local_c);
      uVar2 = 1;
    }
  }
  return uVar2;
}

