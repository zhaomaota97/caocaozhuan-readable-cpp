/* Ghidra pseudocode, not original source. Address: 0047f975 */

undefined4 __thiscall FUN_0047f975(void *this,SIZE_T param_1,byte param_2)

{
  HGLOBAL hMem;
  LPVOID pvVar1;
  
  if ((*(char *)((int)this + 0x10) == '\0') &&
     (*(SIZE_T *)((int)this + 4) = param_1, (param_2 & 7) != 0)) {
    hMem = GlobalAlloc(0,param_1);
    *(HGLOBAL *)((int)this + 8) = hMem;
    if (hMem != (HGLOBAL)0x0) {
      pvVar1 = GlobalLock(hMem);
      *(LPVOID *)((int)this + 0xc) = pvVar1;
      *(undefined1 *)((int)this + 0x10) = 1;
      return 1;
    }
  }
  return 0;
}

