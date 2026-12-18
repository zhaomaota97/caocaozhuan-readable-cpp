/* Ghidra pseudocode, not original source. Address: 0047e6b9 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_0047e6b9(int param_1,void *param_2)

{
  undefined2 uVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined2 *puVar4;
  undefined1 local_48 [60];
  undefined2 local_c [3];
  CHAR local_6;
  undefined1 local_5;
  
  _memset(param_2,0,0x20);
  if (param_1 != 0xa1a1) {
    local_5 = (undefined1)param_1;
    local_6 = (CHAR)((uint)param_1 >> 8);
    PatBlt(DAT_004b78e0,0,0,0x10,0x10,0x42);
    SetBkMode(DAT_004b78e0,1);
    SetTextColor(DAT_004b78e0,0xffffff);
    TextOutA(DAT_004b78e0,0,0,&local_6,2);
    GetDIBits(DAT_004b78e0,DAT_004b9e00,0,0x10,local_48,(LPBITMAPINFO)&DAT_004b7580,0);
    iVar2 = DAT_004bd0e8;
    if (DAT_004bd0f0 <= DAT_004bd0e8) {
      iVar2 = DAT_004bd0f0;
    }
    iVar2 = (iVar2 - _DAT_004bd0e0) + 0x10;
    if (iVar2 < 0) {
      iVar2 = 0;
    }
    puVar4 = (undefined2 *)((int)param_2 + (iVar2 / 2) * 2);
    if (iVar2 < 0x10) {
      puVar3 = local_c;
      iVar2 = 0x10 - iVar2;
      do {
        uVar1 = *puVar3;
        puVar3 = puVar3 + -2;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
  }
  return;
}

