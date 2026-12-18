/* Ghidra pseudocode, not original source. Address: 0044f053 */

byte __fastcall FUN_0044f053(byte *param_1)

{
  int iVar1;
  ushort uVar2;
  int iVar3;
  
  iVar1 = DAT_00497738;
  if (DAT_00497738 == 0) {
    FUN_0044d427(param_1);
  }
  else {
    FUN_0044d092(param_1);
  }
  DAT_004aab94 = 0;
  DAT_00497738 = 0;
  FUN_0044a3f6((int)param_1);
  FUN_0044a971(param_1);
  if ((param_1[1] == 0) && (iVar1 == 0)) {
    while( true ) {
      iVar3 = FUN_0044f7b0(0x492f90);
      if (iVar3 == 0) break;
      FUN_004180c1((int *)&DAT_00492f90);
      FUN_0047eac4();
    }
  }
  FUN_00449ef0((int)param_1);
  FUN_0044a2fc((int)param_1);
  FUN_00449eca((int)param_1);
  FUN_00449ea4();
  FUN_00476176(&DAT_004b6bc0,1);
  uVar2 = FUN_0042a910((undefined2 *)&DAT_004b0770);
  if ((uVar2 & 0x8000) != 0) {
    FUN_0044a88a((int)param_1);
    ShowWindow(DAT_004b5fd8,8);
    param_1[0x51c] = 0;
    param_1[0x51d] = 0;
    param_1[0x51e] = 0;
    param_1[0x51f] = 0;
    FUN_0044a6db((int)param_1);
  }
  FUN_0044eec5(param_1,iVar1);
  return param_1[1];
}

