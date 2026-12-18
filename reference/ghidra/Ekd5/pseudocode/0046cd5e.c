/* Ghidra pseudocode, not original source. Address: 0046cd5e */

uint FUN_0046cd5e(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = FUN_00443070(&DAT_004ae4e0 + (param_1 & 0xff) * 0x3c,param_2 & 0xff);
  return uVar1 & 0xff;
}

