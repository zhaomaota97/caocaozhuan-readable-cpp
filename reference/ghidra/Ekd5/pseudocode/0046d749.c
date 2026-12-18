/* Ghidra pseudocode, not original source. Address: 0046d749 */

void __fastcall FUN_0046d749(void *param_1)

{
  undefined1 *puVar1;
  int iVar2;
  byte *pbVar3;
  tagPOINT local_c;
  
  FUN_004730f0(param_1,0);
  FUN_00473202((byte *)0x1,(HGLOBAL)0x1,DAT_00486928 + -4,DAT_0048692c + -4,0,0x14);
  FUN_0047cae3(0x14);
  FUN_0041e5db();
  puVar1 = (undefined1 *)FUN_0047fa40(&DAT_004a1110,0,0,4);
  iVar2 = FUN_004075a7((ushort *)(&DAT_004a1b68 + *(int *)((int)param_1 + 0x24) * 0x48));
  FUN_0041fc89(&DAT_004ac538,iVar2,puVar1);
  pbVar3 = (byte *)FUN_0040e090(&DAT_004a1110);
  FUN_0047e09b((byte *)0x9,(HGLOBAL)0x9,0x40,0x50,pbVar3);
  FUN_0040ec84(&DAT_00492f38,0x3a);
  FUN_0040ecbc(&DAT_00492f38,0);
  MoveToXY(&DAT_00492f38,0xc,7);
  FUN_00407757((int)(&DAT_004a1b68 + *(int *)((int)param_1 + 0x24) * 0x48));
  FUN_0040faa0();
  FUN_0047d1f1(4,0x1f,0);
  pbVar3 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x198c0,0,4);
  FUN_0047e09b((byte *)0x51,(HGLOBAL)0x3d,0x10,0x10,pbVar3);
  pbVar3 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x19ac0,0,4);
  FUN_0047e09b((byte *)0x61,(HGLOBAL)0x1b,0x10,0x40,pbVar3);
  pbVar3 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x19ec0,0,4);
  FUN_0047e09b((byte *)(DAT_00486928 + -0x23),(HGLOBAL)0x1b,0x10,0x40,pbVar3);
  FUN_0041e6a3(0x71,0x1b,DAT_00486928 + -0x94,0x40,0,0x12);
  FUN_0040ec84(&DAT_00492f38,0x1f);
  FUN_0041e5f6();
  FUN_0047cae3(0);
  SetParent(DAT_004b601c,*(HWND *)((int)param_1 + 4));
  MoveWindow(DAT_004b601c,0,0,DAT_00486928,DAT_0048692c,0);
  ShowWindow(DAT_004b601c,5);
  local_c.x = 0x10;
  local_c.y = 0x38;
  ClientToScreen(DAT_004b6a68,&local_c);
  SetWindowPos(*(HWND *)((int)param_1 + 4),(HWND)0x0,local_c.x,local_c.y,DAT_00486928,DAT_0048692c,4
              );
  return;
}

