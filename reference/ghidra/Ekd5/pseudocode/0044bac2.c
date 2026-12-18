/* Ghidra pseudocode, not original source. Address: 0044bac2 */

void FUN_0044bac2(void)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  uint local_28;
  uint local_24;
  tagRECT local_14;
  
  iVar2 = FUN_00455e44(0x4b4250);
  uVar3 = iVar2 / 0x30;
  iVar2 = FUN_00455e6b(0x4b4250);
  uVar1 = (undefined1)(iVar2 / 0x30);
  FUN_00451cea(&DAT_004b4250,'\x1f');
  local_24 = 0;
  while (local_24 < (uVar3 & 0xff) / 2) {
    FUN_0047eac4();
    FUN_00453b48(&DAT_004b4250,(byte)local_24,0,1,uVar1);
    FUN_0047eac4();
    FUN_00453b48(&DAT_004b4250,(char)uVar3 - ((byte)local_24 + 1),0,1,uVar1);
    local_24 = (uint)(byte)((byte)local_24 + 1);
  }
  if ((uVar3 & 1) != 0) {
    FUN_0047eac4();
    FUN_00453b48(&DAT_004b4250,(byte)((uVar3 & 0xff) / 2),0,1,uVar1);
  }
  if ((uVar3 & 0xff) * 0x30 < 0x3c0) {
    if ((uVar3 & 0xff) * 0x30 < 0x2d0) {
      local_28 = 0x30;
    }
    else {
      local_28 = 0x40;
    }
  }
  else {
    local_28 = 0x40;
  }
  GetClientRect(DAT_004b6a68,&local_14);
  FUN_0041e5db();
  FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_28,2,0x18,
               &DAT_0048e1c8,1);
  FUN_0041ecf8(local_14.left,local_14.top,local_14.right,local_14.bottom,local_28,1,0x15,
               &DAT_0048e1c8,1);
  FUN_0047d239(4,0x12,0);
  FUN_0041e9b4(&local_14.left,local_28 / 2,local_28,&DAT_0048e1c8,1,0,0);
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  FUN_00451dab(0x4b4250);
  local_24 = 0;
  while (local_24 < (iVar2 / 0x30 & 0xffU)) {
    FUN_0047eac4();
    FUN_00453b48(&DAT_004b4250,0,(byte)local_24,(char)uVar3,1);
    local_24 = (uint)(byte)((byte)local_24 + 1);
  }
  FUN_00453b13(&DAT_004b4250);
  return;
}

