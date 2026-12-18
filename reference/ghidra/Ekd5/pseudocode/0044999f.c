/* Ghidra pseudocode, not original source. Address: 0044999f */

void __thiscall FUN_0044999f(void *this,int param_1,int param_2)

{
  bool bVar1;
  byte bVar2;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined4 uVar3;
  
  bVar1 = FUN_0041a190(param_1);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    bVar1 = FUN_0041a190(param_2);
    if (CONCAT31(extraout_var_00,bVar1) == 0) {
      bVar2 = FUN_00477adc((ushort *)(&DAT_004a1b68 + param_1 * 0x48));
      bVar1 = FUN_00406710((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
      if (CONCAT31(extraout_var_01,bVar1) == 0) {
        *(int *)((int)this + 0xc) = param_1;
        *(int *)((int)this + 0x38) = param_2;
      }
      else {
        *(int *)((int)this + 0xc) = param_2;
        *(int *)((int)this + 0x38) = param_1;
      }
    }
    else {
      *(int *)((int)this + 0xc) = param_1;
      *(int *)((int)this + 0x38) = param_2;
    }
  }
  else {
    *(int *)((int)this + 0xc) = param_2;
    *(int *)((int)this + 0x38) = param_1;
  }
  uVar3 = FUN_004495f8((int)this);
  *(undefined4 *)this = uVar3;
  if (*(int *)this != 0) {
    FUN_004486f4(this);
    *(undefined1 *)((int)this + 0x12) = 1;
    *(undefined1 *)((int)this + 0x3e) = 3;
    FUN_0043fd34(*(void **)((int)this + 8),1);
    FUN_0043fd34(*(void **)((int)this + 0x34),0);
  }
  return;
}

