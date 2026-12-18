/* Ghidra pseudocode, not original source. Address: 0041bdb1 */

void __cdecl FUN_0041bdb1(HWND param_1)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  undefined3 extraout_var;
  HWND pHVar5;
  undefined *lParam;
  uint uVar6;
  LPARAM lParam_00;
  uint local_18;
  int iVar4;
  
  for (local_18 = 0; local_18 < 5; local_18 = local_18 + 1) {
    bVar1 = FUN_0040db83(&DAT_004b0770,(ushort)*(undefined4 *)(&DAT_0048b4d4 + local_18 * 8));
    iVar4 = CONCAT31(extraout_var,bVar1);
    pHVar5 = GetDlgItem(param_1,*(int *)(&DAT_0048b4d0 + local_18 * 8));
    FUN_0041b8cf(pHVar5,iVar4);
  }
  bVar2 = FUN_0041c330(0x4b0770);
  for (local_18 = 0; local_18 < 3; local_18 = local_18 + 1) {
    uVar6 = (uint)(bVar2 == local_18);
    pHVar5 = GetDlgItem(param_1,*(int *)(&DAT_0048b4f8 + local_18 * 4));
    FUN_0041b8cf(pHVar5,uVar6);
  }
  bVar2 = FUN_0041c310(0x4b0770);
  for (local_18 = 0; local_18 < 3; local_18 = local_18 + 1) {
    uVar6 = (uint)(bVar2 == local_18);
    pHVar5 = GetDlgItem(param_1,*(int *)(&DAT_0048b508 + local_18 * 4));
    FUN_0041b8cf(pHVar5,uVar6);
  }
  pHVar5 = GetDlgItem(param_1,0x5d0);
  SendMessageA(pHVar5,0x14b,0,0);
  bVar2 = 0;
  while( true ) {
    bVar3 = FUN_0041c3b0();
    if (bVar3 <= bVar2) break;
    lParam = FUN_0040af14(bVar2);
    SendMessageA(pHVar5,0x143,0,(LPARAM)lParam);
    bVar2 = bVar2 + 1;
  }
  lParam_00 = 0;
  bVar2 = FUN_0040b8b0(&DAT_00492e20);
  SendMessageA(pHVar5,0x14e,(uint)bVar2,lParam_00);
  return;
}

