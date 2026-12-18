/* Ghidra pseudocode, not original source. Address: 0047b4f7 */

void FUN_0047b4f7(void)

{
  BOOL BVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int local_20;
  int local_1c;
  tagRECT local_14;
  
  BVar1 = IsIconic(DAT_004b6a68);
  if (BVar1 != 0) {
    ShowWindow(DAT_004b6a68,9);
  }
  BVar1 = IsZoomed(DAT_004b6a68);
  if (BVar1 != 0) {
    SendMessageA(DAT_004b6a68,0x112,0xf120,0);
  }
  FUN_00455db9(&DAT_004b4250,0);
  FUN_00455de0(&DAT_004b4250,0);
  iVar2 = FUN_00455f2e(0x4b4250);
  if (DAT_0048e858 < iVar2) {
    local_1c = DAT_0048e858;
  }
  else {
    local_1c = FUN_00455f2e(0x4b4250);
  }
  FUN_00455ef1(&DAT_004b4250,local_1c);
  iVar2 = FUN_00455f55(0x4b4250);
  if (DAT_0048e85c < iVar2) {
    local_20 = DAT_0048e85c;
  }
  else {
    local_20 = FUN_00455f55(0x4b4250);
  }
  FUN_00455f18(&DAT_004b4250,local_20);
  FUN_00455f8d(&DAT_004b4250,DAT_0048e858);
  FUN_00455fb4(&DAT_004b4250,DAT_0048e85c);
  FUN_00455e55(&DAT_004b4250,DAT_0048e858);
  FUN_00455e7c(&DAT_004b4250,DAT_0048e85c + -0x28);
  FUN_00455d93(&DAT_004b4250,0);
  uVar3 = GetWindowLongA(DAT_004b6a68,-0x10);
  SetWindowLongA(DAT_004b6a68,-0x10,uVar3 & 0xffcaffff | 0x20000);
  local_14.left = 0;
  local_14.top = 0;
  local_14.right = FUN_00455ee0(0x4b4250);
  local_14.right = local_14.right + -1;
  local_14.bottom = FUN_00455f07(0x4b4250);
  local_14.bottom = local_14.bottom + -0x29;
  AdjustWindowRect(&local_14,0x23f0000,0);
  FUN_0047cae3(0);
  FUN_0047ec82((local_14.right - local_14.left) + 1,(local_14.bottom - local_14.top) + 1,0);
  iVar2 = FUN_00455e6b(0x4b4250);
  iVar4 = FUN_00455e44(0x4b4250);
  FUN_0047d281(0,0,iVar4,iVar2);
  SendMessageA(DAT_004b6a8c,5,0,
               (local_14.right - local_14.left) + 1U |
               ((local_14.bottom - local_14.top) + 1) * 0x100);
  SetWindowTextA(DAT_004b6a68,&DAT_0048e848);
  UpdateWindow(DAT_004b6a68);
  return;
}

