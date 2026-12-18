/* Ghidra pseudocode, not original source. Address: 0045be6d */

undefined4 * __fastcall FUN_0045be6d(undefined4 *param_1)

{
  int iVar1;
  
  FUN_0042b520((int)(param_1 + 0xe));
  FUN_0042b520((int)(param_1 + 0x13));
  FUN_0042b520((int)(param_1 + 0x18));
  FUN_0042b520((int)(param_1 + 0x1d));
  FUN_004613f3(param_1 + 0x45,0,0,0,0x26);
  FUN_004613f3(param_1 + 0x4d,0,0,0,0x26);
  FUN_004613f3(param_1 + 0x55,0,0,0,0x26);
  FUN_004613f3(param_1 + 0x5d,0,0,0,0x26);
  FUN_004613f3(param_1 + 0x65,0,0,0,0x26);
  FUN_004613f3(param_1 + 0x6d,0,0,0,0x26);
  FUN_004613f3(param_1 + 0x75,0,0,0,0x26);
  FUN_004613f3(param_1 + 0x7d,0,0,0,0x26);
  *param_1 = 0;
  *(undefined1 *)(param_1 + 2) = 0xff;
  *(undefined1 *)((int)param_1 + 9) = 0xff;
  param_1[1] = 0;
  param_1[0x22] = 0;
  *(undefined1 *)(param_1 + 0x41) = 0xff;
  iVar1 = FUN_0047f975(param_1 + 0xe,0x10e00,1);
  if (iVar1 == 0) {
    FUN_0042b540();
  }
  iVar1 = FUN_0047f975(param_1 + 0x13,0x1a400,1);
  if (iVar1 == 0) {
    FUN_0042b540();
  }
  iVar1 = FUN_0047f975(param_1 + 0x18,0x8700,1);
  if (iVar1 == 0) {
    FUN_0042b540();
  }
  iVar1 = FUN_0047f975(param_1 + 0x1d,0xec4,1);
  if (iVar1 == 0) {
    FUN_0042b540();
  }
  return param_1;
}

