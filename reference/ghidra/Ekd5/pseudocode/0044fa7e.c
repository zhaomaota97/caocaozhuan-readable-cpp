/* Ghidra pseudocode, not original source. Address: 0044fa7e */

undefined8 __cdecl FUN_0044fa7e(uint param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_00451a93(0x4b4250);
  iVar2 = FUN_00451aa4(0x4b4250);
  return CONCAT44(((param_1 >> 8 & 0xff) - iVar2 / 0x30) * 0x30 + 0x38,
                  ((param_1 & 0xff) - iVar1 / 0x30) * 0x30);
}

