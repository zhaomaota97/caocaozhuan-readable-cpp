/* Ghidra pseudocode, not original source. Address: 0046be3b */

void __thiscall FUN_0046be3b(void *this,char param_1)

{
  HWND pHVar1;
  RECT *pRVar2;
  HRGN pHVar3;
  UINT UVar4;
  byte local_c [8];
  
  if (param_1 != *(char *)((int)this + 0x28)) {
    if (*(byte *)((int)this + 0x28) < 3) {
      UVar4 = 5;
      pHVar3 = (HRGN)0x0;
      pRVar2 = (RECT *)0x0;
      pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),
                          *(int *)(&DAT_00486a88 + (uint)*(byte *)((int)this + 0x28) * 4));
      RedrawWindow(pHVar1,pRVar2,pHVar3,UVar4);
    }
    *(char *)((int)this + 0x28) = param_1;
    if (*(byte *)((int)this + 0x28) < 3) {
      UVar4 = 5;
      pHVar3 = (HRGN)0x0;
      pRVar2 = (RECT *)0x0;
      pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),
                          *(int *)(&DAT_00486a88 + (uint)*(byte *)((int)this + 0x28) * 4));
      RedrawWindow(pHVar1,pRVar2,pHVar3,UVar4);
    }
    local_c[0] = 0xff;
    local_c[1] = 0;
    local_c[2] = 0;
    local_c[3] = 0;
    local_c[4] = 0;
    local_c[5] = 0;
    local_c[6] = 0;
    local_c[7] = 0;
    FUN_00468ebe(this,local_c);
  }
  return;
}

