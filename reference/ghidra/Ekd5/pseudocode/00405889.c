/* Ghidra pseudocode, not original source. Address: 00405889 */

void __fastcall FUN_00405889(byte *param_1)

{
  byte bVar1;
  char cVar2;
  bool bVar3;
  int iVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  int iVar5;
  undefined3 extraout_var_02;
  byte bVar6;
  undefined4 extraout_EDX;
  byte bVar7;
  
  bVar1 = param_1[0x424];
  bVar6 = 0;
  while (param_1[bVar6 + 0x10] != 0xff) {
    param_1[1] = param_1[bVar6 + 0x10];
    if ((*(int *)(param_1 + (uint)bVar6 * 4 + 0x84) != 0) ||
       (*(int *)(param_1 + (uint)bVar6 * 4 + 0x254) != 0)) {
      iVar4 = FUN_00407a09(*(void **)(param_1 + 8),param_1,'#');
      if (iVar4 != 0) {
        FUN_004066c0(&DAT_004b2c50 + (uint)param_1[1] * 0x24,8);
      }
      cVar2 = FUN_00406610(*(int *)(param_1 + 8));
      if ((cVar2 == '2') && (bVar3 = FUN_0047fb32(0x3c), CONCAT31(extraout_var,bVar3) != 0)) {
        FUN_004066c0(&DAT_004b2c50 + (uint)param_1[1] * 0x24,8);
      }
      iVar4 = FUN_00407a09(*(void **)(param_1 + 8),param_1,'$');
      if (iVar4 != 0) {
        FUN_004066c0(&DAT_004b2c50 + (uint)param_1[1] * 0x24,0x10);
      }
      cVar2 = FUN_00406610(*(int *)(param_1 + 8));
      if ((cVar2 == '1') && (bVar3 = FUN_0047fb32(0x3c), CONCAT31(extraout_var_00,bVar3) != 0)) {
        FUN_004066c0(&DAT_004b2c50 + (uint)param_1[1] * 0x24,0x10);
      }
      iVar4 = FUN_00407a09(*(void **)(param_1 + 8),param_1,'%');
      if (iVar4 != 0) {
        FUN_004066c0(&DAT_004b2c50 + (uint)param_1[1] * 0x24,2);
      }
      cVar2 = FUN_00406610(*(int *)(param_1 + 8));
      if ((cVar2 == '*') && (bVar3 = FUN_0047fb32(0x3c), CONCAT31(extraout_var_01,bVar3) != 0)) {
        FUN_004066c0(&DAT_004b2c50 + (uint)param_1[1] * 0x24,2);
      }
      iVar4 = FUN_00407a09(*(void **)(param_1 + 8),param_1,'&');
      if (iVar4 != 0) {
        FUN_004066c0(&DAT_004b2c50 + (uint)param_1[1] * 0x24,4);
      }
    }
    FUN_00450984(param_1[1],*param_1,*(int *)(param_1 + (uint)bVar6 * 4 + 0x84),
                 *(int *)(param_1 + (uint)bVar6 * 4 + 0x254),0,0,
                 *(uint *)(param_1 + (uint)bVar6 * 4 + 0x430),(uint)(bVar1 == 0));
    iVar4 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)param_1[1] * 0x24));
    FUN_0043f6cd((int *)(&DAT_004b2c50 + (uint)param_1[1] * 0x24),param_1,
                 iVar4 - *(int *)(param_1 + (uint)bVar6 * 4 + 0x84));
    iVar4 = FUN_00472840((int)(&DAT_004b2c50 + (uint)param_1[1] * 0x24));
    FUN_0043f70e((int *)(&DAT_004b2c50 + (uint)param_1[1] * 0x24),param_1,
                 iVar4 - *(int *)(param_1 + (uint)bVar6 * 4 + 0x254));
    iVar4 = *(int *)(param_1 + (uint)bVar6 * 4 + 0x430);
    bVar7 = 1;
    iVar5 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1[1] * 0x24));
    FUN_004082d6(&DAT_004a1b68 + iVar5 * 0x48,bVar7,iVar4);
    if ((0 < *(int *)(param_1 + (uint)bVar6 * 4 + 0x84)) &&
       (iVar4 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)param_1[1] * 0x24)), iVar4 != 0)) {
      cVar2 = '>';
      iVar4 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1[1] * 0x24));
      iVar4 = FUN_00407a09(&DAT_004a1b68 + iVar4 * 0x48,extraout_EDX,cVar2);
      if (iVar4 != 0) {
        bVar3 = FUN_0043ff54((int)(&DAT_004b2c50 + (uint)param_1[1] * 0x24));
        if (CONCAT31(extraout_var_02,bVar3) == 0) {
          FUN_0041dc43(&DAT_00497750,0x57,param_1[1],0,1);
        }
        else {
          cVar2 = FUN_0040db3e(&DAT_004b0770,0x57);
          if (cVar2 != '\0') {
            FUN_0041dc43(&DAT_00497750,0x57,param_1[1],0,0);
          }
        }
      }
    }
    FUN_00406690(&DAT_004b2c50 + (uint)param_1[1] * 0x24,0x20);
    bVar6 = bVar6 + 1;
  }
  return;
}

