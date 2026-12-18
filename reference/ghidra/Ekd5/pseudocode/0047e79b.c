/* Ghidra pseudocode, not original source. Address: 0047e79b */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_0047e79b(int param_1,void *param_2)

{
  undefined1 uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined1 local_44 [60];
  undefined1 local_8 [4];
  
  _memset(param_2,0,0x10);
  if (param_1 != 0x20) {
    PatBlt(DAT_004b78e0,0,0,0x10,0x10,0x42);
    SetBkMode(DAT_004b78e0,1);
    SetTextColor(DAT_004b78e0,0xffffff);
    TextOutA(DAT_004b78e0,0,0,(LPCSTR)&param_1,1);
    GetDIBits(DAT_004b78e0,DAT_004b9e00,0,0x10,local_44,(LPBITMAPINFO)&DAT_004b7580,0);
    iVar2 = DAT_004bd0e8;
    if (DAT_004bd0f0 <= DAT_004bd0e8) {
      iVar2 = DAT_004bd0f0;
    }
    iVar2 = (iVar2 - _DAT_004bd0e0) + 0x10;
    if (iVar2 < 0) {
      iVar2 = 0;
    }
    puVar3 = (undefined1 *)(iVar2 / 2 + (int)param_2);
    if (iVar2 < 0x10) {
      puVar4 = local_8;
      iVar2 = 0x10 - iVar2;
      do {
        uVar1 = *puVar4;
        puVar4 = puVar4 + -4;
        *puVar3 = uVar1;
        puVar3 = puVar3 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  return;
}

