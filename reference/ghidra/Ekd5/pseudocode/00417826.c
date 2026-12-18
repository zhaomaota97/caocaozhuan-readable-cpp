/* Ghidra pseudocode, not original source. Address: 00417826 */

undefined4 __cdecl FUN_00417826(void *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  undefined1 local_c;
  
  uVar1 = FUN_004183f7(param_1,0x26);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar2 = 5;
  }
  else {
    uVar3 = FUN_004183f7(param_1,0x4d);
    if ((uVar3 & 0xffff) == 0x8000) {
      uVar2 = 5;
    }
    else {
      uVar4 = FUN_004183f7(param_1,0x26);
      if ((uVar4 & 0xffff) == 0x8000) {
        uVar2 = 5;
      }
      else {
        local_c = (undefined1)uVar3;
        FUN_00448394(&DAT_004b3c80,uVar1 & 0xffff,local_c,uVar4 & 0xffff);
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}

