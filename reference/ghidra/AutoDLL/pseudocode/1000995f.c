/* Ghidra pseudocode, not original source. Address: 1000995f */


undefined4 thunk_FUN_1000976a(void)

{
  LPSTR pCVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  if (DAT_1001f400 != (undefined4 *)0x0) {
    return 0;
  }
  ___acrt_initialize_multibyte();
  pCVar1 = FUN_1000d526();
  if (pCVar1 == (LPSTR)0x0) {
    FUN_1000a970((LPVOID)0x0);
    return 0xffffffff;
  }
  puVar2 = FUN_100097c4(pCVar1);
  if (puVar2 == (undefined4 *)0x0) {
    uVar3 = 0xffffffff;
  }
  else {
    uVar3 = 0;
    DAT_1001f400 = puVar2;
    DAT_1001f40c = puVar2;
  }
  FUN_1000a970((LPVOID)0x0);
  FUN_1000a970(pCVar1);
  return uVar3;
}

