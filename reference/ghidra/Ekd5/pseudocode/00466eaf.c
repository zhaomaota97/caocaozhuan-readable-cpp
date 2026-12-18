/* Ghidra pseudocode, not original source. Address: 00466eaf */

int __thiscall FUN_00466eaf(void *this,int param_1)

{
  LRESULT LVar1;
  int iVar2;
  
  switch(*(undefined4 *)(*(int *)((int)this + 0x18) + param_1 * 4)) {
  case 0:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486c08);
    iVar2 = LVar1 + 0x17;
    break;
  case 1:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486ac4);
    iVar2 = LVar1 + 0xc;
    break;
  case 2:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486ad4);
    iVar2 = LVar1 + 10;
    break;
  case 3:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486b38);
    iVar2 = LVar1 + 0xc;
    break;
  case 4:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486c18);
    iVar2 = LVar1 + 0xc;
    break;
  case 5:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486b48);
    iVar2 = LVar1 + 0xc;
    break;
  case 6:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486b50);
    iVar2 = LVar1 + 0xc;
    break;
  case 7:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486b68);
    iVar2 = LVar1 + 0xc;
    break;
  case 8:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486b88);
    iVar2 = LVar1 + 0xc;
    break;
  case 9:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486b50);
    iVar2 = LVar1 + 0xc;
    break;
  case 10:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486b70);
    iVar2 = LVar1 + 0xc;
    break;
  case 0xb:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486b60);
    iVar2 = LVar1 + 0xc;
    break;
  case 0xc:
    LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1011,0,0x486b80);
    iVar2 = LVar1 + 0xc;
    break;
  default:
    iVar2 = 0;
  }
  return iVar2;
}

