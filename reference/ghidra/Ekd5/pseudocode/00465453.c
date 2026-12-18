/* Ghidra pseudocode, not original source. Address: 00465453 */

int __thiscall FUN_00465453(void *this,int param_1)

{
  LRESULT LVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)((int)this + 0x18) + param_1 * 4);
  if (iVar2 == 0) {
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486c28);
    iVar2 = LVar1 + 0x16;
  }
  else if (iVar2 == 1) {
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486c38);
    iVar2 = LVar1 + 0xc;
  }
  else if (iVar2 == 2) {
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486c44);
    iVar2 = LVar1 + 0xc;
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}

