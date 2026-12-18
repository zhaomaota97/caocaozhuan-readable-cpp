/* Ghidra pseudocode, not original source. Address: 00420cb2 */

void __cdecl FUN_00420cb2(undefined1 param_1,byte param_2)

{
  undefined4 in_EAX;
  int iVar1;
  uint uVar2;
  int *this;
  
  FUN_00420bbd(param_1,CONCAT31((int3)((uint)in_EAX >> 8),param_2));
  this = (int *)(&DAT_004b2c50 + (uint)param_2 * 0x24);
  switch(param_1) {
  case 0x17:
  case 0x18:
    FUN_0043f98e(this,3,0);
    break;
  case 0x19:
  case 0x1a:
    FUN_0043f98e(this,4,0);
    break;
  case 0x1b:
  case 0x1c:
    iVar1 = FUN_0043ffed(this);
    if (iVar1 == 0) {
      FUN_0043f98e(this,0,0);
    }
    else {
      FUN_0043f98e(this,2,0);
    }
    break;
  case 0x1d:
  case 0x1e:
    FUN_0043f98e(this,1,0);
    break;
  case 0x30:
    FUN_0043f98e(this,5,1);
    break;
  case 0x31:
  case 0x32:
    FUN_0043f98e(this,3,1);
    break;
  case 0x33:
  case 0x34:
    FUN_0043f98e(this,4,1);
    break;
  case 0x35:
  case 0x36:
    iVar1 = FUN_0043ffed(this);
    if (iVar1 == 0) {
      FUN_0043f98e(this,0,1);
    }
    else {
      FUN_0043f98e(this,2,1);
    }
    break;
  case 0x37:
  case 0x38:
    FUN_0043f98e(this,1,1);
  }
  uVar2 = FUN_0045f670(this);
  FUN_00479a01(uVar2);
  return;
}

