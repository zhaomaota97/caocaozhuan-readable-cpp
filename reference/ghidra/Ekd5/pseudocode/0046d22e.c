/* Ghidra pseudocode, not original source. Address: 0046d22e */

undefined4 __thiscall FUN_0046d22e(void *this,uint param_1,uint param_2,int param_3)

{
  undefined4 uVar1;
  
  if (param_1 < 0x111) {
    if (param_1 == 0x110) {
      (**(code **)(*(int *)this + 8))();
      (**(code **)(*(int *)this + 0xc))();
    }
    else {
      if (param_1 != 2) goto LAB_0046d3b2;
      (**(code **)(*(int *)this + 0x14))();
    }
  }
  else if (param_1 < 0x136) {
    if (param_1 != 0x135) {
      if (param_1 == 0x111) {
        if ((param_2 & 0xffff) == 2) {
          if ((param_3 == 0) && (*(int *)((int)this + 8) != 0)) {
            CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x1);
          }
          (**(code **)(*(int *)this + 0x10))();
          return 0;
        }
LAB_0046d376:
        FUN_0047252b(*(HWND *)((int)this + 4));
        uVar1 = (*(code *)**(undefined4 **)this)(param_1,param_2,param_3);
        return uVar1;
      }
LAB_0046d3b2:
      uVar1 = (*(code *)**(undefined4 **)this)(param_1,param_2,param_3);
      return uVar1;
    }
    (**(code **)(*(int *)this + 0x20))(param_2,param_3);
  }
  else if (param_1 < 0x310) {
    if (param_1 == 0x30f) goto LAB_0046d376;
    if (param_1 == 0x136) {
      (**(code **)(*(int *)this + 0x18))(param_2,param_3);
    }
    else {
      if (param_1 != 0x138) goto LAB_0046d3b2;
      (**(code **)(*(int *)this + 0x1c))(param_2,param_3);
    }
  }
  else {
    if (param_1 != 0x311) goto LAB_0046d3b2;
    FUN_0047257e(*(HWND *)((int)this + 4));
  }
  return 0;
}

