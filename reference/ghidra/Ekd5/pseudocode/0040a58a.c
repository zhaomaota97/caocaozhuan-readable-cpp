/* Ghidra pseudocode, not original source. Address: 0040a58a */

int __thiscall FUN_0040a58a(void *this,char param_1)

{
  byte bVar1;
  int iVar2;
  uint nHeight;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined *_Dst;
  int iVar6;
  HBITMAP pHVar7;
  int local_28;
  int local_24;
  
  if ((*(int *)this == 0) || (*(int *)((int)this + 4) == 0)) {
    iVar2 = 0;
  }
  else if (*(short *)(*(int *)this + 0xe) == 8) {
    iVar2 = FUN_00409bf2(this);
    nHeight = FUN_00409c11(this);
    if (nHeight == 0) {
      iVar2 = 0;
    }
    else {
      iVar3 = ((int)(iVar2 + 0xf + (iVar2 + 0xf >> 0x1f & 0xfU)) >> 4) * 2;
      uVar4 = FUN_00409c47(this);
      uVar5 = FUN_00480ff0(0);
      _Dst = (undefined *)FUN_00480fe0(iVar3 * nHeight);
      FUN_00480ff0(uVar5);
      if (_Dst == (undefined *)0x0) {
        FUN_00474bd7(&DAT_00486ef0);
        iVar2 = 0;
      }
      else {
        iVar6 = FUN_0040a4a2(this,1);
        if (iVar6 != 0) {
          _memset(_Dst,0,iVar3 * nHeight);
          for (local_24 = 0; local_24 < (int)nHeight; local_24 = local_24 + 1) {
            for (local_28 = 0; local_28 < iVar2; local_28 = local_28 + 1) {
              if (*(char *)(iVar6 + local_28 + local_24 * (uVar4 / nHeight)) == param_1) {
                bVar1 = (byte)(local_28 >> 0x1f);
                _Dst[local_24 * iVar3 + ((int)(local_28 + (local_28 >> 0x1f & 7U)) >> 3)] =
                     _Dst[local_24 * iVar3 + ((int)(local_28 + (local_28 >> 0x1f & 7U)) >> 3)] |
                     (byte)(1 << (7 - ((((byte)local_28 ^ bVar1) - bVar1 & 7 ^ bVar1) - bVar1) &
                                 0x1f));
              }
            }
          }
          pHVar7 = CreateBitmap(iVar2,nHeight,1,1,_Dst);
          *(HBITMAP *)((int)this + 0x14) = pHVar7;
          FUN_00481020(_Dst);
        }
        FUN_0040a4f0((int)this);
        iVar2 = *(int *)((int)this + 0x14);
      }
    }
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}

