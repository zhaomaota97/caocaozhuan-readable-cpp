/* Ghidra pseudocode, not original source. Address: 0046bdac */

void __thiscall FUN_0046bdac(void *this,HDC param_1,HWND param_2)

{
  int iVar1;
  DWORD local_c;
  COLORREF local_8;
  
  local_8 = GetSysColor(0xf);
  local_c = GetSysColor(8);
  if (*(byte *)((int)this + 0x28) < 3) {
    iVar1 = GetDlgCtrlID(param_2);
    if (iVar1 == *(int *)(&DAT_00486a78 + (uint)*(byte *)((int)this + 0x28) * 4)) {
      local_8 = GetSysColor(0xd);
      local_c = GetSysColor(0xe);
    }
  }
  FUN_004715ba(param_1,param_2,local_8,local_c,1,(LONG *)0x0);
  FUN_0046a6ae(this,param_1,param_2);
  return;
}

