/* Ghidra pseudocode, not original source. Address: 004174a2 */

undefined4 __cdecl FUN_004174a2(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 local_c;
  
  uVar1 = FUN_004183f7(param_1,2);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    local_c = FUN_004183f7(param_1,2);
    local_c = local_c & 0xffff;
    if (local_c == 0x8000) {
      uVar2 = 5;
    }
    else if ((((uVar1 & 0xffff) < 0x200) && (local_c < 0x200)) && ((uVar1 & 0xffff) != local_c)) {
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}

