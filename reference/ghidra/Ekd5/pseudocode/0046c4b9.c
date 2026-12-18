/* Ghidra pseudocode, not original source. Address: 0046c4b9 */

int __thiscall FUN_0046c4b9(void *this,int param_1)

{
  LRESULT LVar1;
  undefined4 local_c;
  
  if (param_1 == 0) {
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486c48);
    if (LVar1 + 5 < 0x33) {
      local_c = 0x33;
    }
    else {
      LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486c48);
      local_c = LVar1 + 5;
    }
    local_c = local_c + 0x36;
  }
  else {
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486bad);
    local_c = LVar1 + 10;
  }
  return local_c;
}

