/* Ghidra pseudocode, not original source. Address: 004096a0 */

int __cdecl FUN_004096a0(HDC param_1)

{
  int iVar1;
  bool bVar2;
  
  bVar2 = param_1 == (HDC)0x0;
  if (bVar2) {
    param_1 = CreateDCA(s_DISPLAY_0048b1f4,(LPCSTR)0x0,(LPCSTR)0x0,(DEVMODEA *)0x0);
  }
  iVar1 = GetDeviceCaps(param_1,0xc);
  if (bVar2) {
    DeleteDC(param_1);
  }
  return iVar1;
}

