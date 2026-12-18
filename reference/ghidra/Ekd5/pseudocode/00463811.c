/* Ghidra pseudocode, not original source. Address: 00463811 */

int __thiscall FUN_00463811(void *this,uint param_1,undefined4 param_2,uint param_3)

{
  WPARAM WVar1;
  uint local_10;
  uint local_c;
  int local_8;
  
  local_8 = 0;
  if (param_1 < 0x21) {
    if (param_1 == 0x20) {
      return 0;
    }
    if (param_1 == 0x14) {
      local_8 = (**(code **)(*(int *)this + 8))(param_2);
    }
  }
  else if ((0x1ff < param_1) && (param_1 < 0x204)) {
    local_10 = param_3 & 0xffff;
    local_c = param_3 >> 0x10;
    WVar1 = FUN_004638f9(this,(int *)&local_10);
    if (-1 < (int)WVar1) {
      if (param_1 == 0x201) {
        CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
      }
      param_3 = local_10 & 0xffff | local_c << 0x10;
    }
  }
  if (local_8 == 0) {
    local_8 = (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  }
  return local_8;
}

