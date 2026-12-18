/* Ghidra pseudocode, not original source. Address: 00414f03 */

undefined4 __cdecl FUN_00414f03(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined1 local_8;
  
  uVar1 = FUN_004183f7(param_1,0x47);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    local_8 = (undefined1)uVar1;
    FUN_00418d40(&DAT_004b3d08,local_8);
    uVar2 = 1;
  }
  return uVar2;
}

