/* Ghidra pseudocode, not original source. Address: 00460ec2 */

void __thiscall FUN_00460ec2(void *this,HWND param_1,uint param_2)

{
  int iVar1;
  HWND pHVar2;
  
  if (*(int *)this != 0) {
    *(uint *)((int)this + 0x10) = param_2 & 0xffff;
    *(uint *)((int)this + 0x14) = param_2 >> 0x10;
    if ((*(int *)((int)this + 8) != *(int *)((int)this + 0x10)) ||
       (*(int *)((int)this + 0xc) != *(int *)((int)this + 0x14))) {
      FUN_0047cae3(3);
      FUN_004611fa(*(byte **)((int)this + 0x38),*(HGLOBAL *)((int)this + 0x3c),
                   *(byte **)((int)this + 0x40),*(HGLOBAL *)((int)this + 0x44),1);
      iVar1 = ((*(int *)((int)this + 0x10) - *(int *)((int)this + 8)) / 6) * 6;
      *(int *)((int)this + 0x38) = *(int *)((int)this + 0x28) + iVar1;
      *(int *)((int)this + 0x40) = *(int *)((int)this + 0x30) + iVar1;
      if (*(int *)((int)this + 0x38) < *(int *)((int)this + 0x18)) {
        *(undefined4 *)((int)this + 0x38) = *(undefined4 *)((int)this + 0x18);
        *(int *)((int)this + 0x40) = *(int *)((int)this + 0x38) + *(int *)((int)this + 0x48);
      }
      else if (*(int *)((int)this + 0x20) < *(int *)((int)this + 0x40)) {
        *(undefined4 *)((int)this + 0x40) = *(undefined4 *)((int)this + 0x20);
        *(int *)((int)this + 0x38) = *(int *)((int)this + 0x40) - *(int *)((int)this + 0x48);
      }
      iVar1 = ((*(int *)((int)this + 0x14) - *(int *)((int)this + 0xc)) / 6) * 6;
      *(int *)((int)this + 0x3c) = *(int *)((int)this + 0x2c) + iVar1;
      *(int *)((int)this + 0x44) = *(int *)((int)this + 0x34) + iVar1;
      if (*(int *)((int)this + 0x3c) < *(int *)((int)this + 0x1c)) {
        *(undefined4 *)((int)this + 0x3c) = *(undefined4 *)((int)this + 0x1c);
        *(int *)((int)this + 0x44) = *(int *)((int)this + 0x3c) + *(int *)((int)this + 0x4c);
      }
      else if (*(int *)((int)this + 0x24) < *(int *)((int)this + 0x44)) {
        *(undefined4 *)((int)this + 0x44) = *(undefined4 *)((int)this + 0x24);
        *(int *)((int)this + 0x3c) = *(int *)((int)this + 0x44) - *(int *)((int)this + 0x4c);
      }
      FUN_004611fa(*(byte **)((int)this + 0x38),*(HGLOBAL *)((int)this + 0x3c),
                   *(byte **)((int)this + 0x40),*(HGLOBAL *)((int)this + 0x44),0);
      if ((((*(int *)((int)this + 0x10) < *(int *)((int)this + 0x18)) ||
           (*(int *)((int)this + 0x20) < *(int *)((int)this + 0x10))) ||
          (*(int *)((int)this + 0x14) < *(int *)((int)this + 0x1c))) ||
         (*(int *)((int)this + 0x24) < *(int *)((int)this + 0x14))) {
        FUN_004611fa(*(byte **)((int)this + 0x38),*(HGLOBAL *)((int)this + 0x3c),
                     *(byte **)((int)this + 0x40),*(HGLOBAL *)((int)this + 0x44),1);
        FUN_00460d59(this);
        FUN_004611fa(*(byte **)((int)this + 0x38),*(HGLOBAL *)((int)this + 0x3c),
                     *(byte **)((int)this + 0x40),*(HGLOBAL *)((int)this + 0x44),0);
        pHVar2 = GetCapture();
        if (pHVar2 == param_1) {
          ReleaseCapture();
        }
      }
    }
    FUN_0047cae3(0);
  }
  return;
}

