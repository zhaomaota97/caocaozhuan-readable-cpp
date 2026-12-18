/* Ghidra pseudocode, not original source. Address: 00463183 */

void __thiscall FUN_00463183(void *this,int param_1)

{
  BOOL BVar1;
  HDC hdc;
  HDC hdc_00;
  HGDIOBJ h;
  int iVar2;
  int iVar3;
  HDC pHVar4;
  int iVar5;
  int iVar6;
  DWORD DVar7;
  
  BVar1 = IsWindowVisible(*(HWND *)((int)this + 8));
  if (BVar1 != 0) {
    hdc = GetDC(*(HWND *)((int)this + 8));
    if (param_1 == 0) {
      FUN_0040a1c2((void *)((int)this + 0x10),hdc,0,0,'\0',1);
    }
    else {
      hdc_00 = CreateCompatibleDC(hdc);
      h = (HGDIOBJ)FUN_00472840((int)this + 0x10);
      SelectObject(hdc_00,h);
      DVar7 = 0x550009;
      iVar6 = 0;
      iVar5 = 0;
      pHVar4 = hdc_00;
      iVar2 = FUN_00409c11((int *)((int)this + 0x10));
      iVar3 = FUN_00409bf2((int *)((int)this + 0x10));
      BitBlt(hdc,0,0,iVar3,iVar2,pHVar4,iVar5,iVar6,DVar7);
      DVar7 = 0x8800c6;
      iVar6 = 0;
      iVar5 = 0;
      pHVar4 = hdc_00;
      iVar2 = FUN_00409c11((int *)((int)this + 0x10));
      iVar3 = FUN_00409bf2((int *)((int)this + 0x10));
      BitBlt(hdc,0,0,iVar3,iVar2,pHVar4,iVar5,iVar6,DVar7);
      DVar7 = 0x550009;
      iVar6 = 0;
      iVar5 = 0;
      pHVar4 = hdc_00;
      iVar2 = FUN_00409c11((int *)((int)this + 0x10));
      iVar3 = FUN_00409bf2((int *)((int)this + 0x10));
      BitBlt(hdc,0,0,iVar3,iVar2,pHVar4,iVar5,iVar6,DVar7);
      DeleteDC(hdc_00);
    }
    ReleaseDC(*(HWND *)((int)this + 8),hdc);
  }
  return;
}

