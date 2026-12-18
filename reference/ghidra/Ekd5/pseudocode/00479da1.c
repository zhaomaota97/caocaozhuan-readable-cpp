/* Ghidra pseudocode, not original source. Address: 00479da1 */

int __thiscall FUN_00479da1(void *this,int param_1)

{
  LRESULT LVar1;
  int iVar2;
  
  switch(*(undefined4 *)(*(int *)((int)this + 0x18) + param_1 * 4)) {
  case 0:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486bf0);
    iVar2 = LVar1 + 0xc;
    break;
  case 1:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486ab8);
    iVar2 = LVar1 + 0xc;
    break;
  case 2:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486ac4);
    iVar2 = LVar1 + 0xc;
    break;
  case 3:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486ad4);
    iVar2 = LVar1 + 10;
    break;
  case 4:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486c00);
    iVar2 = LVar1 + 10;
    break;
  case 5:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486c00);
    iVar2 = LVar1 + 10;
    break;
  case 6:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486ae8);
    iVar2 = LVar1 + 0xc;
    break;
  case 7:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486af8);
    iVar2 = LVar1 + 0xc;
    break;
  case 8:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486b08);
    iVar2 = LVar1 + 0xc;
    break;
  case 9:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486b18);
    iVar2 = LVar1 + 0xc;
    break;
  case 10:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,(LPARAM)PTR_DAT_00486b28);
    iVar2 = LVar1 + 0xc;
    break;
  default:
    iVar2 = 0;
  }
  return iVar2;
}

