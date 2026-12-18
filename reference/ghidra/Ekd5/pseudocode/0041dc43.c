/* Ghidra pseudocode, not original source. Address: 0041dc43 */

undefined4 __thiscall FUN_0041dc43(void *this,byte param_1,byte param_2,int param_3,int param_4)

{
  uint uVar1;
  
  FUN_0041dbbc(this,param_1,param_2);
  switch(*(undefined1 *)((int)this + 1)) {
  case 0x3f:
    FUN_0041ccdf(this,param_3);
    break;
  case 0x40:
    FUN_0041ce3d(this);
    break;
  case 0x41:
  case 0x42:
  case 0x43:
  case 0x44:
  case 0x45:
    FUN_0041cf61(this);
    break;
  case 0x46:
  case 0x47:
  case 0x48:
  case 0x49:
  case 0x4a:
    FUN_0041d080(this);
    break;
  case 0x4b:
    FUN_0041d3d9(this);
    break;
  case 0x4c:
    FUN_0041d4db(this);
  }
  if (*(int *)((int)this + 0x1c) != 0) {
    if (param_4 == 0) {
      FUN_0040d955(&DAT_004b0770,*(byte *)this);
    }
    uVar1 = FUN_0045f670(*(undefined4 **)((int)this + 8));
    FUN_00479a01(uVar1);
    uVar1 = FUN_0045f670(*(undefined4 **)((int)this + 4));
    FUN_00479a01(uVar1);
  }
  return *(undefined4 *)((int)this + 0x1c);
}

