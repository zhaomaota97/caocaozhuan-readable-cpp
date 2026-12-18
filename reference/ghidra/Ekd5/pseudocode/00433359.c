/* Ghidra pseudocode, not original source. Address: 00433359 */

void FUN_00433359(void)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  
  FUN_00434f84();
  bVar1 = FUN_00433404();
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_0043353c();
    bVar1 = FUN_004333d2();
    if (CONCAT31(extraout_var_00,bVar1) != 0) {
      FUN_004337f4();
      bVar1 = FUN_004333d2();
      if (CONCAT31(extraout_var_01,bVar1) != 0) {
        FUN_00433bc8();
        bVar1 = FUN_004333d2();
        if (CONCAT31(extraout_var_02,bVar1) != 0) {
          FUN_0043419f();
        }
      }
    }
    FUN_00433512();
  }
  if (DAT_004b2c10 != '\0') {
    FUN_004347ff();
  }
  if (DAT_004b2c08 != 0) {
    FUN_00434d33();
  }
  FUN_0045965d((ushort *)&DAT_0048c970,0x9d);
  return;
}

