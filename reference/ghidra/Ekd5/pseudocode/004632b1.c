/* Ghidra pseudocode, not original source. Address: 004632b1 */

undefined4 __thiscall FUN_004632b1(void *this,int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  tagPAINTSTRUCT local_44;
  
  if (param_1 == 0xf) {
    BeginPaint(*(HWND *)((int)this + 8),&local_44);
    FUN_0040a1c2((void *)((int)this + 0x10),local_44.hdc,0,0,'\0',1);
    EndPaint(*(HWND *)((int)this + 8),&local_44);
    uVar1 = 0;
  }
  else {
    uVar1 = (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  }
  return uVar1;
}

