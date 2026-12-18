/* Ghidra pseudocode, not original source. Address: 004011f2 */

undefined4 __fastcall FUN_004011f2(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(param_1 + 0x294);
  _memset((void *)(param_1 + 0xb4),0,0xa0);
  _memset((void *)(param_1 + 0x154),0,0xa0);
  _memset((void *)(param_1 + 500),0,0xa0);
  *(undefined4 *)(param_1 + 0x294) = 0;
  return uVar1;
}

