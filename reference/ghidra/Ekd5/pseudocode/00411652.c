/* Ghidra pseudocode, not original source. Address: 00411652 */

undefined1 __cdecl FUN_00411652(void *param_1)

{
  uint uVar1;
  uint uVar2;
  undefined1 uVar3;
  undefined4 local_10;
  
  uVar1 = FUN_004183f7(param_1,4);
  if (uVar1 == 0x80000000) {
    uVar3 = 5;
  }
  else {
    local_10 = FUN_004183f7(param_1,0x24);
    local_10 = local_10 & 0xffff;
    if (local_10 == 0x8000) {
      uVar3 = 5;
    }
    else {
      uVar2 = DAT_004b3d0a + 1;
      if (local_10 == 0) {
        uVar3 = (int)uVar1 <= (int)uVar2;
      }
      else if (local_10 == 1) {
        uVar3 = (int)uVar2 < (int)uVar1;
      }
      else {
        uVar3 = uVar2 == uVar1;
      }
    }
  }
  return uVar3;
}

