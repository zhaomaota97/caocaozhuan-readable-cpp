/* Ghidra pseudocode, not original source. Address: 0040a154 */

undefined4 __thiscall
FUN_0040a154(void *this,HDC param_1,int param_2,int param_3,int param_4,int param_5)

{
  undefined4 uVar1;
  uint uVar2;
  
  if (*(int *)this == 0) {
    uVar1 = 0;
  }
  else {
    uVar2 = FUN_004096a0(param_1);
    if (uVar2 == *(ushort *)(*(int *)this + 0xe)) {
      uVar1 = FUN_0040a095(this,param_1,param_2,param_3,param_4,param_5);
    }
    else {
      uVar1 = FUN_00409fe8(this,param_1,param_2,param_3,param_4,param_5);
    }
  }
  return uVar1;
}

