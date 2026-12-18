/* Ghidra pseudocode, not original source. Address: 00449e52 */

void __fastcall FUN_00449e52(byte *param_1)

{
  undefined4 local_d0 [51];
  
  if (*param_1 < 0x3a) {
    FUN_0040bfa4(local_d0,(uint)*param_1);
    FUN_004807f0((undefined4 *)&DAT_004b0758,local_d0,0x16);
  }
  return;
}

