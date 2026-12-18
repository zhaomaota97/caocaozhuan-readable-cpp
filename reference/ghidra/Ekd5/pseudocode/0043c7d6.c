/* Ghidra pseudocode, not original source. Address: 0043c7d6 */

void __fastcall FUN_0043c7d6(uint *param_1)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  bool bVar4;
  int iVar5;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  uint local_10;
  
  cVar1 = FUN_00418c90((int)param_1);
  if (cVar1 != '\x02') {
    return;
  }
  cVar1 = FUN_0041e030((int)param_1);
  if ((cVar1 != '\0') && (iVar5 = FUN_0043d108((int)param_1), iVar5 != 0)) {
    FUN_0045aa5c(*param_1,6,0x9e,1);
    return;
  }
  bVar2 = FUN_0043c738(param_1,1);
  bVar3 = FUN_004066e0(param_1,2);
  if ((CONCAT31(extraout_var,bVar3) != 0) &&
     (bVar4 = FUN_0047fb32((uint)bVar2), CONCAT31(extraout_var_00,bVar4) != 0)) {
    FUN_0045aa5c(*param_1,6,0x82,1);
  }
  bVar3 = FUN_004066e0(param_1,4);
  if ((CONCAT31(extraout_var_01,bVar3) != 0) &&
     (bVar4 = FUN_0047fb32((uint)bVar2), CONCAT31(extraout_var_02,bVar4) != 0)) {
    FUN_0045aa5c(*param_1,6,0x84,1);
  }
  bVar3 = FUN_004066e0(param_1,8);
  if (CONCAT31(extraout_var_03,bVar3) != 0) {
    if (bVar2 != 100) {
      bVar3 = FUN_0047fad0(bVar2,0xf);
      if (bVar3 < 10) {
        local_10 = 10;
      }
      else {
        bVar3 = FUN_0047fad0(bVar2,0xf);
        local_10 = (uint)bVar3;
      }
      bVar4 = FUN_0047fb32(local_10);
      if (CONCAT31(extraout_var_04,bVar4) == 0) goto LAB_0043c934;
    }
    FUN_0045aa5c(*param_1,6,0x88,1);
  }
LAB_0043c934:
  bVar3 = FUN_004066e0(param_1,0x10);
  if ((CONCAT31(extraout_var_05,bVar3) != 0) &&
     (bVar4 = FUN_0047fb32((uint)bVar2), CONCAT31(extraout_var_06,bVar4) != 0)) {
    FUN_0045aa5c(*param_1,6,0x90,1);
  }
  return;
}

