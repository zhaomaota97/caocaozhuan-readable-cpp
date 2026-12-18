/* Ghidra pseudocode, not original source. Address: 0040a51c */

int __fastcall FUN_0040a51c(int *param_1)

{
  int iVar1;
  HDC hdc;
  uint uVar2;
  
  if (*param_1 == 0) {
    iVar1 = 0;
  }
  else {
    hdc = CreateDCA(s_DISPLAY_0048b1fc,(LPCSTR)0x0,(LPCSTR)0x0,(DEVMODEA *)0x0);
    uVar2 = FUN_004096a0(hdc);
    if (uVar2 == *(ushort *)(*param_1 + 0xe)) {
      FUN_00409b6d(param_1);
    }
    else {
      FUN_00409b08(param_1,hdc);
    }
    DeleteDC(hdc);
    iVar1 = param_1[4];
  }
  return iVar1;
}

