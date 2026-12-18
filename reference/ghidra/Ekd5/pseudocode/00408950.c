/* Ghidra pseudocode, not original source. Address: 00408950 */

void __thiscall FUN_00408950(void *this,uint param_1,int param_2)

{
  ushort uVar1;
  undefined2 extraout_var;
  
  uVar1 = FUN_00409500(this);
  if ((CONCAT22(extraout_var,uVar1) < 0x1a) && (*(byte *)((int)this + 0x2c) < 0x32)) {
    for (; 99 < param_1; param_1 = param_1 - 100) {
      FUN_004073b8(this,1,param_2);
    }
    if (*(byte *)((int)this + 0x2c) < 0x32) {
      *(undefined1 *)((int)this + 0x2d) = (undefined1)param_1;
    }
    else {
      *(undefined1 *)((int)this + 0x2d) = 0xff;
    }
    FUN_00479a01(CONCAT22(extraout_var,uVar1));
  }
  return;
}

