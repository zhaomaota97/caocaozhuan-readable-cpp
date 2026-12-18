/* Ghidra pseudocode, not original source. Address: 0042b5f0 */

void __cdecl FUN_0042b5f0(int param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  
  FUN_00475e67(&DAT_004b6a98,0);
  FUN_00476176(&DAT_004b6bc0,0);
  FUN_004759bc(0);
  FUN_0041a0c0(&DAT_00496f38);
  FUN_0041e5c2();
  bVar1 = FUN_0040b922();
  if (CONCAT31(extraout_var,bVar1) != 0) {
    FUN_004764b8();
  }
  FUN_00419fe2(0x496f38);
  FUN_0047b4f7();
  FUN_004607ff();
  FUN_00474619(0x4b69b8);
  FUN_0047443f(0x4b69b8);
  FUN_00474652((undefined4 *)&DAT_004b69b0);
  FUN_0041f80d(DAT_004b6a68);
  if (param_1 != 0) {
    FUN_0042b6b2();
  }
  FUN_0042b57d();
  KillTimer(DAT_004b6a68,999);
  FUN_0047d107();
  DestroyWindow(DAT_004b6a68);
  FUN_00481630(0);
  return;
}

