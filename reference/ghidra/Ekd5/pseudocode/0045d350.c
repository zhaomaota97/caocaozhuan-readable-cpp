/* Ghidra pseudocode, not original source. Address: 0045d350 */

int __thiscall FUN_0045d350(void *this,uint param_1)

{
  uint uVar1;
  
  uVar1 = FUN_0045d2bd(this,param_1);
  return (uVar1 % 7) * 0x38 + 8;
}

