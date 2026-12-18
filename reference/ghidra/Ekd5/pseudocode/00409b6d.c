/* Ghidra pseudocode, not original source. Address: 00409b6d */

int __fastcall FUN_00409b6d(int *param_1)

{
  void *lpBits;
  int iVar1;
  int nWidth;
  HBITMAP pHVar2;
  uint nBitCount;
  uint nPlanes;
  
  if ((*param_1 == 0) || (param_1[1] == 0)) {
    iVar1 = 0;
  }
  else {
    if (param_1[4] != 0) {
      DeleteObject((HGDIOBJ)param_1[4]);
    }
    lpBits = (void *)FUN_0040a4a2(param_1,1);
    nBitCount = (uint)*(ushort *)(*param_1 + 0xe);
    nPlanes = (uint)*(ushort *)(*param_1 + 0xc);
    iVar1 = FUN_00409c11(param_1);
    nWidth = FUN_00409bf2(param_1);
    pHVar2 = CreateBitmap(nWidth,iVar1,nPlanes,nBitCount,lpBits);
    param_1[4] = (int)pHVar2;
    FUN_0040a4f0((int)param_1);
    iVar1 = param_1[4];
  }
  return iVar1;
}

