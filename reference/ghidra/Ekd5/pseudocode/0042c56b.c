/* Ghidra pseudocode, not original source. Address: 0042c56b */

undefined4 FUN_0042c56b(void)

{
  undefined4 uVar1;
  
  FUN_0047eac4();
  uVar1 = FUN_00425c0d(&DAT_00497fb0);
  switch(uVar1) {
  case 1:
  case 5:
    uVar1 = 1;
    break;
  case 2:
  case 6:
    uVar1 = 2;
    break;
  default:
    uVar1 = 0;
  }
  return uVar1;
}

