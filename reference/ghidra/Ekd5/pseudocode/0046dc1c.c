/* Ghidra pseudocode, not original source. Address: 0046dc1c */

undefined4 __thiscall
FUN_0046dc1c(void *this,uint param_1,HWND param_2,ushort *param_3,undefined4 param_4)

{
  uint uVar1;
  undefined4 uVar2;
  HWND pHVar3;
  
  *(undefined4 *)((int)this + 0x3c) = param_4;
  uVar1 = FUN_0040d28f(0x4b0770);
  uVar2 = FUN_0041a170((int)(&DAT_004aeb68 + (uVar1 & 0xff) * 0x28));
  pHVar3 = (HWND)FUN_0046d3d2((void *)((int)this + 0xc),param_2,uVar2);
  if (param_3 != (ushort *)0x0) {
    FUN_0046d43a(param_3);
  }
  uVar2 = FUN_0046d098(this,param_1,pHVar3);
  if (*(int *)((int)this + 0x38) != 0) {
    FUN_0046d4d7((int)this + 0xc);
    *(undefined4 *)((int)this + 0x38) = 0;
  }
  FUN_0046d3f9((int)this + 0xc);
  return uVar2;
}

