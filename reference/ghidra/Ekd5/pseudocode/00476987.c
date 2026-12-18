/* Ghidra pseudocode, not original source. Address: 00476987 */

void __thiscall FUN_00476987(void *this,HWND param_1)

{
  byte bVar1;
  HWND pHVar2;
  uint uVar3;
  BOOL BVar4;
  CHAR local_14 [12];
  byte local_8;
  undefined3 uStack_7;
  
  pHVar2 = GetDlgItem(param_1,0x566);
  if (pHVar2 != (HWND)0x0) {
    bVar1 = FUN_00477adc(this);
    _local_8 = CONCAT31(uStack_7,bVar1);
    if (bVar1 == 0xff) {
      BVar4 = 0;
      uVar3 = FUN_0040727b(this);
      SetDlgItemInt(param_1,0x3f0,uVar3 & 0xff,BVar4);
    }
    else {
      bVar1 = FUN_00425b30((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      if (bVar1 < 4) {
        BVar4 = 0;
        uVar3 = FUN_0040727b(this);
        SetDlgItemInt(param_1,0x3f0,uVar3 & 0xff,BVar4);
      }
      else {
        FUN_0040727b(this);
        FUN_00480422(local_14,s__u_____d___0048ebc0);
        SetDlgItemTextA(param_1,0x3f0,local_14);
      }
    }
    if (DAT_0048e9a8 == 0) {
      FUN_00476a79(param_1);
    }
  }
  return;
}

