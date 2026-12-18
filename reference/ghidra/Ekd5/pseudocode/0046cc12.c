/* Ghidra pseudocode, not original source. Address: 0046cc12 */

uint FUN_0046cc12(uint param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = FUN_00443070(&DAT_004ae4e0 + (param_1 & 0xff) * 0x3c,param_2 & 0xff);
  if ((uVar1 & 0xff) == 0xff) {
    uVar1 = 0;
  }
  else {
    uVar1 = FUN_00443090(&DAT_004ae4e0 + (param_1 & 0xff) * 0x3c,param_2 & 0xff);
    uVar1 = uVar1 & 0xff;
  }
  return uVar1;
}

