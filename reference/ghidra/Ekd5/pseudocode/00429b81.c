/* Ghidra pseudocode, not original source. Address: 00429b81 */

/* WARNING: Removing unreachable block (ram,0x00429bca) */

uint FUN_00429b81(void)

{
  ushort uVar1;
  uint uVar2;
  undefined2 extraout_var;
  undefined *puVar3;
  undefined2 extraout_var_00;
  
  uVar2 = FUN_0042c88d();
  if (uVar2 == 0) {
    uVar2 = 0;
  }
  else {
    if (DAT_004af4bc == 1) {
      if ((DAT_00498078 != 0xffff) && (DAT_00498078 != DAT_0049cee4)) {
        DAT_0049cee0 = 0;
        FUN_00426b35(0);
        return CONCAT22(extraout_var,2);
      }
      uVar2 = 0;
    }
    else if ((DAT_004af4bc == 2) && (uVar2 = DAT_00498078 & 0x7fff, uVar2 < 0x80)) {
      puVar3 = FUN_00426aa8(CONCAT22(extraout_var_00,DAT_00498078) & 0xffff7fff);
      uVar2 = 0;
      if (puVar3 != (undefined *)0x0) {
        uVar1 = FUN_0042ac90((int)puVar3);
        uVar2 = FUN_00406783((uint)uVar1);
        if ((uVar2 & 0xffff) < 0xff) {
          uVar2 = FUN_004799b0(uVar2 & 0xffff);
        }
      }
    }
    uVar2 = uVar2 & 0xffff0000;
  }
  return uVar2;
}

