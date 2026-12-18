/* Ghidra pseudocode, not original source. Address: 00420e25 */

void __cdecl FUN_00420e25(undefined1 param_1,uint param_2)

{
  undefined4 *this;
  uint uVar1;
  
  this = (undefined4 *)(&DAT_004b2c50 + (param_2 & 0xff) * 0x24);
  switch(param_1) {
  case 0x1f:
  case 0x20:
    FUN_004066c0(this,8);
    break;
  case 0x21:
  case 0x22:
    FUN_004066c0(this,0x10);
    break;
  case 0x23:
  case 0x24:
    FUN_004066c0(this,2);
    break;
  case 0x25:
    FUN_004066c0(this,4);
    break;
  case 0x2e:
  case 0x2f:
  case 0x43:
    FUN_00418da0(this,0x1e);
  }
  uVar1 = FUN_0045f670(this);
  FUN_00479a01(uVar1);
  return;
}

