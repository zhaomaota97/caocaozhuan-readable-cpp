/* Ghidra pseudocode, not original source. Address: 00411748 */

undefined1 __cdecl FUN_00411748(void *param_1)

{
  uint uVar1;
  uint uVar2;
  undefined1 uVar3;
  
  uVar1 = FUN_004183f7(param_1,0x26);
  if ((uVar1 & 0xffff) == 0x8000) {
    uVar3 = 5;
  }
  else {
    uVar2 = FUN_0042f699(1);
    uVar3 = (uVar2 & 0xffff) == (uVar1 & 0xffff);
  }
  return uVar3;
}

