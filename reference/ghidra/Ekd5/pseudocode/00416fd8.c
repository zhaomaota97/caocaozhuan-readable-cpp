/* Ghidra pseudocode, not original source. Address: 00416fd8 */

undefined4 __cdecl FUN_00416fd8(void *param_1)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  
  uVar2 = FUN_004183f7(param_1,0x4a);
  if ((uVar2 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    bVar1 = FUN_00409540(0x4b0770);
    if ((uVar2 & 0xff) == 0xff) {
      FUN_00418d40(&DAT_004b0770,bVar1 & 0xe0);
    }
    else {
      FUN_00418d40(&DAT_004b0770,bVar1 & 0xf0 | (byte)uVar2);
    }
    uVar3 = 1;
  }
  return uVar3;
}

